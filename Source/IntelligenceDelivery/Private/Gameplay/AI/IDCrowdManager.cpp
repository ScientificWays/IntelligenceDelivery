// Scientific Ways

#include "Gameplay/AI/IDCrowdManager.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"

#include "Interfaces/ControllerInterface.h"
#include "NavigationSystemTypes.h"

FAttackingGroup::FAttackingGroup()
{
	IsCoveredGridPointForGroupArray.Init(false, FMath::Square((IDCrowdManagerConfig.AIGridParams.HalfSize * 2) / IDCrowdManagerConfig.AIGridParams.SpaceBetween) * IDCrowdManagerConfig.AIGridParams.MaxLayersNum);
}

UIDCrowdManager::UIDCrowdManager()
{
	AllAIGridPointArray.AddZeroed(FMath::Square((MainParams.AIGridParams.HalfSize * 2) / MainParams.AIGridParams.SpaceBetween) * MainParams.AIGridParams.MaxLayersNum);

	HavingUpdatedRelevantAIGridPointsPawnArray.Reserve(100);

	TraceDelegate.BindLambda([&](const FTraceHandle& Handle, FTraceDatum& InTraceDatum) 
	{
		OnAIGridRegenerationTrace(Handle, InTraceDatum);
	});
	NavPathQueryDelegate.BindLambda([&](uint32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr)
	{
		OnPathCheckForRelevantAIGridPointsForPawn(InUniqueQueryID, InNavigationQueryResult, InNavPathSharedPtr);
	});
}

void FPawnCluster::TryAddPotentialPawns(TArray<APawn*>& PawnArrayToPotentialAdding)
{
	for (APawn* Pawn : PawnArrayToPotentialAdding)
	{
		if (Pawn != CenterPawn && CenterPawn->GetDistanceTo(Pawn) < IDCrowdManagerConfig.PawnClusterRadius)
		{
			PawnInClusterArray.AddUnique(Pawn);
		}
	}
}

int32 UIDCrowdManager::GetAIGridPointIndex(FAIGridPoint* InAIGridPoint)
{
	for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
	{
		if (AllAIGridPointArray[i] == InAIGridPoint) return i;
	}
	return -1;
}

int32 UIDCrowdManager::GetAttackingPawnIndex(APawn* InAttackingPawn, FAttackingGroup* InAttackingGroup)
{
	FAttackingGroup* AttackingGroup = InAttackingGroup;

	if (!InAttackingGroup)
	{
		AttackingGroup = GetEditableAttackingGroup(InAttackingPawn);
	}
	if (AttackingGroup)
	{
		for (int32 i = 0; i < AttackingGroup->AttackingPawnArray.Num(); i++)
		{
			if (AttackingGroup->AttackingPawnArray[i] == InAttackingPawn) return i;
		}
	}
	return -1;
}

const FAttackingGroup* UIDCrowdManager::TryAddAttackingPawn(APawn* InPawn)
{
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	int32 Index = NULL;

	FAttackingGroup* AttackingGroupPtr = nullptr;

	if (InPawn)
	{
		if (TScriptInterface<IControllerInterface> AttackerControllerInterface = InPawn->GetController())
		{
			const FTeamIdentity& NewAttackingPawnTeam = AttackerControllerInterface->GetTeamIdentity();

			if (NewAttackingPawnTeam.TeamName != FDefaultTeams::Spectator)
			{
				for (int32 GroupIndex = 0; GroupIndex < AttackingGroupArray.Num(); GroupIndex++)
				{
					if (AttackingGroupArray[GroupIndex].TeamName == NewAttackingPawnTeam.TeamName)
					{
						for (int32 i = 0; i < AttackingGroupArray[GroupIndex].AttackingPawnArray.Num(); i++)
						{
							if (RemoveAttackingPawnIfNeed(AttackingGroupArray[GroupIndex].AttackingPawnArray[i], &AttackingGroupArray[GroupIndex]))
							{
								i--;

								continue;
							}
							if (InPawn->IsPlayerControlled())
							{
								AddAttackingPlayerPawn(InPawn);
							}
							if (AttackingGroupArray[GroupIndex].AttackingPawnArray[i] == InPawn)
							{
								AttackingGroupArray[GroupIndex].PawnUpdateTimeArray[i] = TimeSeconds;

								return &AttackingGroupArray[GroupIndex];
							}
						}
						AttackingGroupArray[GroupIndex].AttackingPawnArray.Add(InPawn);

						AttackingGroupArray[GroupIndex].PawnUpdateTimeArray.Add(TimeSeconds);

						AttackingGroupArray[GroupIndex].RelevantToPawnCoveredAIGridPointArray.Add(nullptr);

						AttackingGroupArray[GroupIndex].RelevantToPawnUncoveredAIGridPointArray.Add(nullptr);

						return &AttackingGroupArray[GroupIndex];
					}
				}
				AttackingGroupPtr = new FAttackingGroup();

				AttackingGroupArray.Add(*AttackingGroupPtr);

				AttackingGroupPtr->TeamName = NewAttackingPawnTeam.TeamName;

				AttackingGroupPtr->AttackingPawnArray.Add(InPawn);

				AttackingGroupPtr->PawnUpdateTimeArray.Add(TimeSeconds);

				AttackingGroupPtr->RelevantToPawnCoveredAIGridPointArray.Add(nullptr);

				AttackingGroupPtr->RelevantToPawnUncoveredAIGridPointArray.Add(nullptr);

				AttackingGroupArray.Add(*AttackingGroupPtr);
			}
		}
	}
	return AttackingGroupPtr;
}

