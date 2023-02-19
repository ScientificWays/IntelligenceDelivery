// Scientific Ways

#include "Mapping/MeshMovable_Rotate.h"

#include "Gameplay/GameplayFunctionLibrary.h"

AMeshMovable_Rotate::AMeshMovable_Rotate()
{
	PivotComponent = CreateDefaultSubobject<USceneComponent>(TEXT("PivotComponent"));
	PivotComponent->Mobility = EComponentMobility::Movable;
	PivotComponent->SetupAttachment(RootComponent);

	StaticMeshComponent->SetupAttachment(PivotComponent);
}

//~ Begin Initialize
void AMeshMovable_Rotate::OnConstruction(const FTransform& InTransform) // AActor
{
	InitialQuat = GetActorQuat();

	SetDeltaRotation(DeltaRotation);

	Super::OnConstruction(InTransform);
}

void AMeshMovable_Rotate::BeginPlay() // AActor
{
	Super::BeginPlay();

	InitialQuat = GetActorQuat();

	SetDeltaRotation(DeltaRotation);
}
//~ End Initialize

//~ Begin Move
void AMeshMovable_Rotate::SetMeshPositionFraction(float InFraction, const bool bSweep, FHitResult* OutSweepHitResult) // AMeshMovable_Base
{
	CurrentFraction = InFraction;
	
	FRotator SampleRotation = DeltaRotation * InFraction;

	PivotComponent->SetRelativeRotation(SampleRotation, bSweep, OutSweepHitResult);
}

void AMeshMovable_Rotate::SetDeltaRotation(const FRotator& InRotation)
{
	DeltaRotation = InRotation;

	DeltaQuat = FQuat(DeltaRotation);
}

EMoveDirection AMeshMovable_Rotate::GetInteractStartMoveDirection()
{
	if (CurrentFraction == 0.0f)
	{
		return EMoveDirection::Forward;
	}
	else if (CurrentFraction == 1.0f)
	{
		return EMoveDirection::Backward;
	}
	else if (bIsMoving)
	{
		return bMoveForward ? EMoveDirection::Backward : EMoveDirection::Forward;
	}
	else
	{
		check(NativeInteractData.SourceActor);

		return UGameplayFunctionLibrary::CheckActorFacingSameDirection(this, NativeInteractData.SourceActor)
			? EMoveDirection::Forward
			: EMoveDirection::Backward;
	}
}
//~ End Move
