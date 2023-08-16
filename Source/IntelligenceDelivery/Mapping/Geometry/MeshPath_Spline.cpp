// Scientific Ways

#include "Mapping/Geometry/MeshPath_Spline.h"

#include "Mapping/IDSplineComponent.h"

AMeshPath_Spline::AMeshPath_Spline()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Static;

#if WITH_EDITORONLY_DATA
	SplineComponent = CreateEditorOnlyDefaultSubobject<UIDSplineComponent>(TEXT("SplineComponent"));

	if (SplineComponent)
	{
		SplineComponent->SetupAttachment(RootComponent);
		SplineComponent->Mobility = EComponentMobility::Static;
	}
	LightmapResolution = 16;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Initialize
void AMeshPath_Spline::PostRegisterAllComponents() // AActor
{
	Super::PostRegisterAllComponents();

#if WITH_EDITOR
	if (SplineComponent)
	{
		SplineComponent->OnUpdateDelegate.BindUObject(this, &AMeshPath_Spline::UpdateSplineMeshComponents);
	}
#endif // WITH_EDITOR
}

void AMeshPath_Spline::BeginPlay() // AActor
{
	Super::BeginPlay();

	
}
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
void AMeshPath_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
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
	UpdateSplineMeshComponents();
}

void AMeshPath_Spline::UpdateSplineMeshComponents()
{
	SplineComponent->SetRelativeLocation(FVector::ZeroVector);

	// Clear all spline mesh components and not instance components, important when doing undo
	TArray<USplineMeshComponent*> SplineMeshComponents;
	
	GetComponents<USplineMeshComponent>(SplineMeshComponents);

	for (USplineMeshComponent* SampleComponent : SplineMeshComponents)
	{
		SampleComponent->DestroyComponent();
	}
	if (StaticMesh == nullptr)
	{
		return;
	}
	int32 SplinePointsNum = SplineComponent->GetNumberOfSplinePoints();
	SplinePointDataArray.SetNum(SplinePointsNum);

	int32 SplineSegmentsNum = SplineComponent->GetNumberOfSplineSegments();
	TArray<USplineMeshComponent*> SplineMeshComponentArray;
	SplineMeshComponentArray.Init(nullptr, SplineSegmentsNum);

	const bool bClosedLoop = SplineComponent->IsClosedLoop();

	for (int32 PointIndex = 0; PointIndex < SplineSegmentsNum; ++PointIndex)
	{
		int32 NextPointIndex = PointIndex + 1;

		if (NextPointIndex == SplinePointsNum)
		{
			if (bClosedLoop)
			{
				NextPointIndex = 0;
			}
			else
			{
				break;
			}
		}
		FVector SampleStartLocation, SampleStartTangent, SampleStartScale, SampleEndLocation, SampleEndTangent, SampleEndScale;

		SplineComponent->GetLocationAndTangentAtSplinePoint(PointIndex, SampleStartLocation, SampleStartTangent, ESplineCoordinateSpace::Local);
		SplineComponent->GetLocationAndTangentAtSplinePoint(NextPointIndex, SampleEndLocation, SampleEndTangent, ESplineCoordinateSpace::Local);

		USplineMeshComponent*& SplineMeshComponent = SplineMeshComponentArray[PointIndex];
		SplineMeshComponent = NewObject<USplineMeshComponent>(this);

		SplineMeshComponent->Mobility = EComponentMobility::Static;
		SplineMeshComponent->CreationMethod = EComponentCreationMethod::Instance;
		SplineMeshComponent->SetStaticMesh(StaticMesh);
		SplineMeshComponent->bUseDefaultCollision = true;
		SplineMeshComponent->SetStartAndEnd(SampleStartLocation, SampleStartTangent, SampleEndLocation, SampleEndTangent);
		SplineMeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
		SplineMeshComponent->bOverrideLightMapRes = LightmapResolution != 16;
		SplineMeshComponent->OverriddenLightMapRes = LightmapResolution;
		SplineMeshComponent->SetupAttachment(RootComponent);
		SplineMeshComponent->RegisterComponent();

		AddInstanceComponent(SplineMeshComponent);
	}
	for (int32 PointIndex = 0; PointIndex < SplinePointsNum; ++PointIndex)
	{
		check(SplinePointDataArray.IsValidIndex(PointIndex));

		FSplinePointData& PointData = SplinePointDataArray[PointIndex];
		int32 NextPointIndex = PointIndex + 1;

		if (NextPointIndex == SplinePointsNum)
		{
			if (bClosedLoop)
			{
				NextPointIndex = 0;
			}
			else
			{
				break;
			}
		}
		check(SplinePointDataArray.IsValidIndex(NextPointIndex));

		FSplinePointData& NextPointData = SplinePointDataArray[NextPointIndex];

		USplineMeshComponent*& SplineMeshComponent = SplineMeshComponentArray[PointIndex];
		check(SplineMeshComponent);

		SplineMeshComponent->SetStartScale(PointData.StartScale);
		SplineMeshComponent->SetStartRoll(PointData.StartRoll);
		SplineMeshComponent->SetEndScale(NextPointData.StartScale);
		SplineMeshComponent->SetEndRoll(NextPointData.StartRoll);
	}
}
#endif // WITH_EDITOR
//~ End Editor
