// Scientific Ways

#include "Gameplay/AI/BTTasks/BTT_PlaceBuilding.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/IDPreview.h"

#include "Interfaces/CharacterInterface.h"

UBTT_PlaceBuilding::UBTT_PlaceBuilding()
{
	NodeName = TEXT("Place Building");
}

EBTNodeResult::Type UBTT_PlaceBuilding::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* OwnerController = OwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent())
		{
			if (TScriptInterface<ICharacterInterface> OwnerCharacterInterface = OwnerController->GetPawn())
			{
				UIDASC_Character* ASC = OwnerCharacterInterface->GetASC();

				AIDPreview* PreviewActor = ASC->GetPreviewActor();

				if (PreviewActor && PreviewActor->CanBePlaced())
				{
					ASC->InputConfirm();

					//check(PreviewActor == nullptr);
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
