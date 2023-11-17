// Scientific Ways

#include "AI/Decorators/BTD_CheckWeaponClass.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTD_CheckWeaponClass::UBTD_CheckWeaponClass()
{
	NodeName = TEXT("Check weapon class");

	INIT_DECORATOR_NODE_NOTIFY_FLAGS();

	bCreateNodeInstance = true;
	bNotifyObserverOnActiveWeaponChanged = true;
}

//~ Begin Decorator
FString UBTD_CheckWeaponClass::GetStaticDescription() const // UBTNode
{
	FString WeaponTypeDescription = WeaponAssetClass->GetName();

	return FString::Printf(TEXT("%s: %s"), *Super::GetStaticDescription(), *WeaponTypeDescription);
}

void UBTD_CheckWeaponClass::OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) // UBTNode
{
	Super::OnInstanceCreated(InOwnerTree);
	OwnerTree = &InOwnerTree;
}

void UBTD_CheckWeaponClass::OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTDecorator
{
	Super::OnBecomeRelevant(InOwnerTree, InNodeMemory);

	if (bNotifyObserverOnActiveWeaponChanged)
	{
		if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
		{
			if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
			{
				OwnerASC->OnActiveWeaponChangedDelegate.AddDynamic(this, &UBTD_CheckWeaponClass::OnActiveWeaponChangedCallback);
			}
		}
	}
}

void UBTD_CheckWeaponClass::OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTDecorator
{
	Super::OnCeaseRelevant(InOwnerTree, InNodeMemory);

	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
		{
			OwnerASC->OnActiveWeaponChangedDelegate.RemoveDynamic(this, &UBTD_CheckWeaponClass::OnActiveWeaponChangedCallback);
		}
	}
}

bool UBTD_CheckWeaponClass::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Character* OwnerASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(OwnerController->GetPawn()))
		{
			if (const UWeaponDataAsset* WeaponAsset = OwnerASC->GetWeaponBySlotType(ESlotType::Active).Asset)
			{
				return WeaponAsset->IsA(WeaponAssetClass);
			}
		}
	}
	return false;
}

void UBTD_CheckWeaponClass::OnActiveWeaponChangedCallback()
{
	check(OwnerTree);
	OwnerTree->RequestExecution(this);
}
//~ End Decorator