FAttackingGroup* UIDCrowdManager::GetEditableAttackingGroup(APawn* InPawn)
{
	for (int32 GroupIndex = 0; GroupIndex < AttackingGroupArray.Num(); GroupIndex++)
	{
		if (AttackingGroupArray[GroupIndex].AttackingPawnArray.Contains(InPawn))
		{
			return &AttackingGroupArray[GroupIndex];
		}
	}
	return nullptr;
}

const FAttackingGroup* UIDCrowdManager::GetAttackingGroup(APawn* InPawn)
{
	return GetEditableAttackingGroup(InPawn);
}

const FAIGridPoint* UIDCrowdManager::TakeRelevantAIGridPointForPawn(APawn* InInquiringPawn, bool bCovered)
{
	if (FAttackingGroup* InquiringAttackingGroup = GetEditableAttackingGroup(InInquiringPawn))
	{
		int32 InquiringPawnIndex = GetAttackingPawnIndex(InInquiringPawn, InquiringAttackingGroup);

		if (AIDAIController* InquiringController = Cast< AIDAIController>(InInquiringPawn->GetController()))
		{
			FAIGridPoint* OutAIGridPoint;

			if (bCovered)
			{
				OutAIGridPoint = InquiringAttackingGroup->RelevantToPawnCoveredAIGridPointArray[InquiringPawnIndex];
			}
			else
			{
				OutAIGridPoint = InquiringAttackingGroup->RelevantToPawnUncoveredAIGridPointArray[InquiringPawnIndex];
			}
			if (OutAIGridPoint)
			{
				if (InquiringController->StoredAIGridPoint && InquiringController->StoredAIGridPoint->HolderPawn)
				{
					InquiringController->StoredAIGridPoint->HolderPawn = nullptr;
				}
				InquiringController->StoredAIGridPoint = OutAIGridPoint;

				InquiringController->StoredAIGridPoint->HolderPawn = InInquiringPawn;
			}
			return OutAIGridPoint;
		}
	}
	return nullptr;
}

void UIDCrowdManager::OnPathCheckForRelevantAIGridPointsForPawn(uint32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr)
{
	if (InNavigationQueryResult == ENavigationQueryResult::Success)
	{

	}
}

