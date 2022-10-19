// Scientific Ways

#include "Mapping/MeshMovable_Spline.h"

AMeshMovable_Spline::AMeshMovable_Spline()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Movable;

	SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("SplineComponent"));
	SplineComponent->Mobility = EComponentMobility::Movable;
	SplineComponent->SetupAttachment(RootComponent);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->Mobility = EComponentMobility::Movable;
	StaticMeshComponent->bUseDefaultCollision = true;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetupAttachment(SplineComponent);

	bReplicates = true;

	bEnableAutoLODGeneration = false;

	NetUpdateFrequency = 10.0f;

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Initialize
void AMeshMovable_Spline::OnConstruction(const FTransform& InTransform) // AActor
{
	SetPositionFraction(StartFraction);
}

void AMeshMovable_Spline::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	//~ Begin Move
	DOREPLIFETIME(AMeshMovable_Spline, CurrentFraction);
	//~ End Move
}

void AMeshMovable_Spline::BeginPlay() // AActor
{
	Super::BeginPlay();

	
}
//~ End Initialize

//~ Begin Move
void AMeshMovable_Spline::StartMove(const bool bForward)
{
	check(HasAuthority());

	if (bMoving && bForward == bMoveForward)
	{
		return;
	}
	if (bForward && CurrentFraction == 1.0f)
	{
		return;
	}
	if (!bForward && CurrentFraction == 0.0f)
	{
		return;
	}
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	MoveStartTime = TimeSeconds - MoveTime * (bForward ? CurrentFraction : 1.0f - CurrentFraction);

	MoveEndTime = MoveStartTime + MoveTime;

	bMoving = true;

	bMoveForward = bForward;

	if (!MoveTickTimerHandle.IsValid())
	{
		MoveTick();
	}
}

void AMeshMovable_Spline::StopMove()
{
	check(HasAuthority());

	if (!bMoving)
	{
		return;
	}
	bMoving = false;

	GetWorldTimerManager().ClearTimer(MoveTickTimerHandle);
}

void AMeshMovable_Spline::ToggleMove()
{
	check(HasAuthority());


}

void AMeshMovable_Spline::SetPositionFraction(float InFraction)
{
	CurrentFraction = InFraction;

	FVector SampleLocation = SplineComponent->GetLocationAtTime(CurrentFraction, ESplineCoordinateSpace::Local);

	FRotator SampleRotation = SplineComponent->GetRotationAtTime(CurrentFraction, ESplineCoordinateSpace::Local);

	StaticMeshComponent->SetRelativeLocationAndRotation(SampleLocation, SampleRotation);
}

void AMeshMovable_Spline::MoveTick()
{
	check(HasAuthority());

	if (!bMoving)
	{
		return;
	}
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	if (TimeSeconds >= MoveEndTime)
	{
		CurrentFraction = bMoveForward ? 1.0f : 0.0f;
		
		StopMove();

		return;
	}
	CurrentFraction = (TimeSeconds - MoveStartTime) / (MoveEndTime - MoveStartTime);

	if (!bMoveForward)
	{
		CurrentFraction = 1.0f - CurrentFraction;
	}
	FVector SampleLocation = SplineComponent->GetLocationAtTime(CurrentFraction, ESplineCoordinateSpace::Local);

	FRotator SampleRotation = SplineComponent->GetRotationAtTime(CurrentFraction, ESplineCoordinateSpace::Local);

	FHitResult MoveHitResult;

	StaticMeshComponent->SetRelativeLocationAndRotation(SampleLocation, SampleRotation, bStopIfBlocked, &MoveHitResult);

	if (bStopIfBlocked && MoveHitResult.bBlockingHit)
	{
		return;
	}
	MoveTickTimerHandle = GetWorldTimerManager().SetTimerForNextTick(this, &AMeshMovable_Spline::MoveTick);
}

void AMeshMovable_Spline::OnRep_CurrentFraction()
{
	SetPositionFraction(CurrentFraction);
}
//~ End Move
