// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_HasItem.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Interfaces/CharacterInterface.h"

UBTD_HasItem::UBTD_HasItem()
{
	NodeName = TEXT("Has item");
}

bool UBTD_HasItem::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboard = OwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (TScriptInterface<ICharacterInterface> OwnerCharacterInterface = OwnerPawn)
				{
					UIDASC_Character* ASC = OwnerCharacterInterface->GetASC();

					if (ASC->GetInventorySlot(BySlotType).ItemCache.ItemData)
					{
						return true;
					}
				}
			}
		}
	}
	return false;
}
