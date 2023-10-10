// Scientific Ways

#include "AI/Tasks/BTT_ItemSwitch.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTT_ItemSwitch::UBTT_ItemSwitch()
{
	NodeName = TEXT("Item switch");

	INIT_TASK_NODE_NOTIFY_FLAGS();

	bSkipDepleted = true;
	bUseSlotType = false;
}

//~ Begin Task
FString UBTT_ItemSwitch::GetStaticDescription() const // UBTNode
{
	FString SwitchDescription = TEXT("");

	if (bUseSlotType)
	{
		static const UEnum* SlotTypeEnum = StaticEnum<ESlotType>();
		SwitchDescription = SlotTypeEnum->GetNameStringByIndex(static_cast<int32>(SlotType));
	}
	else
	{
		static const UEnum* ItemTypeEnum = StaticEnum<EItemType>();
		SwitchDescription = ItemTypeEnum->GetNameStringByIndex(static_cast<int32>(ItemType));
	}
	return FString::Printf(TEXT("Switch to: %s"), *Super::GetStaticDescription(), *SwitchDescription);
}

EBTNodeResult::Type UBTT_ItemSwitch::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTaskNode
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
		{
			if (bUseSlotType)
			{
				return OwnerASC->TrySwitchToItemBySlotType(SlotType) ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
			}
			else
			{
				return OwnerASC->TrySwitchToItemByItemType(ItemType, bSkipDepleted) ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
			}
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task
