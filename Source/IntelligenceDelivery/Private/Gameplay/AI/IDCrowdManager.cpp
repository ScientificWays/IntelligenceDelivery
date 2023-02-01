// Scientific Ways

#include "Gameplay/AI/IDCrowdManager.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"
#include "Gameplay/AI/Tactics/IDTacticMeta.h"

#include "NavigationSystemTypes.h"

FAttackingTeam::FAttackingTeam()
{
	IsCoveredGridPointForGroupArray.Init(false, FMath::Square((IDCrowdManagerConfig.AIGridParams.HalfSize * 2) / IDCrowdManagerConfig.AIGridParams.SpaceBetween) * IDCrowdManagerConfig.AIGridParams.MaxLayersNum);
}

void FTacticTask::operator << (const FGroupTacticAction& InGroupTacticAction)
{
	this->GroupTacticActionType = InGroupTacticAction.GroupTacticActionType;

	this->MoveToTargetType = InGroupTacticAction.MoveToTargetType;
}

UIDCrowdManager::UIDCrowdManager()
{
	AllAIGridPointArray.AddZeroed(FMath::Square((MainParams.AIGridParams.HalfSize * 2) / MainParams.AIGridParams.SpaceBetween) * MainParams.AIGridParams.MaxLayersNum);

	HavingUpdatedRelevantAIGridPointsPawnArray.Reserve(100);

	AIGridPointBattlefieldZoneTypeArray.Init(EBattlefieldZoneType::None, AllAIGridPointArray.Num());

	TraceDelegate.BindLambda([&](const FTraceHandle& Handle, FTraceDatum& InTraceDatum) 
	{
		OnAIGridRegenerationTrace(Handle, InTraceDatum);
	});
	NavPathQueryDelegate.BindLambda([&](int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr)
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

int32 UIDCrowdManager::GetAttackingPawnIndex(APawn* InAttackingPawn, FAttackingTeam* InAttackingTeam)
{
	FAttackingTeam* AttackingTeam = InAttackingTeam;

	if (!InAttackingTeam)
	{
		AttackingTeam = GetEditableAttackingTeam(InAttackingPawn);
	}
	if (AttackingTeam)
	{
		for (int32 i = 0; i < AttackingTeam->AttackingPawnArray.Num(); i++)
		{
			if (AttackingTeam->AttackingPawnArray[i] == InAttackingPawn) return i;
		}
	}
	return -1;
}

const FAttackingTeam* UIDCrowdManager::TryAddAttackingPawn(APawn* InPawn)
{
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	int32 Index = NULL;

	FAttackingTeam* AttackingTeamPtr = nullptr;

	if (TScriptInterface<ITeamInterface> AttackerTeamInterface = InPawn)
	{
		const FTeamIdentity& NewAttackingPawnTeam = AttackerTeamInterface->GetTeamIdentity();

		if (NewAttackingPawnTeam.TeamName != FDefaultTeams::Spectator)
		{
			for (int32 GroupIndex = 0; GroupIndex < AttackingTeamArray.Num(); GroupIndex++)
			{
				if (AttackingTeamArray[GroupIndex].TeamName == NewAttackingPawnTeam.TeamName)
				{
					for (int32 i = 0; i < AttackingTeamArray[GroupIndex].AttackingPawnArray.Num(); i++)
					{
						if (RemoveAttackingPawnIfNeed(AttackingTeamArray[GroupIndex].AttackingPawnArray[i], &AttackingTeamArray[GroupIndex]))
						{
							i--;

							continue;
						}
						if (InPawn->IsPlayerControlled())
						{
							AddAttackingPlayerPawn(InPawn);
						}
						if (AttackingTeamArray[GroupIndex].AttackingPawnArray[i] == InPawn)
						{
							AttackingTeamArray[GroupIndex].PawnUpdateTimeArray[i] = TimeSeconds;

							return &AttackingTeamArray[GroupIndex];
						}
					}
					AttackingTeamArray[GroupIndex].AttackingPawnArray.Add(InPawn);

					AttackingTeamArray[GroupIndex].PawnUpdateTimeArray.Add(TimeSeconds);

					AttackingTeamArray[GroupIndex].RelevantToPawnCoveredAIGridPointArray.Add(nullptr);

					AttackingTeamArray[GroupIndex].RelevantToPawnUncoveredAIGridPointArray.Add(nullptr);

					return &AttackingTeamArray[GroupIndex];
				}
			}
			AttackingTeamPtr = new FAttackingTeam();

			AttackingTeamArray.Add(*AttackingTeamPtr);

			AttackingTeamPtr->TeamName = NewAttackingPawnTeam.TeamName;

			AttackingTeamPtr->AttackingPawnArray.Add(InPawn);

			AttackingTeamPtr->AttackingPawnGroupIndexArray.Add(0);

			AttackingTeamPtr->PawnUpdateTimeArray.Add(TimeSeconds);

			AttackingTeamPtr->RelevantToPawnCoveredAIGridPointArray.Add(nullptr);

			AttackingTeamPtr->RelevantToPawnUncoveredAIGridPointArray.Add(nullptr);

			FTacticTask* NewTacticTask = new FTacticTask();

			AttackingTeamPtr->TacticTaskForPawnArray.Add(NewTacticTask);

			AttackingTeamArray.Add(*AttackingTeamPtr);
		}
	}
	return AttackingTeamPtr;
}

void UIDCrowdManager::AddTactic(TSubclassOf<AIDTacticMeta>& InTacticClass)
{
	//AIDTacticMeta* NewTacticMeta = InTacticClass.GetDefaultObject();
	
	FActorSpawnParameters ActorSpawnParameters;

	//ActorSpawnParameters.Template = NewTacticMeta;

	AIDTacticMeta* NewTacticMeta = Cast<AIDTacticMeta>(GetWorld()->SpawnActor(InTacticClass));

	if (!NewTacticMeta) return;

	TacticMetaArray.Add(NewTacticMeta);
}

FAttackingTeam* UIDCrowdManager::GetEditableAttackingTeam(APawn* InPawn)
{
	for (int32 GroupIndex = 0; GroupIndex < AttackingTeamArray.Num(); GroupIndex++)
	{
		if (AttackingTeamArray[GroupIndex].AttackingPawnArray.Contains(InPawn))
		{
			return &AttackingTeamArray[GroupIndex];
		}
	}
	return nullptr;
}

const FAttackingTeam* UIDCrowdManager::GetAttackingTeam(APawn* InPawn)
{
	return GetEditableAttackingTeam(InPawn);
}

void UIDCrowdManager::GetAllGridPointLocationArray(TArray<FVector>& OutAIGridPointLocationArray)
{
	OutAIGridPointLocationArray.Empty();

	OutAIGridPointLocationArray.Reserve(AllAIGridPointArray.Num());

	for (const FAIGridPoint* AIGridPoint : AllAIGridPointArray)
	{
		if (AIGridPoint) OutAIGridPointLocationArray.Add(AIGridPoint->Location);

		else OutAIGridPointLocationArray.Add(FVector::ZeroVector);
	}
}

const FAIGridPoint* UIDCrowdManager::TakeRelevantAIGridPointForPawn(APawn* InInquiringPawn, bool bCovered)
{
	if (FAttackingTeam* InquiringAttackingTeam = GetEditableAttackingTeam(InInquiringPawn))
	{
		int32 InquiringPawnIndex = GetAttackingPawnIndex(InInquiringPawn, InquiringAttackingTeam);

		if (AIDAIController* InquiringController = Cast<AIDAIController>(InInquiringPawn->GetController()))
		{
			FAIGridPoint* OutAIGridPoint;

			if (bCovered)
			{
				OutAIGridPoint = InquiringAttackingTeam->RelevantToPawnCoveredAIGridPointArray[InquiringPawnIndex];
			}
			else
			{
				OutAIGridPoint = InquiringAttackingTeam->RelevantToPawnUncoveredAIGridPointArray[InquiringPawnIndex];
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

void UIDCrowdManager::OnPathCheckForRelevantAIGridPointsForPawn(int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr)
{
	if (InNavigationQueryResult == ENavigationQueryResult::Success)
	{

	}
}

void UIDCrowdManager::UpdateRelevantAIGridPointsForAttackingPawn(APawn* InInquiringPawn)
{
	FAttackingTeam* InquiringAttackingTeam = GetEditableAttackingTeam(InInquiringPawn);

	if (RemoveAttackingPawnIfNeed(InInquiringPawn, InquiringAttackingTeam)) return;

	if (InInquiringPawn && InquiringAttackingTeam)
	{
		struct FAIGridPointToCheck
		{
			FAIGridPoint* AIGridPoint = nullptr;

			int32 BaseIndex = -1;

			float PathLength = MAX_FLT;
		};
		TArray<FAIGridPointToCheck> SortedByPathLengthPointToCheckArray;

		SortedByPathLengthPointToCheckArray.Reserve(AllAIGridPointArray.Num());

		if (RemoveAttackingPawnIfNeed(InInquiringPawn, InquiringAttackingTeam)) return;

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

				if (RemoveAttackingPawnIfNeed(InInquiringPawn, InquiringAttackingTeam)) return;

				if (NavSystem) PathFindingResult = NavSystem->FindPathSync(Query);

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
		int32 AttackingPawnIndex = GetAttackingPawnIndex(InInquiringPawn, InquiringAttackingTeam);

		bool bCoveredIsUpdated = false;

		bool bUncoveredIsUpdated = false;

		for (FAIGridPointToCheck& PointToCheck : SortedByPathLengthPointToCheckArray)
		{
			if (!PointToCheck.AIGridPoint) continue;

			if (PointToCheck.AIGridPoint->HolderPawn == InInquiringPawn || !PointToCheck.AIGridPoint->HolderPawn)
			{
				if (PointToCheck.BaseIndex != -1 && AttackingPawnIndex != -1)
				{
					if (!bCoveredIsUpdated && InquiringAttackingTeam->IsCoveredGridPointForGroupArray[PointToCheck.BaseIndex])
					{
						InquiringAttackingTeam->RelevantToPawnCoveredAIGridPointArray[AttackingPawnIndex] = PointToCheck.AIGridPoint;

						bCoveredIsUpdated = true;
					}
					else if (!bUncoveredIsUpdated && !InquiringAttackingTeam->IsCoveredGridPointForGroupArray[PointToCheck.BaseIndex])
					{
						InquiringAttackingTeam->RelevantToPawnUncoveredAIGridPointArray[AttackingPawnIndex] = PointToCheck.AIGridPoint;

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

		for (FAttackingTeam& AttackingTeam : AttackingTeamArray)
		{
			for (APawn* AttackingPawn : AttackingTeam.AttackingPawnArray)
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

				for (const FAttackingTeam& Group : AttackingTeamArray)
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

bool UIDCrowdManager::RemoveAttackingTeamIfNeed()
{
	for (int32 i = 0; i < AttackingTeamArray.Num(); i++)
	{
		if (AttackingTeamArray[i].AttackingPawnArray.IsEmpty())
		{
			AttackingTeamArray.RemoveAtSwap(i);

			return true;
		}
	}
	return false;
}

void UIDCrowdManager::RemoveAttackingPawn(FAttackingTeam& InAttackingTeam, int32 InPawnIndex)
{
	InAttackingTeam.AttackingPawnArray.RemoveAt(InPawnIndex);

	InAttackingTeam.AttackingPawnGroupIndexArray.RemoveAt(InPawnIndex);

	InAttackingTeam.PawnUpdateTimeArray.RemoveAt(InPawnIndex);

	InAttackingTeam.RelevantToPawnCoveredAIGridPointArray.RemoveAt(InPawnIndex);

	InAttackingTeam.RelevantToPawnUncoveredAIGridPointArray.RemoveAt(InPawnIndex);

	InAttackingTeam.TacticTaskForPawnArray.RemoveAt(InPawnIndex);
}

bool UIDCrowdManager::RemoveAttackingPawnIfNeed(APawn* InPawn, FAttackingTeam* InAttackingTeam /*= nullptr*/)
{
	int32 PawnIndex = GetAttackingPawnIndex(InPawn, InAttackingTeam);

	FAttackingTeam* AttackingTeam = GetEditableAttackingTeam(InPawn);

	if (AttackingTeam && PawnIndex != -1)
	{
		if (AttackingTeam->AttackingPawnArray[PawnIndex] == nullptr || AttackingTeam->AttackingPawnArray[PawnIndex]->IsPendingKillPending())
		{
			RemoveAttackingPawn(*AttackingTeam, PawnIndex);

			return true;
		}
	}
	return false;
}

FVector UIDCrowdManager::GetMeetingCenterOfPawns(TArray<APawn*> InPawnArray)
{
	FVector SumVector = FVector::ZeroVector;

	int32 PawnCount = 0;

	for (APawn* Pawn : InPawnArray)
	{
		SumVector += Pawn->GetActorLocation();

		PawnCount++;
	}
	return SumVector / PawnCount;
}

FVector UIDCrowdManager::GetMeetingCenter()
{
	FVector SumVector = FVector::ZeroVector;

	int32 PawnCount = 0;

	for (FAttackingTeam& AttackingTeam : AttackingTeamArray)
	{
		for (int32 PawnIndex = 0; PawnIndex < AttackingTeam.AttackingPawnArray.Num(); PawnIndex++)
		{
			if (RemoveAttackingPawnIfNeed(AttackingTeam.AttackingPawnArray[PawnIndex], &AttackingTeam))
			{
				PawnIndex--;
					
				continue;
			}
			PawnCount++;

			SumVector += AttackingTeam.AttackingPawnArray[PawnIndex]->GetActorLocation();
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

void UIDCrowdManager::UpdateCoverageOfGridPointsFor(FAttackingTeam& InAttackingTeam)
{
	UWorld* World = GetWorld();

	for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
	{
		if (AllAIGridPointArray[i])
		{
			InAttackingTeam.IsCoveredGridPointForGroupArray[i] = true;
		}
	}
	TArray<FPawnCluster> PawnClusterArray;

	for (int32 GroupIndex = 0; GroupIndex < AttackingTeamArray.Num(); GroupIndex++)
	{
		if (RemoveAttackingTeamIfNeed())
		{
			GroupIndex--;

			continue;
		}
		if (InAttackingTeam.TeamName != AttackingTeamArray[GroupIndex].TeamName)
		{
			for (int32 I = 0; I < AttackingTeamArray[GroupIndex].AttackingPawnArray.Num(); I++)
			{
				if (RemoveAttackingPawnIfNeed(AttackingTeamArray[GroupIndex].AttackingPawnArray[I], &AttackingTeamArray[GroupIndex]))
				{
					I--;

					continue;
				}
				bool bCurrPawnInCluster = false;

				if (MainParams.bUsePawnClustering)
				{
					FPawnCluster NewCluster(AttackingTeamArray[GroupIndex].AttackingPawnArray[I]);

					for (FAttackingTeam& AttackingTeam : AttackingTeamArray)
					{
						NewCluster.TryAddPotentialPawns(AttackingTeam.AttackingPawnArray);
					}
					for (FPawnCluster& PawnCluster : PawnClusterArray)
					{
						if (PawnCluster.PawnInClusterArray.Contains(AttackingTeamArray[GroupIndex].AttackingPawnArray[I]))
						{
							bCurrPawnInCluster = true;

							break;
						}
					}
				}
				if (bCurrPawnInCluster) continue;

				FVector CurrPawnViewLocation = AttackingTeamArray[GroupIndex].AttackingPawnArray[I]->GetPawnViewLocation();

				for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
				{
					if (AllAIGridPointArray[i])
					{
						if (!World->LineTraceTestByChannel(AllAIGridPointArray[i]->Location + FVector(0.f, 0.f, 80.f), CurrPawnViewLocation, ECC_OnlyCharacterIgnore))
						{
							InAttackingTeam.IsCoveredGridPointForGroupArray[i] = false;
						}
					}
				}
			}
		}
	}
}

// Need for determine each AIGridPoint as unit of battlefield zone by EBattlefieldZoneType
void UIDCrowdManager::UpdateBattlefieldZoneTypeOfGridPointsForAllTeams()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastBattlefieldZonesUpdateTime < MainParams.BattlefieldZonesUpdateDeltaTime) return;

	LastBattlefieldZonesUpdateTime = WorldTime;

	AsyncThread([&]()
	{
		TArray<EBattlefieldZoneType> LocalAIGridPointBattlefieldZoneTypeArray;

		LocalAIGridPointBattlefieldZoneTypeArray.Init(EBattlefieldZoneType::Over, AIGridPointBattlefieldZoneTypeArray.Num());

		for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
		{
			if (!AllAIGridPointArray[i])
			{
				LocalAIGridPointBattlefieldZoneTypeArray[i] = EBattlefieldZoneType::None;
			}
		}
		int32 AIGridPointIndex = NULL;

		float CurrSquaredDistance = NULL;

		float MinSquaredDistance = MAX_FLT;

		FVector GridCenter = NewGridCenter;

		int32 MainLayerIndex = -1;

		for (int32 i = 0; i < AllAIGridPointArray.Num(); i++)
		{
			if (!AllAIGridPointArray[i]) continue;

			CurrSquaredDistance = (AllAIGridPointArray[i]->Location - GridCenter).SizeSquared();

			if (CurrSquaredDistance < MinSquaredDistance)
			{
				MinSquaredDistance = CurrSquaredDistance;

				AIGridPointIndex = i;

				MainLayerIndex = i / MainParams.AIGridParams.GridSizeSquared;
			}
		}
		if (MainLayerIndex == -1) return;

		int32 FirstAIGridPointOnMainLayer = MainLayerIndex * MainParams.AIGridParams.GridSizeSquared;

		for (FAttackingTeam& CurrAttackingTeam : AttackingTeamArray)
		{
			FVector CurrTeamMeetingCenter = GetMeetingCenterOfPawns(CurrAttackingTeam.AttackingPawnArray);

			CurrAttackingTeam.TeamZoneCenter = CurrTeamMeetingCenter;

			float CurrTeamZoneRadius = 0.0f;

			for (APawn* AttackingPawn : CurrAttackingTeam.AttackingPawnArray)
			{
				CurrTeamZoneRadius += (AttackingPawn->GetActorLocation() - CurrTeamMeetingCenter).Size();
			}
			CurrTeamZoneRadius = MainParams.TeamZoneRadiusCoefficient * CurrTeamZoneRadius / CurrAttackingTeam.AttackingPawnArray.Num();

			CurrAttackingTeam.TeamZoneRadius = CurrTeamZoneRadius;

			CurrAttackingTeam.TeamBattlefieldZoneTypeAIGridPointArray.Empty();

			for (int32 i = FirstAIGridPointOnMainLayer; i < MainParams.AIGridParams.GridSizeSquared; i++)
			{
				if (AllAIGridPointArray[i])
				{
					if ((AllAIGridPointArray[i]->Location - CurrTeamMeetingCenter).SizeSquared() < FMath::Square(CurrTeamZoneRadius))
					{
						LocalAIGridPointBattlefieldZoneTypeArray[i] = EBattlefieldZoneType::TeamZone;

						CurrAttackingTeam.TeamBattlefieldZoneTypeAIGridPointArray.Add(AllAIGridPointArray[i]);
					}
				}
			}
			CurrAttackingTeam.RearBattlefieldZoneTypeAIGridPointArray.Empty();

			for (FAttackingTeam& OtherAttackingTeam : AttackingTeamArray)
			{
				if (&OtherAttackingTeam != &CurrAttackingTeam)
				{
					FVector OtherTeamMeetingCenter = GetMeetingCenterOfPawns(OtherAttackingTeam.AttackingPawnArray);

					FVector CurrAttackingTeamDirection = OtherTeamMeetingCenter - CurrTeamMeetingCenter;

					CurrAttackingTeamDirection.Normalize();

					FVector OtherAttackingTeamDirection = -CurrAttackingTeamDirection;

					for (int32 i = FirstAIGridPointOnMainLayer; i < MainParams.AIGridParams.GridSizeSquared; i++)
					{
						if (AllAIGridPointArray[i])
						{
							FVector CurrAttackingTeamToAIGridPointDirection = AllAIGridPointArray[i]->Location - CurrTeamMeetingCenter;

							CurrAttackingTeamToAIGridPointDirection.Normalize();

							FVector OtherAttackingTeamToAIGridPointDirection = AllAIGridPointArray[i]->Location - OtherTeamMeetingCenter;

							OtherAttackingTeamToAIGridPointDirection.Normalize();

							if (FMath::PointDistToLine(AllAIGridPointArray[i]->Location, CurrAttackingTeamDirection, CurrTeamMeetingCenter) < CurrTeamZoneRadius)
							{
								if (((CurrAttackingTeamDirection + CurrAttackingTeamToAIGridPointDirection).SizeSquared() > 1.4f)) // - Is AllAIGridPointArray[i] ahead of CurrAttackingTeam?
								{
									if ((OtherAttackingTeamDirection + OtherAttackingTeamToAIGridPointDirection).SizeSquared() > 1.4f) // - Is AllAIGridPointArray[i] ahead of OtherAttackingTeam?
									{
										LocalAIGridPointBattlefieldZoneTypeArray[i] = EBattlefieldZoneType::Front;
									}
								}
								else
								{
									LocalAIGridPointBattlefieldZoneTypeArray[i] = EBattlefieldZoneType::Rear;

									CurrAttackingTeam.RearBattlefieldZoneTypeAIGridPointArray.Add(AllAIGridPointArray[i]);
								}
							}
							else if (LocalAIGridPointBattlefieldZoneTypeArray[i] == EBattlefieldZoneType::Over)
							{
								LocalAIGridPointBattlefieldZoneTypeArray[i] = EBattlefieldZoneType::Flank;
							}
						}
					}
				}
			}
		}
		for (int32 i = FirstAIGridPointOnMainLayer + MainParams.AIGridParams.GridSizeSquared; i < LocalAIGridPointBattlefieldZoneTypeArray.Num(); i++)
		{
			LocalAIGridPointBattlefieldZoneTypeArray[i] = EBattlefieldZoneType::Under;
		}
		AIGridPointBattlefieldZoneTypeArray = LocalAIGridPointBattlefieldZoneTypeArray;
	});
}

void UIDCrowdManager::TryClearAttackingTeams()
{
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	if (TimeSeconds - LastAttackingGrowpUpdate > MainParams.TryClearAttackingTeamDeltaTime)
	{
		LastAttackingGrowpUpdate = TimeSeconds;

		for (int32 GroupIndex = 0; GroupIndex < AttackingTeamArray.Num(); GroupIndex++)
		{
			if (RemoveAttackingTeamIfNeed())
			{
				GroupIndex--;

				continue;
			}
			for (int32 i = 0; i < AttackingTeamArray[GroupIndex].AttackingPawnArray.Num(); i++)
			{
				if (TimeSeconds - AttackingTeamArray[GroupIndex].PawnUpdateTimeArray[i] > MainParams.OldPawnForgettingDeltaTime)
				{
					RemoveAttackingPawn(AttackingTeamArray[GroupIndex], i);

					i--;

					continue;
				}
				if (RemoveAttackingPawnIfNeed(AttackingTeamArray[GroupIndex].AttackingPawnArray[i], &AttackingTeamArray[GroupIndex])) i--;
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

		for (int32 i = 0; i < AttackingTeamArray.Num(); i++)
		{
			UpdateCoverageOfGridPointsFor(AttackingTeamArray[i]);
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

void UIDCrowdManager::CorrectAIGridPointsLayerAffiliation()
{
	float MaxAIGridPointZ = MIN_flt;

	bool bIsAIGridPointForNextLayerNullptr = false;

	FVector AIGridPointLocationForNextLayer = FVector::ZeroVector;

	int32 NextLayerAIGridPointIndex = NULL;

	for (int32 LayerIndex = 0; LayerIndex < AllAIGridPointArray.Num() / MainParams.AIGridParams.GridSizeSquared; LayerIndex++)
	{
		MaxAIGridPointZ = MIN_flt;

		for (int32 AIGridPointIndex = LayerIndex * MainParams.AIGridParams.GridSizeSquared; AIGridPointIndex < (LayerIndex + 1) * MainParams.AIGridParams.GridSizeSquared; AIGridPointIndex++)
		{
			if (!AllAIGridPointArray[AIGridPointIndex]) continue;

			if (AllAIGridPointArray[AIGridPointIndex]->Location.Z > MaxAIGridPointZ)
			{
				MaxAIGridPointZ = AllAIGridPointArray[AIGridPointIndex]->Location.Z;
			}
		}
		for (int32 AIGridPointIndex = LayerIndex * MainParams.AIGridParams.GridSizeSquared; AIGridPointIndex < (LayerIndex + 1) * MainParams.AIGridParams.GridSizeSquared; AIGridPointIndex++)
		{
			if (!AllAIGridPointArray[AIGridPointIndex]) continue;

			if (MaxAIGridPointZ - AllAIGridPointArray[AIGridPointIndex]->Location.Z > 0.7f * MainParams.AIGridParams.AverageSpaceBetweenLayers)
			{
				for (int32 OtherLayerIndex = LayerIndex + 1; OtherLayerIndex < (AllAIGridPointArray.Num() / MainParams.AIGridParams.GridSizeSquared) - 1; OtherLayerIndex++)
				{
					NextLayerAIGridPointIndex = OtherLayerIndex * MainParams.AIGridParams.GridSizeSquared;

					if (AllAIGridPointArray[NextLayerAIGridPointIndex])
					{
						if (LayerIndex == 0)
						{
							AllAIGridPointArray[AIGridPointIndex] = nullptr;
						}
						else if (bIsAIGridPointForNextLayerNullptr)
						{
							AllAIGridPointArray[AIGridPointIndex] = nullptr;
						}
						else if (!bIsAIGridPointForNextLayerNullptr)
						{
							AllAIGridPointArray[AIGridPointIndex]->Location = AIGridPointLocationForNextLayer;
						}
						bIsAIGridPointForNextLayerNullptr = false;

						AIGridPointLocationForNextLayer = AllAIGridPointArray[AIGridPointIndex]->Location;
					}
					else
					{
						bIsAIGridPointForNextLayerNullptr = true;
					}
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

			CorrectAIGridPointsLayerAffiliation();

			if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("AIGrid regenerated"));
		}
	}
}

FTacticTask UIDCrowdManager::TakeTacticTask(APawn* InPawn)
{
	FTacticTask OutTacticTask;

	FAttackingTeam* InquiringTeam = nullptr;

	if (AIDAIController* InquiringController = Cast<AIDAIController>(InPawn->GetController()))
	{
		for (FAttackingTeam& AttackingTeam : AttackingTeamArray)
		{
			for (int32 i = 0; i < AttackingTeam.AttackingPawnArray.Num(); i++)
			{
				if (AttackingTeam.AttackingPawnArray[i] == InPawn)
				{
					InquiringTeam = &AttackingTeam;

					AttackingTeam.TacticTaskForPawnArray[i]->Executor = InPawn;

					InquiringController->StoredTacticTask = *AttackingTeam.TacticTaskForPawnArray[i];

					OutTacticTask = *AttackingTeam.TacticTaskForPawnArray[i];
				}
			}
		}
	}
	else return OutTacticTask;

	if (!InquiringTeam) return OutTacticTask;

	bool bHasNotTakenTask = false;

	for (int32 i = 0; i < InquiringTeam->TacticTaskForPawnArray.Num(); i++)
	{
		if (InquiringTeam->AttackingPawnGroupIndexArray[i] != -1 && InquiringTeam->TacticTaskForPawnArray[i]->Executor == nullptr)
		{
			bHasNotTakenTask = true;

			break;
		}
	}
	InquiringTeam->bCanTryGenerateNewTacticTasks = !bHasNotTakenTask;

	return OutTacticTask;
}

// @return thue, if changed
bool UIDCrowdManager::TryChangeActiveTacticForAttackingTeam(FAttackingTeam& InAttackingTeam)
{
	bool bChanged = false;

	if (!InAttackingTeam.ActiveTactic)
	{
		for (AIDTacticMeta* TacticMeta : TacticMetaArray)
		{
			if (!TacticMeta->IsTacticGoalAchieved(InAttackingTeam.TeamName) && TacticMeta->IsTacticRelevant(InAttackingTeam.TeamName))
			{
				InAttackingTeam.ActiveTactic = TacticMeta;

				InAttackingTeam.NextTacticActionComplexIndex = 0;

				return true;
			}
		}
		return false;
	}
	else if (InAttackingTeam.ActiveTactic->IsTacticGoalAchieved(InAttackingTeam.TeamName) || !InAttackingTeam.ActiveTactic->IsTacticRelevant(InAttackingTeam.TeamName))
	{
		for (AIDTacticMeta* TacticMeta : TacticMetaArray)
		{
			if (!TacticMeta->IsTacticGoalAchieved(InAttackingTeam.TeamName) && TacticMeta->IsTacticRelevant(InAttackingTeam.TeamName))
			{
				InAttackingTeam.ActiveTactic = TacticMeta;

				InAttackingTeam.NextTacticActionComplexIndex = 0;

				bChanged = true;
			}
		}
	}
	else
	{
		return false;
	}
	if (!bChanged && InAttackingTeam.ActiveTactic)
	{
		InAttackingTeam.ActiveTactic = nullptr;

		InAttackingTeam.NextTacticActionComplexIndex = 0;
	}
	return true;
}

void UIDCrowdManager::RecomposeGroupsForNextTacticAction(FAttackingTeam& InAttackingTeam)
{
	const TArray<struct FTacticActionComplex*>& TacticActionComplexArray = InAttackingTeam.ActiveTactic->GetTacticActionComplexArray();

	const TArray<FGroupTacticAction>& GroupTacticActionArray = TacticActionComplexArray[InAttackingTeam.NextTacticActionComplexIndex]->GroupTacticActionArray;

	TArray<int32> NewAttackingPawnGroupIndexArray;

	NewAttackingPawnGroupIndexArray.Init(-1, InAttackingTeam.AttackingPawnGroupIndexArray.Num());

	switch (TacticActionComplexArray[InAttackingTeam.NextTacticActionComplexIndex]->GroupCompositionMode)
	{
		case EGroupCompositionMode::PreviousComposition:
		{
			return;
		}
		break;

		case EGroupCompositionMode::ByPercentageOfTeam:
		{
			for (int32 i = 0; i < GroupTacticActionArray.Num(); i++)
			{
				int32 NewPawnNum = GroupTacticActionArray[i].GroupPercentageOfTeam / (100.0f / InAttackingTeam.AttackingPawnArray.Num());

				for (int32 j = 0; j < InAttackingTeam.AttackingPawnGroupIndexArray.Num(); j++)
				{
					if (NewPawnNum == 0) break;

					NewAttackingPawnGroupIndexArray[j] = i;

					NewPawnNum--;
				}
			}
		}
		break;

		case EGroupCompositionMode::ByPercentageOfPreviousGroups:
		{
			for (int32 i = 0; i < GroupTacticActionArray.Num(); i++)
			{
				for (const FPreviousGroupPercentage& PreviousGroupPercentage : GroupTacticActionArray[i].PreviousGroupPercentageArray)
				{
					int32 NewPawnNum = PreviousGroupPercentage.FromPreviousGroupPawnPercentage / (100.0f / InAttackingTeam.AttackingPawnGroupIndexArray.Find(PreviousGroupPercentage.PreviousGroupIndex));

					for (int32 j = 0; j < InAttackingTeam.AttackingPawnGroupIndexArray.Num(); j++)
					{
						if (NewPawnNum == 0) break;

						if (InAttackingTeam.AttackingPawnGroupIndexArray[j] == PreviousGroupPercentage.PreviousGroupIndex)
						{
							NewAttackingPawnGroupIndexArray[j] = i;
	
							NewPawnNum--;
						}
					}
				}
			}
		}
		break;

		default: break;
	}
	for (int32 i = 0; i < NewAttackingPawnGroupIndexArray.Num(); i++)
	{
		InAttackingTeam.AttackingPawnGroupIndexArray[i] = NewAttackingPawnGroupIndexArray[i];
	}
}

void UIDCrowdManager::TryGenerateTacticTasks(FAttackingTeam& InAttackingTeam)
{
	if (!InAttackingTeam.bCanTryGenerateNewTacticTasks) return;

	TryChangeActiveTacticForAttackingTeam(InAttackingTeam);

	if (!InAttackingTeam.ActiveTactic) return;

	for (FTacticTask* TacticTask : InAttackingTeam.TacticTaskForPawnArray)
	{
		if (!TacticTask) continue;

		TacticTask->bValid = false;

		TacticTask->Executor = nullptr;
	}
	UNavigationSystemV1* NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());

	RecomposeGroupsForNextTacticAction(InAttackingTeam);

	TArray<struct FTacticActionComplex*> TacticActionComplexArray = InAttackingTeam.ActiveTactic->GetTacticActionComplexArray();

	const TArray<FGroupTacticAction>& GroupTacticActionArray = TacticActionComplexArray[InAttackingTeam.NextTacticActionComplexIndex]->GroupTacticActionArray;

	for (int32 GroupIndex = 0; GroupIndex < GroupTacticActionArray.Num(); GroupIndex++)
	{
		FTacticTask NewGroupTacticTask;

		NewGroupTacticTask.bValid = true;

		NewGroupTacticTask << GroupTacticActionArray[GroupIndex];

		switch (GroupTacticActionArray[GroupIndex].GroupTacticActionType)
		{
			case EGroupTacticActionType::DefaultBehaviour: break;

			case EGroupTacticActionType::Shoot: break;

			case EGroupTacticActionType::MoveTo:
			{
				switch (GroupTacticActionArray[GroupIndex].MoveToTargetType)
				{
					case EMoveToTargetType::AIGridPoint:
					{
						bool AIGridPointIsPassed = false;

						TArray<FAIGridPoint*> PassedAIGridPointArray = AllAIGridPointArray;

						for (int32 i = 0; i < AIGridPointBattlefieldZoneTypeArray.Num(); i++)
						{
							AIGridPointIsPassed = false;

							for (const EBattlefieldZoneType& DesiredBattlefieldZoneType : GroupTacticActionArray[GroupIndex].DesiredBattlefieldZoneTypeArray)
							{
								if (AIGridPointBattlefieldZoneTypeArray[i] == DesiredBattlefieldZoneType)
								{
									AIGridPointIsPassed = true;
								}
							}
							if (!AIGridPointIsPassed)
							{
								PassedAIGridPointArray[i] = nullptr;
							}
						}
						if (GroupTacticActionArray[GroupIndex].bOnlyCoveredAIGridPoint)
						{
							for (int32 PointIndex = 0; PointIndex < AllAIGridPointArray.Num(); PointIndex++)
							{
								if (!InAttackingTeam.IsCoveredGridPointForGroupArray[PointIndex])
								{
									PassedAIGridPointArray[GroupIndex] = nullptr;
								}
							}
						}
						else if (GroupTacticActionArray[GroupIndex].bOnlyUnoveredAIGridPoint)
						{
							for (int32 PointIndex = 0; PointIndex < AllAIGridPointArray.Num(); PointIndex++)
							{
								if (InAttackingTeam.IsCoveredGridPointForGroupArray[PointIndex])
								{
									PassedAIGridPointArray[GroupIndex] = nullptr;
								}
							}
						}
						TArray<APawn*> CurrGroupPawnArray;

						CurrGroupPawnArray.Reserve(InAttackingTeam.AttackingPawnArray.Num());

						for (int32 PawnIndex = 0; PawnIndex < InAttackingTeam.AttackingPawnGroupIndexArray.Num(); PawnIndex++)
						{
							if (InAttackingTeam.AttackingPawnGroupIndexArray[PawnIndex] == GroupIndex)
							{
								CurrGroupPawnArray.Add(InAttackingTeam.AttackingPawnArray[PawnIndex]);
							}
						}
						FVector CurrGroupCenterLocation = GetMeetingCenterOfPawns(CurrGroupPawnArray);

						FVector EnemyTeamLocation = FVector::ZeroVector;

						for (const FAttackingTeam& OtherAttackingTeam : AttackingTeamArray)
						{
							if (OtherAttackingTeam.TeamName != InAttackingTeam.TeamName)
							{
								EnemyTeamLocation = OtherAttackingTeam.TeamZoneCenter;
							}
						}
						FVector CheckDirection = EnemyTeamLocation - CurrGroupCenterLocation;

						CheckDirection.Normalize();

						FVector ToCheckedAIGridPointDirection;

						for (int32 PointIndex = 0; PointIndex < AllAIGridPointArray.Num(); PointIndex++)
						{
							AIGridPointIsPassed = false;

							if (PassedAIGridPointArray[PointIndex])
							{
								ToCheckedAIGridPointDirection = PassedAIGridPointArray[PointIndex]->Location - CurrGroupCenterLocation;

								ToCheckedAIGridPointDirection.Normalize();

								if (!AIGridPointIsPassed && GroupTacticActionArray[GroupIndex].bForward && (CheckDirection + ToCheckedAIGridPointDirection).SizeSquared() > 1.4)
								{
									AIGridPointIsPassed = true;
								}
								CheckDirection = FRotator(0.0f, 90.0f, 0.0f).RotateVector(CheckDirection);

								if (!AIGridPointIsPassed && GroupTacticActionArray[GroupIndex].bRightward && (CheckDirection + ToCheckedAIGridPointDirection).SizeSquared() > 1.4)
								{
									AIGridPointIsPassed = true;
								}
								CheckDirection = FRotator(0.0f, 90.0f, 0.0f).RotateVector(CheckDirection);

								if (!AIGridPointIsPassed && GroupTacticActionArray[GroupIndex].bBackward && (CheckDirection + ToCheckedAIGridPointDirection).SizeSquared() > 1.4)
								{
									AIGridPointIsPassed = true;
								}
								CheckDirection = FRotator(0.0f, 90.0f, 0.0f).RotateVector(CheckDirection);

								if (!AIGridPointIsPassed && GroupTacticActionArray[GroupIndex].bLeftward && (CheckDirection + ToCheckedAIGridPointDirection).SizeSquared() > 1.4)
								{
									AIGridPointIsPassed = true;
								}
							}
							if (!AIGridPointIsPassed)
							{
								PassedAIGridPointArray[PointIndex] = nullptr;
							}
						}

						for (const FDistanceFilter& DistanceFilter : GroupTacticActionArray[GroupIndex].DistanceFilterArray)
						{
							FVector ContextLocation;

							switch (DistanceFilter.ContextType)
							{
								case EContextType::CurrentGroup:
								{
									ContextLocation = CurrGroupCenterLocation;
								}
								break;

								case EContextType::OtherGroup:
								{
									TArray<APawn*> OtherGroupPawnArray;

									OtherGroupPawnArray.Reserve(InAttackingTeam.AttackingPawnArray.Num());

									for (int32 i = 0; i < InAttackingTeam.AttackingPawnGroupIndexArray.Num(); i++)
									{
										if (InAttackingTeam.AttackingPawnGroupIndexArray[i] == DistanceFilter.OtherGroupIndex)
										{
											OtherGroupPawnArray.Add(InAttackingTeam.AttackingPawnArray[i]);
										}
									}
									ContextLocation = GetMeetingCenterOfPawns(OtherGroupPawnArray);
								}
								break;

								case EContextType::CurrentGroupTeam:
								{
									ContextLocation = InAttackingTeam.TeamZoneCenter;
								}
								break;

								case EContextType::EnemyTeam:
								{
									ContextLocation = EnemyTeamLocation;
								}
								break;

								case EContextType::Custom:
								{
									check(false);

									// ToDo if will be need
								}
								break;

								default: break;
							}
							float CurrSquaredDistance = NULL;

							switch (DistanceFilter.DistanceFilterType)
							{
								case EDistanceFilterType::Min:
								{
									float MinSquaredDistance = MAX_FLT;

									for (int32 PointIndex = 0; PointIndex < PassedAIGridPointArray.Num(); PointIndex++)
									{
										if (PassedAIGridPointArray[PointIndex])
										{
											CurrSquaredDistance = (PassedAIGridPointArray[PointIndex]->Location - ContextLocation).SizeSquared();

											if (CurrSquaredDistance < MinSquaredDistance && CurrSquaredDistance > FMath::Square(DistanceFilter.MinDistance))
											{
												MinSquaredDistance = CurrSquaredDistance;
											}
											else
											{
												PassedAIGridPointArray[PointIndex] = nullptr;
											}
										}
									}
								}
								break;

								case EDistanceFilterType::Max:
								{
									float MaxSquaredDistance = MIN_flt;

									for (int32 PointIndex = 0; PointIndex < PassedAIGridPointArray.Num(); PointIndex++)
									{
										if (PassedAIGridPointArray[PointIndex])
										{
											CurrSquaredDistance = (PassedAIGridPointArray[PointIndex]->Location - ContextLocation).SizeSquared();

											if (CurrSquaredDistance > MaxSquaredDistance && CurrSquaredDistance < FMath::Square(DistanceFilter.MaxDistance))
											{
												MaxSquaredDistance = CurrSquaredDistance;
											}
											else
											{
												PassedAIGridPointArray[PointIndex] = nullptr;
											}
										}
									}
								}
								break;

								default: break;
							}
						}
						FVector NewGroupTargetLocation;

						for (int32 PointIndex = 0; PointIndex < PassedAIGridPointArray.Num(); PointIndex++)
						{
							if (PassedAIGridPointArray[PointIndex])
							{
								NewGroupTargetLocation = PassedAIGridPointArray[PointIndex]->Location;

								break;
							}
						}
						FNavLocation NewTargetNavLocationForPawnMoving;

						for (int32 i = 0; i < InAttackingTeam.AttackingPawnGroupIndexArray.Num(); i++)
						{
							check(NavSystem->GetRandomReachablePointInRadius(NewGroupTargetLocation, GroupTacticActionArray[GroupIndex].GroupMemberDisperseRadius, NewTargetNavLocationForPawnMoving));

							*InAttackingTeam.TacticTaskForPawnArray[i] = NewGroupTacticTask;

							InAttackingTeam.TacticTaskForPawnArray[i]->TargetLocationForMoving = NewTargetNavLocationForPawnMoving.Location;
						}
					}
					break;

					case EMoveToTargetType::DefenceHint:
					{
						// Choice of point is left to pawn itself
					}
					break;

					default: break;
				}
			}
			break;

			default: break;
		}
	}
	if (InAttackingTeam.NextTacticActionComplexIndex + 1 < TacticActionComplexArray.Num())
	{
		InAttackingTeam.NextTacticActionComplexIndex++;
	}
	else
	{
		InAttackingTeam.NextTacticActionComplexIndex = 0;
	}
}

void UIDCrowdManager::TryGenerateTacticTasksForAllAttackingTeams()
{
	for (FAttackingTeam& AttackingTeam : AttackingTeamArray)
	{
		TryGenerateTacticTasks(AttackingTeam);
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

			TryClearAttackingTeams();

			TryRegenerateAIGrid();

			UpdateBattlefieldZoneTypeOfGridPointsForAllTeams();

			TryGenerateTacticTasksForAllAttackingTeams();
		}
	}
#endif // WITH_RECAST
}