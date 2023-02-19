// Scientific Ways

#include "Mapping/MeshMovable_Spline.h"

AMeshMovable_Spline::AMeshMovable_Spline()
{
	SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("SplineComponent"));
	SplineComponent->Mobility = EComponentMobility::Movable;
	SplineComponent->SetupAttachment(RootComponent);

	StaticMeshComponent->SetupAttachment(SplineComponent);
}

//~ Begin Initialize
void AMeshMovable_Spline::OnConstruction(const FTransform& InTransform) // AActor
{
	

	Super::OnConstruction(InTransform);
}

void AMeshMovable_Spline::BeginPlay() // AActor
{
	Super::BeginPlay();

	
}
//~ End Initialize

//~ Begin Move
void AMeshMovable_Spline::SetMeshPositionFraction(float InFraction, const bool bSweep, FHitResult* OutSweepHitResult) // AMeshMovable_Base
{
	CurrentFraction = InFraction;

	FVector SampleLocation = SplineComponent->GetLocationAtTime(CurrentFraction, ESplineCoordinateSpace::Local);

	FRotator SampleRotation = SplineComponent->GetRotationAtTime(CurrentFraction, ESplineCoordinateSpace::Local);

	StaticMeshComponent->SetRelativeLocationAndRotation(SampleLocation, SampleRotation, bSweep, OutSweepHitResult);
}
//~ End Move
