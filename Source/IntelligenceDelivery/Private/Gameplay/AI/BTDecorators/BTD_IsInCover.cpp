// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_IsInCover.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDCrowdManager.h"

UBTD_IsInCover::UBTD_IsInCover()
{
	NodeName = "Is In Cover";
}

bool UBTD_IsInCover::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(OwnerComp.GetAIOwner()))
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (UIDCrowdManager* IDCrowdManager = OwnerController->CrowdManager)
			{
				if (TScriptInterface<ITeamInterface> OwnerTeamInterface = OwnerPawn)
				{
					UWorld* World = GetWorld();

					FName OwnerTeamName = OwnerTeamInterface->GetTeamIdentity().TeamName;

					FVector OwnerLocation = OwnerPawn->GetActorLocation();

					TMap<APawn*, FCrowdPawnData>& CrowdPawnDataMap = IDCrowdManager->GetCrowdPawnDataMap();

					for (const TPair<APawn*, FCrowdPawnData>& CrowdPawnDataPair : CrowdPawnDataMap)
					{
						if (CrowdPawnDataPair.Value.TeamName == OwnerTeamName) continue;

						if (!World->LineTraceTestByChannel(CrowdPawnDataPair.Key->GetActorLocation(), OwnerLocation, ECC_OnlyCharacterIgnore))
						{
							return false;
						}
					}
					return true;
				}
			}
		}
	}
	return false;
}