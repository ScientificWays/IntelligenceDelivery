// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_CanPlaceBuilding.h"

#include "Gameplay/IDPreview.h"
#include "Gameplay/Characters/IDCharacter_Base.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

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
			if (AIDCharacter_Base* OwnerCharacter = OwnerController->GetPawn<AIDCharacter_Base>())
			{
				UIDASC_Character* OwnerCharacterASC = OwnerCharacter->GetCharacterASC();

				AIDPreview* PreviewActor = OwnerCharacterASC->GetPreviewActor();

				return (PreviewActor && PreviewActor->CanBePlaced());
			}
		}
	}
	return false;
}
