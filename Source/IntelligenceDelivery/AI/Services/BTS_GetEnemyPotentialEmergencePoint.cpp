// Scientific Ways

#include "AI/Services/BTS_GetEnemyPotentialEmergencePoint.h"

#include "AI/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"

UBTS_GetEnemyPotentialEmergencePoint::UBTS_GetEnemyPotentialEmergencePoint()
{
	NodeName = TEXT("Get enemy potential emergence point");

	//bUsePriorityFocalLocationKey.AllowNoneAsValue(true);

	//InPriorityFocalLocationKey.AllowNoneAsValue(true);

	OutEnemyPotentialEmergencePointKey.AllowNoneAsValue(true);
}

void UBTS_GetEnemyPotentialEmergencePoint::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				if (IDAIController->CrowdManager)
				{
					TArray<FVector> EnemyPotentialEmergenceLocationArray;

					IDAIController->CrowdManager->GetPointsBorderingWithCoveredAIGridPoints(OwnerPawn, EnemyPotentialEmergenceLocationArray);

					float RelevantLastSeenEnemyLocationAge = NULL;

					FVector RelevantPerceivedEnemyLastLocation(0);

					bool bHasRelevantPerceivedEnemyLastLocation = IDAIController->CrowdManager->TryGetRelevantPerceivedEnemyLastLocation(OwnerPawn, RelevantPerceivedEnemyLastLocation, RelevantLastSeenEnemyLocationAge);
					
					FVector OutPoint = RelevantPerceivedEnemyLastLocation;

					float CurrentSquaredDistance = NULL;

					float MinSquaredDistance = MAX_FLT;

					if (bHasRelevantPerceivedEnemyLastLocation && RelevantLastSeenEnemyLocationAge < AcceptableLastSeenEnemyLocationAge)
					{
						for (FVector& OpenedBorderingPoint : EnemyPotentialEmergenceLocationArray)
						{
							CurrentSquaredDistance = (RelevantPerceivedEnemyLastLocation - OpenedBorderingPoint).SizeSquared();

							if (CurrentSquaredDistance < MinSquaredDistance)
							{
								MinSquaredDistance = CurrentSquaredDistance;

								OutPoint = OpenedBorderingPoint;
							}
						}
					}
					else
					{
						if (!EnemyPotentialEmergenceLocationArray.IsEmpty())
						{
							OutPoint = EnemyPotentialEmergenceLocationArray[FMath::RandRange(0, EnemyPotentialEmergenceLocationArray.Num() - 1)] + FVector(0.0f, 0.0f, 90.0f);
						}
					}
					OutPoint += FVector(0.0f, 0.0f, 190.0f);

					BlackboardComponent->SetValueAsVector(OutEnemyPotentialEmergencePointKey.SelectedKeyName, OutPoint);

					if (bDrawDebug)
					{
						DrawDebugLine(GetWorld(), OwnerPawn->GetPawnViewLocation(), OutPoint + FVector(0, 0, -90), FColor(245, 66, 197) /*Pink*/, false, InDeltaSeconds, 0, 5);

						DrawDebugBox(GetWorld(), OutPoint + FVector(0, 0, -90), FVector(10, 10, 10), FColor(245, 66, 197) /*Pink*/, false, InDeltaSeconds, 0, 5.0f);

						DrawDebugString(GetWorld(), OutPoint + FVector(0, 0, -90), TEXT("Enemy Potential Emergence Point"), 0, FColor(245, 66, 197) /*Pink*/, InDeltaSeconds, false, 1);
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
