// Scientific Ways

#include "AI/Decorators/BTD_CheckItemType.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTD_CheckItemType::UBTD_CheckItemType()
{
	NodeName = TEXT("Check item type");

	INIT_DECORATOR_NODE_NOTIFY_FLAGS();

	bCreateNodeInstance = true;

	bNotifyObserverOnActiveItemChanged = true;
}

//~ Begin Decorator
FString UBTD_CheckItemType::GetStaticDescription() const // UBTNode
{
	static const UEnum* ItemTypeEnum = StaticEnum<EItemType>();
	FString ItemTypeDescription = ItemTypeEnum->GetNameStringByIndex(static_cast<int32>(ItemType));

	return FString::Printf(TEXT("%s: %s"), *Super::GetStaticDescription(), *ItemTypeDescription);
}

void UBTD_CheckItemType::OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) // UBTNode
{
	Super::OnInstanceCreated(InOwnerTree);
	OwnerTree = &InOwnerTree;
}

void UBTD_CheckItemType::OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTDecorator
{
	Super::OnBecomeRelevant(InOwnerTree, InNodeMemory);

	if (bNotifyObserverOnActiveItemChanged)
	{
		if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
		{
			if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
			{
				OwnerASC->OnActiveItemChangedDelegate.AddDynamic(this, &UBTD_CheckItemType::OnActiveItemChangedCallback);
			}
		}
	}
}

void UBTD_CheckItemType::OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTDecorator
{
	Super::OnCeaseRelevant(InOwnerTree, InNodeMemory);

	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
		{
			OwnerASC->OnActiveItemChangedDelegate.RemoveDynamic(this, &UBTD_CheckItemType::OnActiveItemChangedCallback);
		}
	}
}

bool UBTD_CheckItemType::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
		{
			if (const FItemData* ItemData = OwnerASC->GetItemCacheBySlotType(ESlotType::Active).ItemData)
			{
				return ItemData->ItemType == ItemType;
			}
		}
	}
	return false;
}

void UBTD_CheckItemType::OnActiveItemChangedCallback()
{
	check(OwnerTree);
	OwnerTree->RequestExecution(this);
}
//~ End Decorator
