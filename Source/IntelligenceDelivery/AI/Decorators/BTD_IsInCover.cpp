// Scientific Ways

#include "AI/Decorators/BTD_IsInCover.h"

//#include "Gameplay/Types_Gameplay.h"
#include "AI/IDAIController.h"
#include "AI/IDCrowdManager.h"

UBTD_IsInCover::UBTD_IsInCover()
{
	NodeName = TEXT("Is in cover");

	InEnemyPotentialEmergencePointKey.AllowNoneAsValue(true);
}

bool UBTD_IsInCover::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				UWorld* World = GetWorld();

				FVector EnemyPotentialEmergencePoint = OwnerBlackboardComponent->GetValueAsVector(InEnemyPotentialEmergencePointKey.SelectedKeyName);

				if (!World->LineTraceTestByChannel(EnemyPotentialEmergencePoint, OwnerPawn->GetActorLocation(), ECC_OnlyCharacterIgnore))
				{
					return false;
				}
				if (UIDCrowdManager* IDCrowdManager = IDAIController->CrowdManager)
				{
					if (TScriptInterface<ITeamInterface> OwnerTeamInterface = OwnerPawn)
					{
						const FName& OwnerTeamName = OwnerTeamInterface->GetTeamIdentity().TeamName;

						FVector OwnerLocation = OwnerPawn->GetActorLocation();

						TArray<FCrowdPawnData*>& CrowdPawnDataArray = IDCrowdManager->GetCrowdPawnDataArray();

						for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
						{
							if (CrowdPawnData->TeamName == OwnerTeamName) continue;

							if (!World->LineTraceTestByChannel(CrowdPawnData->Vertex->GetActorLocation(), OwnerLocation, ECC_OnlyCharacterIgnore))
							{
								return false;
							}
						}
						return true;
					}
				}
			}
		}
	}
	return false;
}
