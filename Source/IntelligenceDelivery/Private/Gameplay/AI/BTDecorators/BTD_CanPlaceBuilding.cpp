// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_CanPlaceBuilding.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/IDPreview.h"

#include "Interfaces/CharacterInterface.h"

UBTD_CanPlaceBuilding::UBTD_CanPlaceBuilding()
{
	NodeName = TEXT("Can Place Building");
}

bool UBTD_CanPlaceBuilding::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent())
		{
			if (TScriptInterface<ICharacterInterface> OwnerCharacterInterface = OwnerController->GetPawn())
			{
				UIDASC_Character* ASC = OwnerCharacterInterface->GetASC();

				AIDPreview* PreviewActor = ASC->GetPreviewActor();

				return (PreviewActor && PreviewActor->CanBePlaced());
			}
		}
	}
	return false;
}