void UIDCrowdManager::UpdateRelevantAIGridPointsForAttackingPawn(APawn* InInquiringPawn)
{
	FAttackingGroup* InquiringAttackingGroup = GetEditableAttackingGroup(InInquiringPawn);

	if (RemoveAttackingPawnIfNeed(InInquiringPawn, InquiringAttackingGroup)) return;

	if (InInquiringPawn && InquiringAttackingGroup)
	{
		struct FAIGridPointToCheck
		{
			FAIGridPoint* AIGridPoint = nullptr;

			int32 BaseIndex = -1;

			float PathLength = MAX_FLT;
		};
		TArray<FAIGridPointToCheck> SortedByPathLengthPointToCheckArray;

		SortedByPathLengthPointToCheckArray.Reserve(AllAIGridPointArray.Num());

		if (RemoveAttackingPawnIfNeed(InInquiringPawn, InquiringAttackingGroup)) return;

		UNavigationSystemV1* NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());

		ANavigationData* NavigationData = NavSystem->GetNavDataForProps(InInquiringPawn->GetNavAgentPropertiesRef(), InInquiringPawn->GetActorLocation());

		if (!NavigationData) NavigationData = NavSystem->GetDefaultNavDataInstance();

		FPathFindingQuery Query(InInquiringPawn, *NavigationData, InInquiringPawn->GetActorLocation(), FVector::ZeroVector);

		Query.SetAllowPartialPaths(false);

		FPathFindingResult PathFindingResult;

		for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
		{
			if (AllAIGridPointArray[i])
			{
				Query.EndLocation = AllAIGridPointArray[i]->Location;

				if (RemoveAttackingPawnIfNeed(InInquiringPawn, InquiringAttackingGroup)) return;

				PathFindingResult = NavSystem->FindPathSync(Query);

				if (PathFindingResult.IsSuccessful())
				{
					FAIGridPointToCheck AIGridPointToCheck;

					AIGridPointToCheck.AIGridPoint = AllAIGridPointArray[i];

					AIGridPointToCheck.PathLength = PathFindingResult.Path->GetLength();

					AIGridPointToCheck.BaseIndex = i;

					SortedByPathLengthPointToCheckArray.Add(AIGridPointToCheck);
				}
			}
		}
		Algo::Sort(SortedByPathLengthPointToCheckArray, [InInquiringPawn](const FAIGridPointToCheck& InFirst, const FAIGridPointToCheck& InSecond)
		{
			return InFirst.PathLength < InSecond.PathLength;
		});
		int32 AttackingPawnIndex = GetAttackingPawnIndex(InInquiringPawn, InquiringAttackingGroup);

		bool bCoveredIsUpdated = false;

		bool bUncoveredIsUpdated = false;

		for (FAIGridPointToCheck& PointToCheck : SortedByPathLengthPointToCheckArray)
		{
			if (PointToCheck.AIGridPoint->HolderPawn == InInquiringPawn || !PointToCheck.AIGridPoint->HolderPawn)
			{
				if (PointToCheck.BaseIndex != -1 && AttackingPawnIndex != -1)
				{
					if (!bCoveredIsUpdated && InquiringAttackingGroup->IsCoveredGridPointForGroupArray[PointToCheck.BaseIndex])
					{
						InquiringAttackingGroup->RelevantToPawnCoveredAIGridPointArray[AttackingPawnIndex] = PointToCheck.AIGridPoint;

						bCoveredIsUpdated = true;
					}
					else if (!bUncoveredIsUpdated && !InquiringAttackingGroup->IsCoveredGridPointForGroupArray[PointToCheck.BaseIndex])
					{
						InquiringAttackingGroup->RelevantToPawnUncoveredAIGridPointArray[AttackingPawnIndex] = PointToCheck.AIGridPoint;

						bUncoveredIsUpdated = true;
					}
				}
				if (bCoveredIsUpdated && bUncoveredIsUpdated) break;
			}
		}
	}
}

void UIDCrowdManager::TryUpdateRelevantAIGridPointsForAttackingPawns()
{
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	if ((TimeSeconds - LastUpdateRelevantAIGridPointsForPawnTime) > RelevantAIGridPointsForPawnsUpdateCooldown)
	{
		LastUpdateRelevantAIGridPointsForPawnTime = TimeSeconds;

		bool bAllUpdated = true;

		for (FAttackingGroup& AttackingGroup : AttackingGroupArray)
		{
			for (APawn* AttackingPawn : AttackingGroup.AttackingPawnArray)
			{
				if (!HavingUpdatedRelevantAIGridPointsPawnArray.Contains(AttackingPawn))
				{
					bAllUpdated = false;

					HavingUpdatedRelevantAIGridPointsPawnArray.Add(AttackingPawn);

					AsyncThread([&]() { UpdateRelevantAIGridPointsForAttackingPawn(AttackingPawn); });

					break;
				}
			}
			if (bAllUpdated)
			{
				HavingUpdatedRelevantAIGridPointsPawnArray.Empty();

				int32 AttackingPawnCount = 0;

				for (const FAttackingGroup& Group : AttackingGroupArray)
				{
					AttackingPawnCount += Group.AttackingPawnArray.Num();
				}
				RelevantAIGridPointsForPawnsUpdateCooldown = MainParams.RelevantAIGridPointsForPawnsUpdateDeltaTime / AttackingPawnCount;
			}
			else break;
		}
	}
}

