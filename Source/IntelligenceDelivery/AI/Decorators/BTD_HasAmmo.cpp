// Scientific Ways

#include "AI/Decorators/BTD_HasAmmo.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTD_HasAmmo::UBTD_HasAmmo()
{
	NodeName = TEXT("Has ammo");

	INIT_DECORATOR_NODE_NOTIFY_FLAGS();

	SlotType = ESlotType::Active;
}

//~ Begin Decorator
FString UBTD_HasAmmo::GetStaticDescription() const // UBTNode
{
	static const UEnum* SlotTypeEnum = StaticEnum<ESlotType>();
	FString SlotTypeDescription = SlotTypeEnum->GetNameStringByIndex(static_cast<int32>(SlotType));
	return FString::Printf(TEXT("Check has ammo in %s slot"), *SlotTypeDescription);
}

bool UBTD_HasAmmo::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
		{
			return OwnerASC->CheckHasAmmoBySlotType(SlotType);
		}
	}
	return false;
}
//~ End Decorator
