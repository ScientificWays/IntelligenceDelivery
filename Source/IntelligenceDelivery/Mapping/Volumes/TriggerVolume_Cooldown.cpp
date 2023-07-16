// Scientific Ways

#include "Mapping/Volumes/TriggerVolume_Cooldown.h"

ATriggerVolume_Cooldown::ATriggerVolume_Cooldown()
{
	BrushColor.R = 255;
	BrushColor.G = 130;
	BrushColor.B = 80;
	BrushColor.A = 255;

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


}
//~ End Initialize

//~ Begin Trigger
void ATriggerVolume_Cooldown::NotifyActorBeginOverlap(AActor* InOtherActor) // AActor
{
	if (IsOnCooldown())
	{
		return;
	}
	if (TriggerCooldown > 0.0f)
	{
		GetBrushComponent()->SetGenerateOverlapEvents(false);

		FTimerManager& TimerManager = GetWorldTimerManager();
		check(!CooldownHandle.IsValid());

		TimerManager.ClearTimer(CooldownHandle);
		TimerManager.SetTimer(CooldownHandle, this, &ATriggerVolume_Cooldown::OnCooldownExpired, TriggerCooldown, false);
	}
}

void ATriggerVolume_Cooldown::OnCooldownExpired()
{
	if (IsEnabled())
	{
		GetBrushComponent()->SetGenerateOverlapEvents(true);
	}
	OnCooldownExpiredDelegate.Broadcast();
}
//~ End Trigger
