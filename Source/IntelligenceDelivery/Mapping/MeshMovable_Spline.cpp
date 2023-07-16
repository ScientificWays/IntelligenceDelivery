// Scientific Ways

#include "Mapping/MeshMovable_Spline.h"

AMeshMovable_Spline::AMeshMovable_Spline()
{
	SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("SplineComponent"));
	SplineComponent->Mobility = EComponentMobility::Movable;
	SplineComponent->SetupAttachment(RootComponent);

	PivotComponent->SetupAttachment(SplineComponent);

	bUpdatePivotLocation = true;
	bUpdatePivotRotation = true;
}

//~ Begin Editor
#if WITH_EDITOR
void AMeshMovable_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, bUpdatePivotLocation))
		{
			if (bUpdatePivotLocation == false)
			{
				PivotComponent->SetRelativeLocation(FVector::ZeroVector);
			}
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, bUpdatePivotRotation))
		{
			if (bUpdatePivotRotation == false)
			{
				PivotComponent->SetRelativeRotation(FRotator::ZeroRotator);
			}
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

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
void AMeshMovable_Spline::UpdatePivotTransform(const bool bSweep, FHitResult* OutSweepHitResult) // AMeshMovable_Base
{
	FVector SampleLocation = bUpdatePivotLocation ? SplineComponent->GetLocationAtTime(CurrentFraction, ESplineCoordinateSpace::Local) : PivotComponent->GetRelativeLocation();
	FRotator SampleRotation = bUpdatePivotRotation ? SplineComponent->GetRotationAtTime(CurrentFraction, ESplineCoordinateSpace::Local) : PivotComponent->GetRelativeRotation();
	
	PivotComponent->SetRelativeLocationAndRotation(SampleLocation, SampleRotation, bSweep, OutSweepHitResult);
}
//~ End Move
