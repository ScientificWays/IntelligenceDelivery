// Scientific Ways

#include "Gameplay/IDTripmine.h"

AIDTripmine::AIDTripmine()
{
	PrimaryActorTick.bCanEverTick = true;

	SetCanBeDamaged(true);

	bReplicates = true;

	SetReplicatingMovement(true);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	TripmineMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TripmineMesh"));

	TripmineMesh->SetupAttachment(RootComponent);

	BeamAttachmentComponent = CreateDefaultSubobject<USceneComponent>(TEXT("BeamAttachmentComponent"));

	BeamAttachmentComponent->SetupAttachment(RootComponent);

	BeamCollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BeamCollisionComponent"));

	BeamCollisionComponent->SetupAttachment(BeamAttachmentComponent);

	BeamFXComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("BeamFXComponent"));

	BeamFXComponent->SetupAttachment(BeamAttachmentComponent);

	BeamLength = 200.0f;

	BeamWidth = 4.0f;

	BeamActivateDelay = 2.0f;
}

//~ Begin Initialize
void AIDTripmine::OnConstruction(const FTransform& InTransform) // AActor
{
	UpdateBeam();
}

void AIDTripmine::BeginPlay()
{
	Super::BeginPlay();

	UpdateBeam();

	if (BeamActivateDelay > 0.0f)
	{
		//BeamCollisionComponent->SetGenerateOverlapEvents(false);

		float CapturedBeamLength = BeamLength;

		SetBeamLength(0.0f);

		GetWorldTimerManager().SetTimer(BeamActivateDelayHandle, FTimerDelegate::CreateLambda([this, CapturedBeamLength]
		{
			//BeamCollisionComponent->SetGenerateOverlapEvents(true);

			SetBeamLengthFromTrace(CapturedBeamLength);
		}), BeamActivateDelay, false);
	}
	else
	{
		GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([this]
		{
			SetBeamLengthFromTrace(BeamLength);
		}));
	}
}
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
void AIDTripmine::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDTripmine, BeamLength))
		{
			UpdateBeam();
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDTripmine, BeamWidth))
		{
			UpdateBeam();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Beam
void AIDTripmine::SetBeamLength(float InLength)
{
	BeamLength = InLength;

	UpdateBeam();
}

void AIDTripmine::SetBeamWidth(float InWidth)
{
	BeamWidth = InWidth;

	UpdateBeam();
}

void AIDTripmine::SetBeamLengthFromTrace(float InMaxLength)
{
	const FVector& TraceStart = BeamAttachmentComponent->GetComponentLocation();

	const FVector& TraceEnd = TraceStart + BeamAttachmentComponent->GetForwardVector() * (InMaxLength - BeamWidth * 0.5f);

	FHitResult TraceHitResult;

	EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::ForDuration;

	if (UKismetSystemLibrary::BoxTraceSingle(this, TraceStart, TraceEnd, FVector(BeamWidth * 0.5f), FRotator::ZeroRotator, ETraceTypeQuery::TraceTypeQuery4, false, { this }, DrawDebugTraceType, TraceHitResult, true, FLinearColor::Blue, FLinearColor::Red, 15.0f))
	{
		SetBeamLength(TraceHitResult.Distance);
	}
	else
	{
		SetBeamLength(InMaxLength);
	}
}

void AIDTripmine::UpdateBeam()
{
	BeamCollisionComponent->SetBoxExtent(FVector(BeamLength, BeamWidth, BeamWidth) * 0.5f);

	BeamCollisionComponent->SetRelativeLocation(FVector(BeamLength * 0.5f, 0.0f, 0.0f));

	BeamFXComponent->SetFloatParameter(TEXT("Length"), BeamLength);

	BeamFXComponent->SetFloatParameter(TEXT("Width"), BeamWidth);
}
//~ End Beam
