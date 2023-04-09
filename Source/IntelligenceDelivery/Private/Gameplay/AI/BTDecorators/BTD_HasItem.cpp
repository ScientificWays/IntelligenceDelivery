// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_HasItem.h"

#include "Gameplay/Characters/IDCharacter_Base.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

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
			if (AIDCharacter_Base* OwnerCharacter = OwnerController->GetPawn<AIDCharacter_Base>())
			{
				UIDASC_Character* OwnerCharacterASC = OwnerCharacter->GetCharacterASC();

				if (OwnerCharacterASC->GetSlotDataBySlotType(BySlotType).ItemCache.ItemData)
				{
					return true;
				}
			}
		}
	}
	return false;
}