void UIDCrowdManager::AddAttackingPlayerPawn(APawn* InPlayerPawn)
{
	UIDAIPerceptionComponent* PlayerPerceptionComponent = Cast<AIDPlayerController>(InPlayerPawn->GetController())->GetIDPerceptionComponent();

	TArray<AActor*> VisibleByPlayerEnemyActorArray;

	TArray<FGameplayTag> EmptyTagArray;

	FIDAIPerceptionParams PerceptionParams(EmptyTagArray);

	PlayerPerceptionComponent->GetDesiredPerceivedActors(VisibleByPlayerEnemyActorArray, PerceptionParams);

	for (AActor* VisibleActor : VisibleByPlayerEnemyActorArray)
	{
		TryAddAttackingPawn(Cast<APawn>(VisibleActor));
	}
}

bool UIDCrowdManager::RemoveAttackingGroupIfNeed()
{
	for (int32 i = 0; i < AttackingGroupArray.Num(); i++)
	{
		if (AttackingGroupArray[i].AttackingPawnArray.IsEmpty())
		{
			AttackingGroupArray.RemoveAtSwap(i);

			return true;
		}
	}
	return false;
}

void UIDCrowdManager::RemoveAttackingPawn(FAttackingGroup& InAttackingGroup, int32 InPawnIndex)
{
	InAttackingGroup.AttackingPawnArray.RemoveAt(InPawnIndex);

	InAttackingGroup.PawnUpdateTimeArray.RemoveAt(InPawnIndex);

	InAttackingGroup.RelevantToPawnCoveredAIGridPointArray.RemoveAt(InPawnIndex);

	InAttackingGroup.RelevantToPawnUncoveredAIGridPointArray.RemoveAt(InPawnIndex);
}

bool UIDCrowdManager::RemoveAttackingPawnIfNeed(APawn* InPawn, FAttackingGroup* InAttackingGroup /*= nullptr*/)
{
	int32 PawnIndex = GetAttackingPawnIndex(InPawn, InAttackingGroup);

	FAttackingGroup* AttackingGroup = GetEditableAttackingGroup(InPawn);

	if (AttackingGroup && PawnIndex != -1)
	{
		if (AttackingGroup->AttackingPawnArray[PawnIndex] == nullptr || AttackingGroup->AttackingPawnArray[PawnIndex]->IsPendingKillPending())
		{
			RemoveAttackingPawn(*AttackingGroup, PawnIndex);

			return true;
		}
	}
	return false;
}

FVector UIDCrowdManager::GetMeetingCenter()
{
	FVector SumVector = FVector::ZeroVector;

	int32 PawnCount = 0;

	for (FAttackingGroup& AttackingGroup : AttackingGroupArray)
	{
		for (int32 PawnIndex = 0; PawnIndex < AttackingGroup.AttackingPawnArray.Num(); PawnIndex++)
		{
			if (RemoveAttackingPawnIfNeed(AttackingGroup.AttackingPawnArray[PawnIndex], &AttackingGroup))
			{
				PawnIndex--;
					
				continue;
			}
			PawnCount++;

			SumVector += AttackingGroup.AttackingPawnArray[PawnIndex]->GetActorLocation();
		}
	}
	return SumVector / PawnCount;
}

FVector UIDCrowdManager::GetAliquotGridLocation()
{
	FVector OutLocation = GetMeetingCenter();

	OutLocation.X -= abs((int32)(OutLocation.X - OldGridCenter.X)) % (int32)MainParams.AIGridParams.SpaceBetween;

	OutLocation.Y -= abs((int32)(OutLocation.Y - OldGridCenter.Y)) % (int32)MainParams.AIGridParams.SpaceBetween;

	return OutLocation;
}

