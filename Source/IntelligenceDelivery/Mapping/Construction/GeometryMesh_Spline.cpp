// Scientific Ways

#include "Mapping/Construction/GeometryMesh_Spline.h"

#include "Mapping/Construction/GeometryMeshComponent_Spline.h"

AGeometryMesh_Spline::AGeometryMesh_Spline(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UGeometryMeshComponent_Spline>(TEXT("SplineMeshComponent0")))
{
	SplineGeometryMeshComponent = Cast<UGeometryMeshComponent_Spline>(GetSplineMeshComponent());

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Static;

	SplineGeometryMeshComponent->Mobility = EComponentMobility::Static;
	SplineGeometryMeshComponent->SetupAttachment(RootComponent);
	{
		static ConstructorHelpers::FObjectFinderOptional<UStaticMesh> StaticMeshObject = ConstructorHelpers::FObjectFinderOptional<UStaticMesh>(TEXT("StaticMesh'/Game/Meshes/Geometry/SM_GeometryCube_Simple001.SM_GeometryCube_Simple001'"));
		SplineGeometryMeshComponent->SetStaticMesh(StaticMeshObject.Get());
	}
	bCanBeInCluster = true;
	//ResetRelativeScale3D();
}

//~ Begin Editor
#if WITH_EDITOR
void AGeometryMesh_Spline::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (ThisClass* OldSplineGeometryMesh = Cast<ThisClass>(InOldActor))
	{
		SplineGeometryMeshComponent->SplineParams = OldSplineGeometryMesh->SplineGeometryMeshComponent->SplineParams;
		SplineGeometryMeshComponent->SplineUpDir = OldSplineGeometryMesh->SplineGeometryMeshComponent->SplineUpDir;
		SplineGeometryMeshComponent->SplineBoundaryMin = OldSplineGeometryMesh->SplineGeometryMeshComponent->SplineBoundaryMin;
		SplineGeometryMeshComponent->SplineBoundaryMax = OldSplineGeometryMesh->SplineGeometryMeshComponent->SplineBoundaryMax;
		SplineGeometryMeshComponent->bSmoothInterpRollScale = OldSplineGeometryMesh->SplineGeometryMeshComponent->bSmoothInterpRollScale;
		SplineGeometryMeshComponent->ForwardAxis = OldSplineGeometryMesh->SplineGeometryMeshComponent->ForwardAxis;

		SplineGeometryMeshComponent->SetStaticMesh(OldSplineGeometryMesh->SplineGeometryMeshComponent->GetStaticMesh());
		SplineGeometryMeshComponent->UpdateRenderStateAndCollision();
	}
}

void AGeometryMesh_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& MemberPropertyName = InPropertyChangedEvent.MemberProperty->GetFName();
		if (MemberPropertyName == FName(TEXT("RelativeScale3D")))
		{
			//ResetRelativeScale3D();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin TransformCommon
/*void AGeometryMesh_Spline::ResetRelativeScale3D()
{
	SetActorScale3D(FVector::OneVector);
}*/
//~ End TransformCommon
