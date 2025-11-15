// Scientific Ways

#include "GAS/IDGA_Base.h"

#include "Framework/IDPlayerController.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDGameplayTags.h"

#include "Widgets/IDWidgetSubsystem.h"

#include "GameplayTagsManager.h"

UIDGA_Base::UIDGA_Base()
{
	auto AbilityTagsContainer = FGameplayTagContainer(FIDGameplayTags::Ability_CancelBy_Stumbled);
	AbilityTagsContainer.AddTag(FIDGameplayTags::Ability_CancelBy_Captured);
	AbilityTagsContainer.AddTag(FIDGameplayTags::Ability_CancelBy_Incapped);
	SetAssetTags(AbilityTagsContainer);

	ActivationBlockedTags.AddTag(FIDGameplayTags::Effect_BlockActivation_All);
	ActivationBlockedTags.AddTag(FIDGameplayTags::State_Ghost);
	ActivationBlockedTags.AddTag(FIDGameplayTags::State_Stumbled);
	ActivationBlockedTags.AddTag(FIDGameplayTags::State_Captured);
	ActivationBlockedTags.AddTag(FIDGameplayTags::State_Dead);

	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ServerOnlyTermination;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	bServerRespectsRemoteAbilityCancellation = false;

	bNoCooldownIfCancelled = false;
	PostEndCooldown = 0.0f;

	//UGameplayTagsManager::Get().CallOrRegister_OnDoneAddingNativeTagsDelegate(FSimpleDelegate::CreateUObject(this, &ThisClass::DoneAddingNativeTags));
}

/*void UIDGA_Base::DoneAddingNativeTags()
{
	if (HasAnyFlags(RF_ClassDefaultObject))
	{
		TArray<FGameplayTag> BlockTags = {
			FIDGameplayTags::Effect_BlockActivation_All,
			FIDGameplayTags::State_Ghost,
			FIDGameplayTags::State_Stumbled,
			FIDGameplayTags::State_Captured,
			FIDGameplayTags::State_Dead
		};

		ActivationBlockedTags.AppendTags(FGameplayTagContainer::CreateFromArray(BlockTags));

		//FAbilityTriggerData TriggerData;
		//TriggerData.TriggerTag = FLyraGameplayTags::Get().GameplayEvent_Death;
		//TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
		//AbilityTriggers.Add(TriggerData);
	}
}*/

//~ Begin ActorInfo
void UIDGA_Base::SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const // UGameplayAbility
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

bool UIDGA_Base::CheckCost(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, FGameplayTagContainer* OutOptionalRelevantTags) const // UGameplayAbility
{
	const bool bSuccess = Super::CheckCost(InHandle, InActorInfo, OutOptionalRelevantTags) && BP_CheckCost(*InActorInfo);

	if (!bSuccess)
	{
		BP_OnCheckCostFailed();
	}
	return bSuccess;
}

bool UIDGA_Base::BP_CheckCost_Implementation(const FGameplayAbilityActorInfo& InActorInfo) const
{
	return true;
}
//~ End Costs

//~ Begin Events
void UIDGA_Base::ActivateAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, const FGameplayEventData* InTriggerEventData) // UGameplayAbility
{
	Super::ActivateAbility(InHandle, InActorInfo, InActivationInfo, InTriggerEventData);
}

void UIDGA_Base::CancelAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateCancelAbility) // UGameplayAbility
{
	Super::CancelAbility(InHandle, InActorInfo, InActivationInfo, bReplicateCancelAbility);
}

void UIDGA_Base::EndAbility(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, const FGameplayAbilityActivationInfo InActivationInfo, bool bReplicateEndAbility, bool bInWasCancelled) // UGameplayAbility
{
	if (IsEndAbilityValid(InHandle, InActorInfo))
	{
		if (bNoCooldownIfCancelled && bInWasCancelled)
		{

		}
		else if (PostEndCooldown > 0.0f)
		{
			if (UIDASC_Base* CurrentOwnerASC = Cast<UIDASC_Base>(InActorInfo->AbilitySystemComponent))
			{
				CurrentOwnerASC->SetAbilityPostEndCooldownTime(GetClass()->GetDefaultObject<UIDGA_Base>(), PostEndCooldown);
				SetCurrentVisualCooldown(PostEndCooldown);
				BP_OnAbilityEndWithCooldown(PostEndCooldown);
			}
		}
		Super::EndAbility(InHandle, InActorInfo, InActivationInfo, bReplicateEndAbility, bInWasCancelled);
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

//~ Begin Cooldown
void UIDGA_Base::SetCurrentVisualCooldown(float InCurrentVisualCooldown)
{
	CurrentVisualCooldown = InCurrentVisualCooldown;

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnAbilityVisualCooldownChanged.Broadcast(this);
	}
}

bool UIDGA_Base::CheckCooldown(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo, FGameplayTagContainer* InOutOptionalRelevantTags) const // UGameplayAbility
{
	if (UIDASC_Base* ActorInfoASC = Cast<UIDASC_Base>(InActorInfo->AbilitySystemComponent))
	{
		if (ActorInfoASC->GetAbilityPostEndCooldownTimeLeft(GetClass()->GetDefaultObject<UIDGA_Base>()) > 0.0f)
		{
			return false;
		}
	}
	return Super::CheckCooldown(InHandle, InActorInfo, InOutOptionalRelevantTags);
}
//~ End Cooldown
