// Scientific Ways

#include "GAS/IDGA_Base.h"

#include "Framework/IDPlayerController.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDGameplayTags.h"

#include "Widgets/IDWidgetSubsystem.h"

#include "GameplayTagsManager.h"

UIDGA_Base::UIDGA_Base()
{
	//TArray<FGameplayTag> BlockTags = { FGameplayTag::RequestGameplayTag(FName("Effect.BlockActivation.All")), FGameplayTag::RequestGameplayTag(FName("State.Ghost")), FGameplayTag::RequestGameplayTag(FName("State.Stumbled")), FGameplayTag::RequestGameplayTag(FName("State.Captured")) };

	//ActivationBlockedTags.AppendTags(FGameplayTagContainer::CreateFromArray(BlockTags));

	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ServerOnlyTermination;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	bServerRespectsRemoteAbilityCancellation = false;

	bNoCooldownIfCancelled = false;
	PostEndCooldown = 0.0f;

	UGameplayTagsManager::Get().CallOrRegister_OnDoneAddingNativeTagsDelegate(FSimpleDelegate::CreateUObject(this, &ThisClass::DoneAddingNativeTags));
}

void UIDGA_Base::DoneAddingNativeTags()
{
	if (HasAnyFlags(RF_ClassDefaultObject))
	{
		TArray<FGameplayTag> BlockTags = {
			FIDGameplayTags::Get().Effect_BlockActivation_All,
			FIDGameplayTags::Get().State_Ghost,
			FIDGameplayTags::Get().State_Stumbled,
			FIDGameplayTags::Get().State_Captured,
			FIDGameplayTags::Get().State_Dead
		};

		ActivationBlockedTags.AppendTags(FGameplayTagContainer::CreateFromArray(BlockTags));

		/*FAbilityTriggerData TriggerData;
		TriggerData.TriggerTag = FLyraGameplayTags::Get().GameplayEvent_Death;
		TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
		AbilityTriggers.Add(TriggerData);*/
	}
}

//~ Begin ActorInfo
void UIDGA_Base::SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const
{
	Super::SetCurrentActorInfo(InHandle, InActorInfo);

	OwnerPawn = Cast<APawn>(InActorInfo->AvatarActor);
	check(OwnerPawn);
	
	OwnerASC = Cast<UIDASC_Base>(InActorInfo->AbilitySystemComponent);
	check(OwnerASC);

	OwnerPlayerController = Cast<AIDPlayerController>(InActorInfo->PlayerController);
	//check(OwnerPlayerController);
}
//~ End ActorInfo

//~ Begin Costs
bool UIDGA_Base::CheckCanActivateAbility() const
{
	return CanActivateAbility(CurrentSpecHandle, CurrentActorInfo);
}

bool UIDGA_Base::CheckCost(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, FGameplayTagContainer* OutOptionalRelevantTags) const
{
	const bool bSuccess = Super::CheckCost(InHandle, InActorInfo, OutOptionalRelevantTags) && K2_CheckCost(*InActorInfo);

	if (!bSuccess)
	{
		K2_OnCheckCostFailed();
	}
	return bSuccess;
}

bool UIDGA_Base::K2_CheckCost_Implementation(const FGameplayAbilityActorInfo& InActorInfo) const
{
	return true;
}
//~ End Costs

//~ Begin Events
void UIDGA_Base::ActivateAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, const FGameplayEventData* InTriggerEventData)
{
	Super::ActivateAbility(InHandle, InActorInfo, InActivationInfo, InTriggerEventData);
}

void UIDGA_Base::CancelAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateCancelAbility)
{
	if (DelayedEndAbilityTask && !DelayedEndAbilityTask->IsFinished())
	{
		return;
	}
	Super::CancelAbility(InHandle, InActorInfo, InActivationInfo, bReplicateCancelAbility);
}

void UIDGA_Base::EndAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (DelayedEndAbilityTask && !DelayedEndAbilityTask->IsFinished())
	{
		return;
	}
	if (bNoCooldownIfCancelled && bWasCancelled)
	{
		SetCurrentCooldownInfo(0.0f);

		Super::EndAbility(InHandle, InActorInfo, InActivationInfo, bReplicateEndAbility, bWasCancelled);
	}
	else
	{
		SetCurrentCooldownInfo(PostEndCooldown);

		if (PostEndCooldown > 0.0f)
		{
			bDelayedReplicateEndAbility = bReplicateEndAbility;
			bDelayedWasCancelled = bWasCancelled;

			for (int32 SampleIndex = ActiveTasks.Num() - 1; SampleIndex >= 0 && ActiveTasks.Num() > 0; --SampleIndex)
			{
				UGameplayTask* SampleTask = ActiveTasks[SampleIndex];

				if (SampleTask)
				{
					SampleTask->TaskOwnerEnded();
				}
			}
			ActiveTasks.Reset();

			K2_OnAbilityEndWithCooldown(PostEndCooldown);

			DelayedEndAbilityTask = UAbilityTask_WaitDelay::WaitDelay(this, PostEndCooldown);
			DelayedEndAbilityTask->OnFinish.AddDynamic(this, &UIDGA_Base::DelayedEndAbility);
			DelayedEndAbilityTask->ReadyForActivation();
		}
		else
		{
			Super::EndAbility(InHandle, InActorInfo, InActivationInfo, bReplicateEndAbility, bWasCancelled);
		}
	}
}
//~ End Events

//~ Begin Input
bool UIDGA_Base::IsInputPressed() const
{
	FGameplayAbilitySpec* AbilitySpec = GetCurrentAbilitySpec();
	return AbilitySpec && AbilitySpec->InputPressed;
}
//~ End Input

//~ Begin Extentions
void UIDGA_Base::DelayedEndAbility()
{
	Super::EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, bDelayedReplicateEndAbility, bDelayedWasCancelled);
}
//~ End Extentions

//~ Begin Cooldown
void UIDGA_Base::SetCurrentCooldownInfo(float InCooldownTimeLeft)
{
	LastUpdatedCooldownTimeLeft = InCooldownTimeLeft;

	OnCooldownInfoChanged.Broadcast();

	if (OwnerPawn->IsLocallyControlled())
	{
		UIDWidgetSubsystem::NotifyLocalCooldownInfoChanged();
	}
}
//~ End Cooldown
