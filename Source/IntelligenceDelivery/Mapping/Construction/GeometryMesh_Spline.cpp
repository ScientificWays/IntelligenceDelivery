// Scientific Ways

#include "Mapping/Construction/GeometryMesh_Spline.h"

#include "Mapping/Construction/GeometryMeshComponent_Spline.h"

AGeometryMesh_Spline::AGeometryMesh_Spline(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UGeometryMeshComponent_Spline>(TEXT("SplineMeshComponent0")))
{
	GeometryMeshComponent_Spline = Cast<UGeometryMeshComponent_Spline>(GetSplineMeshComponent());

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	RootComponent->Mobility = EComponentMobility::Static;

	GeometryMeshComponent_Spline->Mobility = EComponentMobility::Static;

	GeometryMeshComponent_Spline->SetupAttachment(RootComponent);
	{
		static ConstructorHelpers::FObjectFinderOptional<UStaticMesh> StaticMeshObject = ConstructorHelpers::FObjectFinderOptional<UStaticMesh>(TEXT("StaticMesh'/Game/Meshes/Geometry/SM_GeometryCube001.SM_GeometryCube001'"));

		GeometryMeshComponent_Spline->SetStaticMesh(StaticMeshObject.Get());
	}
	bCanBeInCluster = true;

	ResetRelativeScale3D();
}

//~ Begin Editor
#if WITH_EDITOR
void AGeometryMesh_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& MemberPropertyName = InPropertyChangedEvent.MemberProperty->GetFName();
		
		if (MemberPropertyName == FName(TEXT("RelativeScale3D")))
		{
			ResetRelativeScale3D();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin TransformCommon
void AGeometryMesh_Spline::ResetRelativeScale3D()
{
	SetActorScale3D(FVector::OneVector);
}
//~ End TransformCommon
