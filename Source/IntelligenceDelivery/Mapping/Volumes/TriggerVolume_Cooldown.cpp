// Scientific Ways

#include "Mapping/Volumes/TriggerVolume_Cooldown.h"

#include "Mapping/MappingFunctionLibrary.h"

ATriggerVolume_Cooldown::ATriggerVolume_Cooldown()
{
	TriggerCooldown = -1.0f;
}

//~ Begin Initialize
void ATriggerVolume_Cooldown::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	
}

void ATriggerVolume_Cooldown::BeginPlay() // AActor
{
	Super::BeginPlay();

	OverlapDelegate.BindUFunction(this, TEXT("OnOverlapCallback"));

	GetBrushComponent()->OnComponentBeginOverlap.Add(OverlapDelegate);
}
//~ End Initialize

//~ Begin Trigger
void ATriggerVolume_Cooldown::OnCooldownExpired()
{
	GetBrushComponent()->SetGenerateOverlapEvents(true);

	OnCooldownExpiredDelegate.Broadcast();
}

void ATriggerVolume_Cooldown::OnOverlapCallback(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult)
{
	if (TriggerCooldown > 0.0f)
	{
		GetBrushComponent()->SetGenerateOverlapEvents(false);

		FTimerManager& TimerManager = GetWorldTimerManager();

		check(!CooldownHandle.IsValid());

		TimerManager.ClearTimer(CooldownHandle);

		TimerManager.SetTimer(CooldownHandle, this, &ATriggerVolume_Cooldown::OnCooldownExpired, TriggerCooldown, false);
	}
}
//~ End Trigger