void UIDCrowdManager::UpdateCoverageOfGridPointsFor(FAttackingGroup& InAttackingGroup)
{
	UWorld* World = GetWorld();

	for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
	{
		if (AllAIGridPointArray[i])
		{
			InAttackingGroup.IsCoveredGridPointForGroupArray[i] = true;
		}
	}
	TArray<FPawnCluster> PawnClusterArray;

	for (int32 GroupIndex = 0; GroupIndex < AttackingGroupArray.Num(); GroupIndex++)
	{
		if (RemoveAttackingGroupIfNeed())
		{
			GroupIndex--;

			continue;
		}
		if (InAttackingGroup.TeamName != AttackingGroupArray[GroupIndex].TeamName)
		{
			for (int32 I = 0; I < AttackingGroupArray[GroupIndex].AttackingPawnArray.Num(); I++)
			{
				if (RemoveAttackingPawnIfNeed(AttackingGroupArray[GroupIndex].AttackingPawnArray[I], &AttackingGroupArray[GroupIndex]))
				{
					I--;

					continue;
				}
				bool bCurrPawnInCluster = false;

				if (MainParams.bUsePawnClustering)
				{
					FPawnCluster NewCluster(AttackingGroupArray[GroupIndex].AttackingPawnArray[I]);

					for (FAttackingGroup& AttackingGroup : AttackingGroupArray)
					{
						NewCluster.TryAddPotentialPawns(AttackingGroup.AttackingPawnArray);
					}
					for (FPawnCluster& PawnCluster : PawnClusterArray)
					{
						if (PawnCluster.PawnInClusterArray.Contains(AttackingGroupArray[GroupIndex].AttackingPawnArray[I]))
						{
							bCurrPawnInCluster = true;

							break;
						}
					}
				}
				if (bCurrPawnInCluster) continue;

				FVector CurrPawnViewLocation = AttackingGroupArray[GroupIndex].AttackingPawnArray[I]->GetPawnViewLocation();

				for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
				{
					if (AllAIGridPointArray[i])
					{
						if (!World->LineTraceTestByChannel(AllAIGridPointArray[i]->Location + FVector(0.f, 0.f, 80.f), CurrPawnViewLocation, ECC_OnlyCharacterIgnore))
						{
							InAttackingGroup.IsCoveredGridPointForGroupArray[i] = false;
						}
					}
				}
			}
		}
	}
}

void UIDCrowdManager::TryClearAttackingGroups()
{
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	if (TimeSeconds - LastAttackingGrowpUpdate > MainParams.TryClearAttackingGroupDeltaTime)
	{
		LastAttackingGrowpUpdate = TimeSeconds;

		for (int32 GroupIndex = 0; GroupIndex < AttackingGroupArray.Num(); GroupIndex++)
		{
			if (RemoveAttackingGroupIfNeed())
			{
				GroupIndex--;

				continue;
			}
			for (int32 i = 0; i < AttackingGroupArray[GroupIndex].AttackingPawnArray.Num(); i++)
			{
				if (TimeSeconds - AttackingGroupArray[GroupIndex].PawnUpdateTimeArray[i] > MainParams.OldPawnForgettingDeltaTime)
				{
					RemoveAttackingPawn(AttackingGroupArray[GroupIndex], i);

					i--;

					continue;
				}
				if (RemoveAttackingPawnIfNeed(AttackingGroupArray[GroupIndex].AttackingPawnArray[i], &AttackingGroupArray[GroupIndex])) i--;
			}
		}
	}
}

void UIDCrowdManager::TryUpdateCoverageOfAllGridPoints()
{
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	if (TimeSeconds - LastCoverPointsUpdate > MainParams.CoverPointsUpdateDeltaTime)
	{
		LastCoverPointsUpdate = TimeSeconds;

		NewGridCenter = GetAliquotGridLocation();

		for (int32 i = 0; i < AttackingGroupArray.Num(); i++)
		{
			UpdateCoverageOfGridPointsFor(AttackingGroupArray[i]);
		}
	}
}

