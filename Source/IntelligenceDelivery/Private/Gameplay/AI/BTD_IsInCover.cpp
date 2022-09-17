// Scientific Ways

#include "Gameplay/AI/BTD_IsInCover.h"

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
					if (const FAttackingGroup* OwnerAttackingGroup = OwnerController->CrowdManager->GetAttackingGroup(OwnerPawn))
					{
						const TArray<FAttackingGroup>& AllAttackingGroupArray = OwnerController->CrowdManager->GetAllAttackingGroupArray();

						if (AllAttackingGroupArray.Num() < 2) return false; 

						UWorld* World = GetWorld();

						FVector OwnerLocation = OwnerPawn->GetActorLocation() + FVector(0.f, 0.f, -30.f);

						for (int32 GroupI = 0; GroupI < AllAttackingGroupArray.Num(); GroupI++)
						{
							if (AllAttackingGroupArray[GroupI].TeamName != OwnerAttackingGroup->TeamName)
							{
								for (int32 PawnI = 0; PawnI < AllAttackingGroupArray[GroupI].AttackingPawnArray.Num(); PawnI++)
								{
									if (!World->LineTraceTestByChannel(OwnerLocation, AllAttackingGroupArray[GroupI].AttackingPawnArray[PawnI]->GetActorLocation(), ECC_OnlyCharacterIgnore))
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