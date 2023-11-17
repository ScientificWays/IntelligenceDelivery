// Scientific Ways

#include "AI/Tasks/BTT_WeaponSwitch.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTT_WeaponSwitch::UBTT_WeaponSwitch()
{
	NodeName = TEXT("Weapon switch");

	INIT_TASK_NODE_NOTIFY_FLAGS();

	bSkipDepleted = true;
	bUseSlotType = false;
}

//~ Begin Task
FString UBTT_WeaponSwitch::GetStaticDescription() const // UBTNode
{
	FString SwitchDescription = TEXT("");

	if (bUseSlotType)
	{
		static const UEnum* SlotTypeEnum = StaticEnum<ESlotType>();
		SwitchDescription = SlotTypeEnum->GetNameStringByIndex(static_cast<int32>(SlotType));
	}
	else if (WeaponAssetClass)
	{
		SwitchDescription = WeaponAssetClass->GetName();
	}
	return FString::Printf(TEXT("Switch to: %s"), *SwitchDescription);
}

EBTNodeResult::Type UBTT_WeaponSwitch::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTaskNode
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
		{
			if (bUseSlotType)
			{
				return OwnerASC->TrySwitchWeaponBySlotType(SlotType) ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
			}
			else
			{
				return OwnerASC->TrySwitchWeaponByWeaponAssetClass(WeaponAssetClass, bSkipDepleted) ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
			}
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task
