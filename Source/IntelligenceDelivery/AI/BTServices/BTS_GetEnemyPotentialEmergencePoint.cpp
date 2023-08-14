// Scientific Ways

#include "AI/BTServices/BTS_GetEnemyPotentialEmergencePoint.h"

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

void UBTS_GetEnemyPotentialEmergencePoint::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				FVector OutPoint = FVector::ZeroVector;

				if (IDAIController->CrowdManager)
				{
					float RelevantLastSeenEnemyLocationAge = NULL;

					bool bHasRelevantPerceivedEnemyLastLocation = IDAIController->CrowdManager->GetRelevantPerceivedEnemyLastLocation(OwnerPawn, OutPoint, RelevantLastSeenEnemyLocationAge);
					
					OutPoint += (bEyeLocation ? FVector(0.0f, 0.0f, OwnerPawn->BaseEyeHeight) : FVector::ZeroVector);

					if (!bHasRelevantPerceivedEnemyLastLocation || RelevantLastSeenEnemyLocationAge > AcceptableLastSeenEnemyLocationAge)
					{
						TArray<FVector> EnemyPotentialEmergenceLocationArray;

						IDAIController->CrowdManager->GetPointsBorderingWithCoveredAIGridPoints(OwnerPawn, EnemyPotentialEmergenceLocationArray);

						// Need to make it better (instead simple random)

						if (!EnemyPotentialEmergenceLocationArray.IsEmpty())
						{
							OutPoint = EnemyPotentialEmergenceLocationArray[FMath::RandRange(0, EnemyPotentialEmergenceLocationArray.Num() - 1)] + FVector(0.0f, 0.0f, 90.0f);
						}
					}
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
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
