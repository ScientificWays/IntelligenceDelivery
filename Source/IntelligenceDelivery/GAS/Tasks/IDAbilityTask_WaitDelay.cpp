// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_WaitDelay.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(IDAbilityTask_WaitDelay)

UIDAbilityTask_WaitDelay::UIDAbilityTask_WaitDelay()
{
	TimerHandle = FTimerHandle();
	Time = 0.f;
	TimeStarted = 0.f;
}

UIDAbilityTask_WaitDelay* UIDAbilityTask_WaitDelay::WaitDelayOrFinishImmediately(UGameplayAbility* InOwningAbility, float InTime)
{
	UIDAbilityTask_WaitDelay* OutTaskObject = NewAbilityTask<UIDAbilityTask_WaitDelay>(InOwningAbility);
	OutTaskObject->Time = InTime;
	return OutTaskObject;
}

//~ Begin Debug
FString UIDAbilityTask_WaitDelay::GetDebugString() const // UGameplayTask
{
	if (UWorld* World = GetWorld())
	{
		const float TimeLeft = Time - World->TimeSince(TimeStarted);
		return FString::Printf(TEXT("WaitDelay. Time: %.2f. TimeLeft: %.2f"), Time, TimeLeft);
	}
	else
	{
		return FString::Printf(TEXT("WaitDelay. Time: %.2f. Time Started: %.2f"), Time, TimeStarted);
	}
}
//~ End Debug

//~ Begin Initialize
void UIDAbilityTask_WaitDelay::Activate() // UGameplayTask
{
	if (Time > 0.0f)
	{
		UWorld* World = GetWorld();
		TimeStarted = World->GetTimeSeconds();
		World->GetTimerManager().SetTimer(TimerHandle, this, &UIDAbilityTask_WaitDelay::OnTimeFinish, Time, false);
	}
	else
	{
		OnTimeFinish();
	}
}

void UIDAbilityTask_WaitDelay::OnDestroy(bool bInAbilityIsEnding)
{
	UWorld* World = GetWorld();
	if (World && TimerHandle.IsValid())
	{
		World->GetTimerManager().ClearTimer(TimerHandle);
	}
	Super::OnDestroy(bInAbilityIsEnding);
}
//~ End Initialize

//~ Begin Callbacks
void UIDAbilityTask_WaitDelay::OnTimeFinish()
{
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnFinish.Broadcast();
	}
	EndTask();
}
//~ End Callbacks
