// Scientific Ways

#include "AI/Decorators/BTD_IsInCover.h"

//#include "Gameplay/Types_Gameplay.h"
#include "AI/IDAIController.h"
#include "AI/CrowdManager/IDCrowdManager.h"

UBTD_IsInCover::UBTD_IsInCover()
{
	IDCrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

	NodeName = TEXT("Is in cover");

	InEnemyPotentialEmergencePointKey.AllowNoneAsValue(true);
}

bool UBTD_IsInCover::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				UWorld* World = GetWorld();

				TArray<FVector> EnemyPotentialEmergencePoint;

				EnemyPotentialEmergencePoint.Add(OwnerBlackboardComponent->GetValueAsVector(InEnemyPotentialEmergencePointKey.SelectedKeyName));

				return IDCrowdManager->IsCrowdPawnInCover(OwnerPawn, EnemyPotentialEmergencePoint);
			}
		}
	}
	return false;
}
