// Scientific Ways

#include "AI/Services/BTS_GetNearestToNextPossiblePathHint.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "Mapping/NavHint.h"

UBTS_GetNearestToNextPossiblePathHint::UBTS_GetNearestToNextPossiblePathHint()
{
	NodeName = TEXT("Get nearest to path hint");

	AgentEntryPointKey.AllowNoneAsValue(true);

	HintLocationKey.AllowNoneAsValue(true);
}

void UBTS_GetNearestToNextPossiblePathHint::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	AAIController* OwnerController = OwnerComp.GetAIOwner();
	UBlackboardComponent* OwnerBlackboardComponent = OwnerComp.GetBlackboardComponent();

	if (OwnerController && OwnerBlackboardComponent)
	{
		UWorld* World = GetWorld();

		AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
		AIDGameMode* IDGameMode = World->GetAuthGameMode<AIDGameMode>();

		if (IDGameState && IDGameMode)
		{
			const FTeamData& AgentTeamData = IDGameState->GetTeamData(FTeamIdentity(FDefaultTeamNames::Agents));

			AAnalyst* Analyst = IDGameMode->GetAnalyst();

			TArray<APlayerCharacter*> PlayerCharacterArray;

			IDGameState->GetTeamUniqueSlotPlayerCharacterArray(FTeamIdentity(FDefaultTeamNames::Agents), PlayerCharacterArray, true);

			TArray<AActor*> AllHintActorArray;

			UGameplayStatics::GetAllActorsOfClass(World, ANavHint::StaticClass(), AllHintActorArray);

			TArray<AActor*> AllRequiredHintActorArray;

			for (AActor* HintActor : AllHintActorArray)
			{
				if (Cast<ANavHint>(HintActor)->ActorHasTag(NavHintName))
				{
					AllRequiredHintActorArray.Add(HintActor);
				}
			}
			FVector GroupCenter = Analyst->GetGroupCenter(PlayerCharacterArray);

			FHitResult HitResult;

			bool SuitableDistancePassed = false;

			float MinDistance = MAX_FLT;

			AActor* NearestToPathPlace = nullptr;

			FVector FirstVisiblePathPoint;

			TArray<FVector> OutNextLocationArray;

			Analyst->GetNextPossibleGroupLocationArray(PlayerCharacterArray, 20000.f, OutNextLocationArray);

			for (FVector NextLoc : OutNextLocationArray)
			{
				//DrawDebugBox(GetWorld(), NextLoc, FVector(10, 10, 10), FColor::Red, false, 5, 1, 5);
			}

			for (AActor* RequiredHintActor : AllRequiredHintActorArray)
			{
				FVector RequiredHintActorLocation = RequiredHintActor->GetActorLocation() + FVector(0.f, 0.f, 150.f);

				if ((RequiredHintActorLocation - GroupCenter).Size() < 25000.f)
				{
					for (FVector NextLocation : OutNextLocationArray)
					{
						float CurrDistance = (NextLocation - RequiredHintActorLocation).Size();

						if (CurrDistance < 8000.f)
						{
							SuitableDistancePassed = true;

							if (!World->LineTraceSingleByChannel(HitResult, NextLocation, RequiredHintActorLocation, ECC_GameTraceChannel5))
							{
								if (CurrDistance < MinDistance)
								{
									MinDistance = CurrDistance;

									NearestToPathPlace = RequiredHintActor;

									FirstVisiblePathPoint = NextLocation;
								}
								SuitableDistancePassed = false;

								break;
							}
						}
						else if (SuitableDistancePassed)
						{
							SuitableDistancePassed = false;

							break;
						}
					}
				}
			}
			OwnerBlackboardComponent->SetValueAsVector(AgentEntryPointKey.SelectedKeyName, FirstVisiblePathPoint);

			if (NearestToPathPlace)
			{
				OwnerBlackboardComponent->SetValueAsVector(HintLocationKey.SelectedKeyName, NearestToPathPlace->GetActorLocation());
			}
		}
	}
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}
