// Scientific Ways

#include "AI/Decorators/BTD_CanPlace.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDAbilitySystemGlobals.h"

UBTD_CanPlace::UBTD_CanPlace()
{
	NodeName = TEXT("Can Place");

	INIT_DECORATOR_NODE_NOTIFY_FLAGS();

	bCreateNodeInstance = true;

	bNotifyObserverOnStateChanged = true;
}

//~ Begin Decorator
void UBTD_CanPlace::OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) // UBTNode
{
	Super::OnInstanceCreated(InOwnerTree);
	OwnerTree = &InOwnerTree;
}

void UBTD_CanPlace::OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTDecorator
{
	Super::OnBecomeRelevant(InOwnerTree, InNodeMemory);

	if (bNotifyObserverOnStateChanged)
	{
		if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
		{
			if (UIDASC_Base* OwnerASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(OwnerController->GetPawn()))
			{
				return OwnerASC->OnPreviewActorStateChanged.AddDynamic(this, &UBTD_CanPlace::OnPreviewActorStateChangedCallback);
			}
		}
	}
}

void UBTD_CanPlace::OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTDecorator
{
	Super::OnCeaseRelevant(InOwnerTree, InNodeMemory);

	if (bNotifyObserverOnStateChanged)
	{
		if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
		{
			if (UIDASC_Base* OwnerASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(OwnerController->GetPawn()))
			{
				return OwnerASC->OnPreviewActorStateChanged.RemoveDynamic(this, &UBTD_CanPlace::OnPreviewActorStateChangedCallback);
			}
		}
	}
}

bool UBTD_CanPlace::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UIDASC_Base* OwnerASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(OwnerController->GetPawn()))
		{
			return OwnerASC->CanPlacePreviewActor();
		}
	}
	return false;
}

void UBTD_CanPlace::OnPreviewActorStateChangedCallback()
{
	check(OwnerTree);
	OwnerTree->RequestExecution(this);
}
//~ End Decorator
