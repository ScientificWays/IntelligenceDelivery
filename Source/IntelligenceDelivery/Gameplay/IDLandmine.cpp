// Scientific Ways

#include "Gameplay/IDLandmine.h"

AIDLandmine::AIDLandmine()
{
	PrimaryActorTick.bCanEverTick = true;

	SetCanBeDamaged(true);

	bReplicates = true;
	SetReplicatingMovement(true);

	LandmineMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LandmineMesh"));
	LandmineMesh->SetSimulatePhysics(true);
	RootComponent = LandmineMesh;

	TriggerCollision = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerCollision"));
	TriggerCollision->SetUsingAbsoluteRotation(true);
	TriggerCollision->SetUsingAbsoluteScale(true);
	TriggerCollision->SetupAttachment(RootComponent);

	TriggerDelay = 1.0f;
	InitialActivateDelay = 2.0f;
	bDetonated = false;
}

//~ Begin Editor
#if WITH_EDITOR
void AIDLandmine::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDLandmine, TriggerDelay))
		{

		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AIDLandmine::BeginPlay()
{
	Super::BeginPlay();

	check(TriggerCollision->GetGenerateOverlapEvents());

	if (InitialActivateDelay > 0.0f)
	{
		TriggerCollision->SetGenerateOverlapEvents(false);

		GetWorldTimerManager().SetTimer(InitialActivateDelayHandle, FTimerDelegate::CreateLambda([this]
		{
			TriggerCollision->SetGenerateOverlapEvents(true);
		}), InitialActivateDelay, false);
	}
}

void AIDLandmine::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	GetWorldTimerManager().ClearTimer(InitialActivateDelayHandle);
	Super::EndPlay(InReason);
}
//~ End Initialize

//~ Begin Overlap
void AIDLandmine::NotifyActorBeginOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorBeginOverlap(InOtherActor);

	if (TriggerCurrentOverlapSet.Contains(InOtherActor) || !K2_CanDetonateFrom(InOtherActor))
	{
		return;
	}
	TriggerCurrentOverlapSet.Add(InOtherActor);

	if (TriggerCurrentOverlapSet.Num() == 1)
	{
		GetWorld()->GetTimerManager().SetTimer(TriggerDelayHandle, this, &AIDLandmine::ForceDetonate, TriggerDelay);
		K2_OnBeginDetonate();
	}
}

void AIDLandmine::NotifyActorEndOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorEndOverlap(InOtherActor);

	if (!TriggerCurrentOverlapSet.Contains(InOtherActor))
	{
		return;
	}
	TriggerCurrentOverlapSet.Remove(InOtherActor);

	if (TriggerCurrentOverlapSet.Num() == 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(TriggerDelayHandle);
		K2_OnCancelDetonate();
	}
}
//~ End Overlap

//~ Begin Trigger
void AIDLandmine::SetTriggerRadius(float InRadius)
{
	TriggerCollision->SetSphereRadius(InRadius);
}

void AIDLandmine::SetTriggerDelay(float InDelay)
{
	TriggerDelay = InDelay;
}

void AIDLandmine::ForceDetonate()
{
	if (!bDetonated)
	{
		bDetonated = true;
		K2_OnDetonate();
		Destroy();
	}
}

bool AIDLandmine::K2_CanDetonateFrom_Implementation(AActor* InActor)
{
	return true;
}
//~ End Trigger
