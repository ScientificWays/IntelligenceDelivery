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
		if (FAIGridPoint* StoredGridPoint = OwnerController->StoredAIGridPoint)
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (OwnerController->CrowdManager)
				{
					if (const FAttackingTeam* OwnerAttackingTeam = OwnerController->CrowdManager->GetAttackingTeam(OwnerPawn))
					{
						const TArray<FAttackingTeam>& AllAttackingTeamArray = OwnerController->CrowdManager->GetAllAttackingTeamArray();

						if (AllAttackingTeamArray.Num() < 2) return false; 

						UWorld* World = GetWorld();

						FVector OwnerLocation = OwnerPawn->GetActorLocation() + FVector(0.f, 0.f, -30.f);

						for (int32 GroupI = 0; GroupI < AllAttackingTeamArray.Num(); GroupI++)
						{
							if (AllAttackingTeamArray[GroupI].TeamName != OwnerAttackingTeam->TeamName)
							{
								for (int32 PawnI = 0; PawnI < AllAttackingTeamArray[GroupI].AttackingPawnArray.Num(); PawnI++)
								{
									if (!World->LineTraceTestByChannel(OwnerLocation, AllAttackingTeamArray[GroupI].AttackingPawnArray[PawnI]->GetActorLocation(), ECC_OnlyCharacterIgnore))
									{
										return false;
									}
								}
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