void UIDCrowdManager::OnAIGridRegenerationTrace(const FTraceHandle& Handle, FTraceDatum& InTraceDatum)
{
	TArray<FVector> ValidHitArray;

	if (InTraceDatum.OutHits.Num() >= 1)
	{
		ValidHitArray.Add(InTraceDatum.OutHits[0].ImpactPoint);

		int32 SkippedNum = 0;

		for (int32 i = 1; i < InTraceDatum.OutHits.Num(); i++)
		{
			if (ValidHitArray[i - SkippedNum - 1].Z - InTraceDatum.OutHits[i].ImpactPoint.Z > MainParams.AIGridParams.MinSpaceBetweenLayers)
			{
				ValidHitArray.Add(InTraceDatum.OutHits[i].ImpactPoint);
			}
			else SkippedNum++;
		}
	}
	int32 CurrIndex = NULL;

	for (int32 x = 0; x < MainParams.AIGridParams.GridSize; x++)
	{
		for (int32 y = 0; y < MainParams.AIGridParams.GridSize; y++)
		{
			for (int32 z = 0; z < MainParams.AIGridParams.MaxLayersNum; z++)
			{
				CurrIndex = InTraceDatum.UserData + z * MainParams.AIGridParams.GridSizeSquared;

				if (z < ValidHitArray.Num())
				{
					if (AllAIGridPointArray[CurrIndex])
					{
						AllAIGridPointArray[CurrIndex]->Location = ValidHitArray[z];
					}
					else AllAIGridPointArray[CurrIndex] = new FAIGridPoint(ValidHitArray[z]);

					if (MainParams.bShowAIGrid) DrawDebugBox(GetWorld(), AllAIGridPointArray[CurrIndex]->Location, FVector(25, 25, 25), FColor::Blue, false, 3.f, 1, 10);
				}
				else if (AllAIGridPointArray[CurrIndex])
				{
					delete AllAIGridPointArray[CurrIndex];

					AllAIGridPointArray[CurrIndex] = nullptr;
				}
			}
		}
	}
}

void UIDCrowdManager::TryRegenerateAIGrid()
{
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	if (MainParams.AIGridRegenerationMinDeltaTime < (TimeSeconds - LastAIGridRegenerationTime) && (NewGridCenter - OldGridCenter).SizeSquared() > FMath::Square(MainParams.MinCenterDisplacementToAIGridRegeneration))
	{
		FVector FirstPointLocation = NewGridCenter + FVector(MainParams.AIGridParams.HalfSize, -MainParams.AIGridParams.HalfSize, MainParams.AIGridParams.AverageSpaceBetweenLayers * MainParams.AIGridParams.MaxLayersNum / 2);

		const FTraceHandle TraceHandle;

		FTraceDatum TraceDatum;

		FVector TraceStartLocation;

		int32 y = 0;

		for (int32 TraceIndex = CurrTracesRow * MainParams.AIGridParams.GridSize; TraceIndex < (CurrTracesRow + 1) * MainParams.AIGridParams.GridSize; TraceIndex++)
		{
			TraceStartLocation = FirstPointLocation + FVector(-CurrTracesRow * MainParams.AIGridParams.SpaceBetween, y * MainParams.AIGridParams.SpaceBetween, 0.f);

			y++;

			//GetWorld()->AsyncLineTraceByChannel(EAsyncTraceType::Multi, TraceStartLocation, TraceStartLocation - FVector(0.f, 0.f, MainParams.AIGridParams.AverageSpaceBetweenLayers * MainParams.AIGridParams.MaxLayersNum), ECC_OverlapAllShapes, FCollisionQueryParams::DefaultQueryParam, FCollisionResponseParams::DefaultResponseParam, &TraceDelegate, TraceIndex);

			GetWorld()->LineTraceMultiByChannel(TraceDatum.OutHits, TraceStartLocation, TraceStartLocation - FVector(0.f, 0.f, MainParams.AIGridParams.AverageSpaceBetweenLayers * MainParams.AIGridParams.MaxLayersNum), ECC_OverlapAllShapes);

			TraceDatum.UserData = TraceIndex;

			OnAIGridRegenerationTrace(TraceHandle, TraceDatum);
		}
		CurrTracesRow++;

		if (CurrTracesRow == MainParams.AIGridParams.GridSize)
		{
			LastAIGridRegenerationTime = TimeSeconds;

			CurrTracesRow = 0;

			OldGridCenter = NewGridCenter;

			if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("AIGrid regenerated"));
		}
	}
}

void UIDCrowdManager::Tick(float InDeltaTime)
{
	Super::Tick(InDeltaTime);

#if WITH_RECAST
	if (DetourCrowd)
	{
		int32 NumActive = DetourCrowd->cacheActiveAgents();

		if (NumActive > 0)
		{
			TryUpdateRelevantAIGridPointsForAttackingPawns();

			TryUpdateCoverageOfAllGridPoints();

			TryClearAttackingGroups();

			TryRegenerateAIGrid();
		}
	}
#endif // WITH_RECAST
}
