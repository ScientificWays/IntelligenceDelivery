// Scientific Ways

#include "Mapping/Geometry/MeshGenerator_Spline.h"

#include "Mapping/IDSplineComponent.h"

AMeshGenerator_Spline::AMeshGenerator_Spline()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Static;

#if WITH_EDITORONLY_DATA
	SplineComponent = CreateEditorOnlyDefaultSubobject<UIDSplineComponent>(TEXT("SplineComponent"));

	if (SplineComponent)
	{
		SplineComponent->Mobility = EComponentMobility::Static;
		SplineComponent->SetupAttachment(RootComponent);
	}
	MeshRotationOffset = FRotator::ZeroRotator;

	bUseOverrideMeshDistance = false;
	OverrideMeshDistance = 100.0f;

	bMeshesCanEverAffectNavigation = true;

	MeshScale = FVector::OneVector;
	MaxMeshes = 200;

	LightmapResolution = 16;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Initialize
void AMeshGenerator_Spline::PostRegisterAllComponents() // AActor
{
	Super::PostRegisterAllComponents();

#if WITH_EDITORONLY_DATA
	if (SplineComponent)
	{
		SplineComponent->OnUpdateDelegate.BindUObject(this, &AMeshGenerator_Spline::GenerateMeshes);
	}
#endif // WITH_EDITORONLY_DATA
}
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
void AMeshGenerator_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	if (InPropertyChangedEvent.Property)
	{
		const FName& MemberPropertyName = InPropertyChangedEvent.MemberProperty->GetFName();

		if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, LightmapResolution))
		{
			LightmapResolution = 1 << (int32)FMath::RoundHalfToEven(FMath::Log2((float)LightmapResolution));
		}
	}
	Super::PostEditChangeProperty(InPropertyChangedEvent);
	GenerateMeshes();
}

void AMeshGenerator_Spline::GenerateMeshes()
{
	SplineComponent->SetRelativeLocation(FVector::ZeroVector);

	// Clear all spline mesh components and not instance components, important when doing undo
	TArray<UInstancedStaticMeshComponent*> InstancedStaticMeshComponents;
	GetComponents<UInstancedStaticMeshComponent>(InstancedStaticMeshComponents);

	for (UInstancedStaticMeshComponent* SampleComponent : InstancedStaticMeshComponents)
	{
		SampleComponent->DestroyComponent();
	}
	TArray<const FGeneratorMeshType*> ValidMeshDataArray;

	for (const FGeneratorMeshType& SampleMeshData : MeshTypeArray)
	{
		if (SampleMeshData.StaticMesh == nullptr)
		{
			continue;
		}
		ValidMeshDataArray.Add(&SampleMeshData);
	}
	if (ValidMeshDataArray.Num() <= 0)
	{
		return;
	}
	struct FGeneratorMeshInstanceData
	{
		UInstancedStaticMeshComponent* InstancedStaticMeshComponent;
		float OriginOffset;
	};
	TArray<FGeneratorMeshInstanceData> InstanceDataArray;
	InstanceDataArray.Init(FGeneratorMeshInstanceData(), ValidMeshDataArray.Num());

	for (int32 SampleIndex = 0; SampleIndex < InstanceDataArray.Num(); ++SampleIndex)
	{
		UInstancedStaticMeshComponent* SampleComponent = NewObject<UInstancedStaticMeshComponent>(this);

		SampleComponent->Mobility = RootComponent->Mobility;
		SampleComponent->bUseDefaultCollision = true;
		SampleComponent->SetCanEverAffectNavigation(bMeshesCanEverAffectNavigation);
		SampleComponent->SetStaticMesh(ValidMeshDataArray[SampleIndex]->StaticMesh);
		SampleComponent->bOverrideLightMapRes = LightmapResolution != 16;
		SampleComponent->OverriddenLightMapRes = LightmapResolution;
		SampleComponent->SetupAttachment(RootComponent);
		SampleComponent->RegisterComponent();

		AddInstanceComponent(SampleComponent);
		InstanceDataArray[SampleIndex] = { SampleComponent, ValidMeshDataArray[SampleIndex]->OriginOffset };
	}
	FRandomStream RandomStream = FRandomStream(RandomSeed);
	float CurrentDistance = 0.0f;
	int32 CurrentMeshNum = 0;

	while (CurrentMeshNum < MaxMeshes)
	{
		FGeneratorMeshInstanceData& SampleInstanceData = TArray_RandomStream(RandomStream, InstanceDataArray);
		const FBox& SampleBoundingBox = SampleInstanceData.InstancedStaticMeshComponent->GetStaticMesh()->GetBoundingBox();

		const FVector& AbsMeshScale = { FMath::Abs(MeshScale.X), FMath::Abs(MeshScale.Y), FMath::Abs(MeshScale.Z) };
		const FVector& ScaledMeshExtent = (SampleBoundingBox.Max - SampleBoundingBox.Min) * AbsMeshScale;

		const float& SampleMeshDistance = MeshForwardAxis == ESplineMeshAxis::X ? ScaledMeshExtent.X : (MeshForwardAxis == ESplineMeshAxis::Y ? ScaledMeshExtent.Y : ScaledMeshExtent.Z);
		CurrentDistance += SampleMeshDistance * SampleInstanceData.OriginOffset;
		
		if (CurrentDistance > SplineComponent->GetSplineLength())
		{
			break;
		}
		FVector SampleLocation = SplineComponent->GetLocationAtDistanceAlongSpline(CurrentDistance, ESplineCoordinateSpace::Local);
		SampleLocation.Z += MeshHeightOffset;

		const float& SampleYawOffset = RandomYawAdditiveMax * (1.0f - 2.0f * RandomStream.GetFraction());
		const FQuat& SampleQuat = SplineComponent->GetQuaternionAtDistanceAlongSpline(CurrentDistance, ESplineCoordinateSpace::Local) * FQuat(FRotator(0.0f, SampleYawOffset, 0.0f)) * FQuat(MeshRotationOffset);

		SampleInstanceData.InstancedStaticMeshComponent->AddInstance(FTransform(SampleQuat, SampleLocation, MeshScale));

		CurrentDistance -= SampleMeshDistance * SampleInstanceData.OriginOffset;

		if (bUseOverrideMeshDistance)
		{
			CurrentDistance += OverrideMeshDistance;
		}
		else
		{
			CurrentDistance += SampleMeshDistance + MeshDistanceOffset;
		}
		++CurrentMeshNum;
	}
}
#endif // WITH_EDITOR
//~ End Editor
