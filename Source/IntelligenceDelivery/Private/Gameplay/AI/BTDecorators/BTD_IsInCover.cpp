// Scientific Ways

#include "Gameplay/AI/BTDecorators/BTD_IsInCover.h"

//#include "Gameplay/Types_Gameplay.h"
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
	return false;
}