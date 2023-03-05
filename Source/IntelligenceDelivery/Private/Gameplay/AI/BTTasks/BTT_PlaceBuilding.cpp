// Scientific Ways

#include "Gameplay/AI/BTTasks/BTT_PlaceBuilding.h"

#include "Gameplay/IDPreview.h"
#include "Gameplay/Characters/IDCharacter_Base.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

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
			if (AIDCharacter_Base* OwnerCharacter = OwnerController->GetPawn<AIDCharacter_Base>())
			{
				UIDASC_Character* OwnerCharacterASC = OwnerCharacter->GetCharacterASC();

				AIDPreview* PreviewActor = OwnerCharacterASC->GetPreviewActor();

				if (PreviewActor && PreviewActor->CanBePlaced())
				{
					OwnerCharacterASC->InputConfirm();

					//check(PreviewActor == nullptr);
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
