// Scientific Ways

#include "Gameplay/AI/IDCrowdManager.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"
#include "Gameplay/AI/Tactics/IDTacticMeta.h"

void FCrowdPawnAndAIGridPointLinkData::SetBattlefieldZoneType(EBattlefieldZoneType InBattlefieldZoneType)
{
	if (BattlefieldZoneType != InBattlefieldZoneType)
	{
		LastBattlefieldZoneTypeChangeTime = FirstVertex->GetWorld()->GetTimeSeconds();
	}
	BattlefieldZoneType = InBattlefieldZoneType;
}

void FTacticTask::operator << (const FGroupTacticAction& InGroupTacticAction)
{
	GroupTacticActionType = InGroupTacticAction.GroupTacticActionType;

	switch (InGroupTacticAction.GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehaviour:
		{
			MinExecutionTime = InGroupTacticAction.MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::Shoot:
		{
			MinExecutionTime = InGroupTacticAction.MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::MoveTo:
		{
			MoveToTargetType = InGroupTacticAction.MoveToTargetType;

			MaxAcceptableRadius = InGroupTacticAction.GroupMemberDisperseRadius;

			switch (InGroupTacticAction.MoveToTargetType)
			{
				case EMoveToTargetType::AIGridPoint:
				{
					FVector TargetAIGridPoint;

					UIDCrowdManager* CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(Executor));

					FCrowdPawnData* ExecutorPawnData = CrowdManager->GetCrowdPawnData(Executor);

					FVector ExecutorTeamLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName);

					FVector ExecutorGroupLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName, ExecutorPawnData->GroupIndex);

					const TArray<FCrowdPawnAndAIGridPointLinkData*>& CrowdPawnAndAIGridPointLinkDataArray = CrowdManager->GetCrowdPawnAndAIGridPointLinks();

					float CurrSquaredDestance = NULL;

					float MinSquaredDestance = MAX_FLT;

					float MaxSquaredDestance = MIN_flt;

					bool bPassedDistanceTest;

					const TArray<FCrowdTeamData*>& CrowdTeamDataArray = CrowdManager->GetCrowdTeamDataArray();

					for (const FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
					{
						if (CrowdPawnAndAIGridPointLinkData->FirstVertex != Executor) continue;

						if (!InGroupTacticAction.DesiredBattlefieldZoneTypeArray.Contains(CrowdPawnAndAIGridPointLinkData->BattlefieldZoneType)) continue;

						if (InGroupTacticAction.bOnlyCoveredAIGridPoint && !CrowdPawnAndAIGridPointLinkData->bCoveredFor) continue;

						if (InGroupTacticAction.bOnlyUnoveredAIGridPoint && CrowdPawnAndAIGridPointLinkData->bCoveredFor) continue;

						FVector ContextLocation;

						bPassedDistanceTest = true;

						for (const FDistanceFilter& DistanceFilter : InGroupTacticAction.DistanceFilterArray)
						{
							switch (DistanceFilter.ContextType)
							{
								case EContextType::CurrentGroup:
								{
									ContextLocation = ExecutorGroupLocation;
								}
								break;

								case EContextType::OtherGroup:
								{
									ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName, DistanceFilter.OtherGroupIndex);
								}
								break;

								case EContextType::CurrentGroupTeam:
								{
									ContextLocation = ExecutorTeamLocation;
								}
								break;
	
								case EContextType::EnemyTeam:
								{
									for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
									{
										if (CrowdTeamData->Vertex == ExecutorPawnData->TeamName)
										{
											ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(CrowdTeamData->CurrentTargetEnemyTeamName);
										}
									}
								}
								break;

								case EContextType::Custom:
								{
									check(false);

									// ToDo if need
								}
								break;

								default: break;
							}
							CurrSquaredDestance = (ContextLocation - CrowdPawnAndAIGridPointLinkData->SecondVertex).SizeSquared();

							switch (DistanceFilter.DistanceFilterType)
							{
								case EDistanceFilterType::Min:
								{
									if (CurrSquaredDestance > MinSquaredDestance || CurrSquaredDestance < FMath::Square(DistanceFilter.MinDistance))
									{
										bPassedDistanceTest = false;
									}
								}
								break;

								case EDistanceFilterType::Max:
								{
									if (CurrSquaredDestance < MaxSquaredDestance || CurrSquaredDestance > FMath::Square(DistanceFilter.MaxDistance))
									{
										bPassedDistanceTest = false;
									}
								}
								break;

								default: break;
							}
							if (bPassedDistanceTest)
							{
								TargetAIGridPoint = CrowdPawnAndAIGridPointLinkData->SecondVertex;
							}
						}
					}
					UNavigationSystemV1* NavSystem = Cast<UNavigationSystemV1>(Executor->GetWorld()->GetNavigationSystem());

					FNavLocation NavTargetLocation;

					NavSystem->GetRandomReachablePointInRadius(TargetAIGridPoint, MaxAcceptableRadius, NavTargetLocation);

					TargetLocationForMoving = NavTargetLocation;
				}
				break;

				case EMoveToTargetType::DefenceHint:
				{
					check(false);

					// While it left to process by pawn AI itself
				}
				break;

				default: break;
			}
		}
		break;

		default: break;
	}
}

bool FTacticTask::IsCompleted()
{
	switch (GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehaviour:
		{
			return Executor->GetWorld()->GetTimeSeconds() - ExecutionStartTime > MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::Shoot:
		{
			return Executor->GetWorld()->GetTimeSeconds() - ExecutionStartTime > MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::MoveTo:
		{
			switch (MoveToTargetType)
			{
				case EMoveToTargetType::AIGridPoint:
				{
					return (Executor->GetActorLocation() - TargetLocationForMoving).SizeSquared() < FMath::Square(MaxAcceptableRadius);
				}
				break;

				case EMoveToTargetType::DefenceHint:
				{
					check(false); // While it left to process by pawn AI itself
				}
				break;

				default: break;
			}
		}
	}
	return true;
}

// Base // Begin
UIDCrowdManager::UIDCrowdManager()
{
	// Base // Begin
	Settings = Cast<UIDCrowdManagerSettings>(UIDCrowdManagerSettings::StaticClass()->GetDefaultObject());
	// Base // End

	// Debug // Begin
	LastDrawAIGridDebugTime = 0.0f;

	DebugContextPawn = nullptr;
	// Debug // End
	
	// CrowdTeam // Begin
	CrowdTeamDataArray.Reserve(3);

	bCanEditCrowdTeamData = true;
	// CrowdTeam // End

	// CrowdPawn // Begin
	CrowdPawnDataArray.Reserve(100);

	bCanEditCrowdPawnData = true;

	LastCrowdPawnsValidationTime = FMath::RandRange(0.0f, 10.0f);
	// CrowdPawn // End

	// AIGrid // Begin
	NewAIGridPointDataArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxLayersNum);

	AIGridPointDataArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxLayersNum);

	bCanEditAIGridPointData = true;

	LastNewAIGridCenterUpdateTime = FMath::RandRange(0.0f, 10.0f);

	LastAIGridRegenerationTime = FMath::RandRange(0.0f, 10.0f);

	NewAIGridCenter = FVector::ZeroVector;

	AIGridCenter = FVector::ZeroVector;

	CurrAIGridTraceIndex = 0;

	AIGridTraceDelegate.BindLambda([&](const FTraceHandle& Handle, FTraceDatum& InTraceDatum)
	{
		OnAIGridRegenerationTrace(Handle, InTraceDatum);
	});
	// AIGrid // End

	// CrowdTeam + AIGrid // Begin
	CrowdTeamAndAIGridPointLinkDataArray.Reserve(3 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxLayersNum);

	bCanEditCrowdTeamAndAIGridPointLinkData = true;
	// CrowdTeam + AIGrid // End

	// CrowdPawn + AIGrid // Begin
	CrowdPawnAndAIGridPointLinkDataArray.Reserve(100 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxLayersNum);

	bCanEditCrowdPawnAndAIGridPointLinkData = true;

	LastCrowdPawnAndAIGridPointLinkPathFindingResultsUpdateTime = FMath::RandRange(0.0f, 10.0f);

	LastAIGridPointFromCrowdPawnsCoverageUpdateTime = FMath::RandRange(0.0f, 10.0f);

	LastAIGridPointForCrowdPawnsCoverageUpdateTime = FMath::RandRange(0.0f, 10.0f);

	LastAIGridPointBattlefieldZoneTypesUpdateTime = FMath::RandRange(0.0f, 10.0f);

	//PathFindingQueryIDToRemoveNum = 0;

	CrowdPawnToAIGridPointNavPathQueryDelegate.BindLambda([&](int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr)
	{
		OnCrowdPawnToAIGridPointNavPathQuery(InUniqueQueryID, InNavigationQueryResult, InNavPathSharedPtr);
	});
	//CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.Reserve(100 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxLayersNum);
	// CrowdPawn + AIGrid // End

	// Tactics // Begin
	LastChangeActiveTacticsForCrowdTeamsTime = FMath::RandRange(0.0f, 10.0f);

	LastTryGenerateTacticTask = FMath::RandRange(0.0f, 10.0f);
	// Tactics // End
}

void UIDCrowdManager::OnNavDataRegistered(ANavigationData& InNavData) // UCrowdManagerBase
{
	Super::OnNavDataRegistered(InNavData);

	// Base // Begin
	NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());

	check(NavSystem);
	// Base // End
}

void UIDCrowdManager::Tick(float InDeltaTime)
{
	Super::Tick(InDeltaTime);

	DrawAIGridDebug();

#if WITH_RECAST
	if (DetourCrowd && !CrowdPawnDataArray.IsEmpty())
	{
		int32 NumActive = DetourCrowd->cacheActiveAgents();

		if (NumActive > 0)
		{
			//RemoveDeadCrowdPawns();

			ValidateCrowdPawns();

			TryUpdateNewAIGridCenter();

			TryRegenerateAIGrid();

			TryUpdateCrowdTeamAndAIGridPointLinkData();

			TryUpdateCrowdPawnAndAIGridPointLinkData();

			TryGenerateTacticTasks();
		}
	}
#endif // WITH_RECAST
}
// Base // End

// Graph structure common // Begin
template<typename LinkDataType, typename FirstVertexType, typename SecondVertexType>
LinkDataType* UIDCrowdManager::MakeLink(FirstVertexType& InFirstVertex, SecondVertexType& InSecondVertex)
{
	return new LinkDataType(InFirstVertex, InSecondVertex);
}

template<typename FirstVertexType, typename LinkDataType>
bool UIDCrowdManager::DeleteLinksByFirstVertex(FirstVertexType& InVertex, TArray<LinkDataType*>& InLinkDataArray)
{
	bool bRemovedSomething = false;

	for (int32 i = 0; i < InLinkDataArray.Num(); i++)
	{
		check(InLinkDataArray[i]); // LinkDataArray mustn't contain nullptr

		if (InLinkDataArray[i]->FirstVertex == InVertex)
		{
			delete InLinkDataArray[i];

			InLinkDataArray[i] = nullptr;

			InLinkDataArray.RemoveAtSwap(i); // Slippery place

			i--;

			bRemovedSomething = true;
		}
	}
	return bRemovedSomething;
}

template<typename SecondVertexType, typename LinkDataType>
bool UIDCrowdManager::DeleteLinksBySecondVertex(SecondVertexType& InVertex, TArray<LinkDataType*>& InLinkDataArray)
{
	bool bRemovedSomething = false;

	for (int32 i = 0; i < InLinkDataArray.Num(); i++)
	{
		check(InLinkDataArray[i]); // LinkDataArray mustn't contain nullptr

		if (InLinkDataArray[i]->SecondVertex == InVertex)
		{
			delete InLinkDataArray[i];

			InLinkDataArray[i] = nullptr;

			InLinkDataArray.RemoveAtSwap(i); // Slippery place

			i--;

			bRemovedSomething = true;
		}
	}
	return bRemovedSomething;
}
// Graph structure common // End

// Debug // Begin
void UIDCrowdManager::DrawAIGridDebug()
{
	UWorld* World = GetWorld();

	if (World->GetTimeSeconds() - Settings->AIGridDebugSettings.DrawDebugLifeTime < LastDrawAIGridDebugTime) return;

	LastDrawAIGridDebugTime = World->GetTimeSeconds();

	FVector AIGridPointExtent = FVector(30.0f, 30.0f, 5.0f);

	GEngine->AddOnScreenDebugMessage(-1, Settings->AIGridDebugSettings.DrawDebugLifeTime, FColor::Red, FString::Printf(TEXT("AIGridPoints Num: %d"), AIGridPointDataArray.Num()));

	switch (Settings->AIGridDebugSettings.AIGridGebugType)
	{
		case EAIGridGebugType::JustShowGrid:
		{
			for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
			{
				DrawDebugBox(World, AIGridPointData->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.JustShowGridColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
			}
		}
		break;

		case EAIGridGebugType::ShowCoverage:
		{
			if (!DebugContextPawn) return;

			DrawDebugString(GetWorld(), DebugContextPawn->GetActorLocation() + FVector(0.0f, 0.0f, 130.0f), TEXT("Debug Context"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 2.0f);

			if (Settings->AIGridDebugSettings.CoverageRelationType == ECoverageRelationType::ForContextPawn)
			{
				for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
				{
					if (CrowdPawnAndAIGridPointLinkData->FirstVertex == DebugContextPawn)
					{
						if (CrowdPawnAndAIGridPointLinkData->bCoveredFor)
						{
							DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.CoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
						}
						else
						{
							DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.UncoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
						}
					}
				}
			}
			else if (Settings->AIGridDebugSettings.CoverageRelationType == ECoverageRelationType::FromContextPawn)
			{
				for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
				{
					if (CrowdPawnAndAIGridPointLinkData->FirstVertex == DebugContextPawn)
					{
						if (CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
						{
							DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.CoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
						}
						else
						{
							DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.UncoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
						}
					}
				}
			}
		}
		break;

		case EAIGridGebugType::ShowBattlefieldZones:
		{
			if (!DebugContextPawn) return;

			DrawDebugString(GetWorld(), DebugContextPawn->GetActorLocation() + FVector(0.0f, 0.0f, 130.0f), TEXT("Debug Context"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 2.0f);

			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
			{
				if (CrowdPawnAndAIGridPointLinkData->FirstVertex != DebugContextPawn) continue;

				switch (CrowdPawnAndAIGridPointLinkData->BattlefieldZoneType)
				{
					case EBattlefieldZoneType::TeamZone:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.TeamZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					case EBattlefieldZoneType::Front:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.FrontZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					case EBattlefieldZoneType::Rear:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.RearZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					case EBattlefieldZoneType::Flank:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex, AIGridPointExtent, Settings->AIGridDebugSettings.FlankZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					default: break;
				}
			}
		}
		break;

		default: break;
	}
}
// Debug // End

// CrowdTeam // Begin
FName UIDCrowdManager::GetRelevantEnemyTeamName(FName InInquiringTeamName)
{
	FName OutRelevantTeamName = FDefaultTeams::None;

	FVector InquiringTeamCenterLocation = GetCrowdPawnMeetingCenter(InInquiringTeamName);

	FVector EnemyTeamCenterLocation;

	float MinSquaredDistance = MAX_FLT;

	float CurrSquaredDistance = NULL;

	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		if (CrowdTeamData->Vertex == InInquiringTeamName) continue;

		EnemyTeamCenterLocation = GetCrowdPawnMeetingCenter(CrowdTeamData->Vertex);

		CurrSquaredDistance = (EnemyTeamCenterLocation - InquiringTeamCenterLocation).SizeSquared();

		if (CurrSquaredDistance < MinSquaredDistance)
		{
			MinSquaredDistance = CurrSquaredDistance;

			OutRelevantTeamName = CrowdTeamData->Vertex;
		}
	}
	return OutRelevantTeamName;
}
// CrowdTeam // End

// CrowdPawn // Begin
void UIDCrowdManager::TryAddCrowdPawn(APawn* InPawn)
{
	if (TScriptInterface<ITeamInterface> TeamInterface = InPawn)
	{
		const FTeamIdentity& TeamIdentity = TeamInterface->GetTeamIdentity();

		if (TeamIdentity.TeamName == FDefaultTeams::Spectator) return;

		for (const FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (CrowdPawnData->Vertex == InPawn) return;
		}
		FCrowdPawnData* NewCrowdPawnData = new FCrowdPawnData(InPawn, TeamIdentity.TeamName);

		CrowdPawnDataArray.Add(NewCrowdPawnData);

		bool bHasAccordingTeam = false;

		for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
		{
			if (CrowdTeamData->Vertex == TeamIdentity.TeamName)
			{
				bHasAccordingTeam = true;

				break;
			}
		}
		if (!bHasAccordingTeam)
		{
			CrowdTeamDataArray.Add(new FCrowdTeamData(TeamIdentity.TeamName));
		}
		for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
		{
			CrowdPawnAndAIGridPointLinkDataArray.Add((MakeLink<FCrowdPawnAndAIGridPointLinkData, APawn*, FVector>(InPawn, AIGridPointData->Vertex)));
		}
	}
}

bool UIDCrowdManager::RemoveCrowdPawn(APawn* InPawn)
{
	FCrowdPawnData* RemovedCrowdPawnData = GetCrowdPawnData(InPawn);

	if (!RemovedCrowdPawnData) return false;

	CrowdPawnDataArray.RemoveSwap(RemovedCrowdPawnData);

	FName RemovedCrowdPawnTeamName = RemovedCrowdPawnData->TeamName;

	delete RemovedCrowdPawnData;

	for (TDoubleLinkedList<TPair<int32, FCrowdPawnAndAIGridPointLinkData*>>::TIterator It(CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.GetHead()); It; ++It)
	{
		if (It.GetNode()->GetValue().Value->FirstVertex == InPawn)
		{
			CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.RemoveNode(It.GetNode());
		}
	}
	DeleteLinksByFirstVertex<APawn*, FCrowdPawnAndAIGridPointLinkData>(InPawn, CrowdPawnAndAIGridPointLinkDataArray);

	bool bNeedDeleteTeamData = true;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (CrowdPawnData->TeamName == RemovedCrowdPawnTeamName)
		{
			bNeedDeleteTeamData = false;

			break;
		}
	}
	if (bNeedDeleteTeamData)
	{ 
		for (int32 i = 0; i < CrowdTeamDataArray.Num(); i++)
		{
			if (CrowdTeamDataArray[i]->Vertex == RemovedCrowdPawnTeamName)
			{
				delete CrowdTeamDataArray[i];

				CrowdTeamDataArray[i] = nullptr;

				CrowdTeamDataArray.RemoveAtSwap(i);
			}
		}
	}
	for (int32 i = 0; i < TacticTaskArray.Num(); i++)
	{
		if (TacticTaskArray[i]->Executor == InPawn)
		{
			delete TacticTaskArray[i];

			TacticTaskArray[i] = nullptr;

			TacticTaskArray.RemoveAtSwap(i);
		}
	}
	return true;
}

FCrowdPawnData* UIDCrowdManager::GetCrowdPawnData(APawn* InPawn)
{
	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (CrowdPawnData->Vertex == InPawn)
		{
			return CrowdPawnData;
		}
	}
	return nullptr;
}

FVector UIDCrowdManager::GetPawnsMeetingCenter(TArray<APawn*> InPawnArray)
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

FVector UIDCrowdManager::GetCrowdPawnMeetingCenter(FName InTeamName/* = FName(TEXT("All Crowd Teams"))*/, int32 InGroupIndex/* = -1*/)
{
	bool bAllCrowdTeams = InTeamName == FName(TEXT("All Crowd Teams"));

	FVector SumVector = FVector::ZeroVector;

	int32 PawnCount = 0;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->bValid) continue;

		if (bAllCrowdTeams || CrowdPawnData->TeamName == InTeamName)
		{
			if (InGroupIndex == -1 || CrowdPawnData->GroupIndex == InGroupIndex)
			{
				SumVector += CrowdPawnData->Vertex->GetActorLocation();

				PawnCount++;
			}
		}
	}
	return SumVector / PawnCount;
}

void UIDCrowdManager::ValidateCrowdPawns()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastCrowdPawnsValidationTime < Settings->CrowdPawnsValidationDeltaTime) return;

	LastCrowdPawnsValidationTime = WorldTime;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if ((CrowdPawnData->Vertex->GetActorLocation() - AIGridCenter).SizeSquared() > FMath::Square(Settings->MaxRadiusForProcessCrowdPawns))
		{
			CrowdPawnData->bValid = false;
		}
		else
		{
			CrowdPawnData->bValid = true;
		}
	}
}

//bool UIDCrowdManager::RemoveDeadCrowdPawns()
//{
//	bool bRemovedSomething = false;
//
//	TArray<APawn*> DeadCrowdPawnArray;
//
//	for (TPair<APawn*, FCrowdPawnData>& CrowdPawnDataPair : CrowdPawnDataMap)
//	{
//		if (!CrowdPawnDataPair.Key || CrowdPawnDataPair.Key->IsPendingKillPending())
//		{
//			DeadCrowdPawnArray.Add(CrowdPawnDataPair.Key);
//		}
//	}
//	for (APawn* DeadCrowdPawn : DeadCrowdPawnArray)
//	{
//		RemoveCrowdPawn(DeadCrowdPawn);
//
//		bRemovedSomething = true;
//	}
//	return bRemovedSomething;
//}

bool UIDCrowdManager::RemoveInvalidCrowdPawns()
{
	bool bRemovedSomething = false;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->bValid)
		{
			RemoveCrowdPawn(CrowdPawnData->Vertex);

			bRemovedSomething = true;
		}
	}
	return bRemovedSomething;
}
// CrowdPawn // End

// AIGrid // Begin
void UIDCrowdManager::TryUpdateNewAIGridCenter()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastNewAIGridCenterUpdateTime < Settings->NewAIGridCenterUpdateDeltaTime) return;

	LastNewAIGridCenterUpdateTime = WorldTime;

	NewAIGridCenter = GetCrowdPawnMeetingCenter();

	double ReminderByX = static_cast<int32>(NewAIGridCenter.X - AIGridCenter.X) % static_cast<int32>(Settings->AIGridParams.SpaceBetween);

	double ReminderByY = static_cast<int32>(NewAIGridCenter.Y - AIGridCenter.Y) % static_cast<int32>(Settings->AIGridParams.SpaceBetween);

	NewAIGridCenter.X = ReminderByX > 0 ? NewAIGridCenter.X - ReminderByX : NewAIGridCenter.X + ReminderByX;

	NewAIGridCenter.Y = ReminderByY > 0 ? NewAIGridCenter.Y - ReminderByY : NewAIGridCenter.Y + ReminderByY;
}

void UIDCrowdManager::TryRegenerateAIGrid()
{
	UWorld* World = GetWorld();

	float TimeSeconds = World->GetTimeSeconds();

	if (!bAIGridRegenerationInProcess)
	{
		if ((TimeSeconds - LastAIGridRegenerationTime) < Settings->AIGridRegenerationMinDeltaTime) return;

		if ((NewAIGridCenter - AIGridCenter).SizeSquared() < FMath::Square(Settings->MinCenterDisplacementToAIGridRegeneration)) return;

		for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
		{
			AIGridPointData->bValid = false;
		}
		bAIGridRegenerationInProcess = true;

		FVector FirstTraceStartLocation = NewAIGridCenter + FVector(Settings->AIGridParams.HalfSize, -Settings->AIGridParams.HalfSize, Settings->AIGridParams.AverageSpaceBetweenLayers * Settings->AIGridParams.MaxLayersNum / 2);

		FVector TraceStartLocation = FirstTraceStartLocation;

		FVector TraceEndLocation = FirstTraceStartLocation;

		for (int32 x = 0; x < Settings->AIGridParams.GridSize; x++)
		{
			for (int32 y = 0; y < Settings->AIGridParams.GridSize; y++)
			{
				TraceStartLocation.X = FirstTraceStartLocation.X - x * Settings->AIGridParams.SpaceBetween;

				TraceStartLocation.Y = FirstTraceStartLocation.Y + y * Settings->AIGridParams.SpaceBetween;

				TraceEndLocation = TraceStartLocation + FVector(0.f, 0.f, -Settings->AIGridParams.AverageSpaceBetweenLayers * Settings->AIGridParams.MaxLayersNum);

				World->AsyncLineTraceByChannel(EAsyncTraceType::Multi, TraceStartLocation, TraceEndLocation, ECC_OverlapAllShapes, FCollisionQueryParams::DefaultQueryParam, FCollisionResponseParams::DefaultResponseParam, &AIGridTraceDelegate);
			}
		}
	}
	else if (CurrAIGridTraceIndex >= Settings->AIGridParams.GridSizeSquared)
	{
		AIGridCenter = NewAIGridCenter;

		DrawDebugBox(World, AIGridCenter, FVector(50, 50, 50), FColor::Red, false, 20, 0, 30.0f);

		LastAIGridRegenerationTime = TimeSeconds;

		CurrAIGridTraceIndex = 0;

		DeleteInvalidAIGridPoints();

		AddNewAIGridPoints();

		bAIGridRegenerationInProcess = false;

		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("AIGrid regenerated"));
	}
}

void UIDCrowdManager::OnAIGridRegenerationTrace(const FTraceHandle& InTraceHandle, FTraceDatum& InTraceDatum)
{
	TArray<FVector> ValidHitLocationArray;

	if (InTraceDatum.OutHits.Num() >= 1)
	{
		ValidHitLocationArray.Add(InTraceDatum.OutHits[0].ImpactPoint);

		int32 InvalidHitsNum = 0;

		for (int32 i = 1; i < InTraceDatum.OutHits.Num(); i++)
		{
			if (ValidHitLocationArray[i - InvalidHitsNum - 1].Z - InTraceDatum.OutHits[i].ImpactPoint.Z > Settings->AIGridParams.MinSpaceBetweenLayers)
			{
				ValidHitLocationArray.Add(InTraceDatum.OutHits[i].ImpactPoint);
			}
			else InvalidHitsNum++;
		}
	}
	bool bAIGridHasSamePoint = false;;

	for (FVector& ValidHitLocation : ValidHitLocationArray)
	{
		bAIGridHasSamePoint = false;

		for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
		{
			if ((AIGridPointData->Vertex - ValidHitLocation).IsNearlyZero(10.0f))
			{
				AIGridPointData->bValid = true;

				bAIGridHasSamePoint = true;

				break;
			}
		}
		if (bAIGridHasSamePoint) continue;

		FAIGridPointData* NewAIGridPointData = new FAIGridPointData(ValidHitLocation);

		NewAIGridPointDataArray.Add(NewAIGridPointData);
	}
	CurrAIGridTraceIndex++;
}

void UIDCrowdManager::DeleteInvalidAIGridPoints()
{
	for (int32 i = 0; i < AIGridPointDataArray.Num(); i++)
	{
		if (AIGridPointDataArray[i]->bValid) continue;

		for (TDoubleLinkedList<TPair<int32, FCrowdPawnAndAIGridPointLinkData*>>::TIterator It(CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.GetHead()); It; ++It)
		{
			if (It.GetNode()->GetValue().Value->SecondVertex == AIGridPointDataArray[i]->Vertex)
			{
				CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.RemoveNode(It.GetNode());
			}
		}
		DeleteLinksBySecondVertex<FVector, FCrowdPawnAndAIGridPointLinkData>(AIGridPointDataArray[i]->Vertex, CrowdPawnAndAIGridPointLinkDataArray);
		
		DeleteLinksBySecondVertex<FVector, FCrowdTeamAndAIGridPointLinkData>(AIGridPointDataArray[i]->Vertex, CrowdTeamAndAIGridPointLinkDataArray);

		delete AIGridPointDataArray[i];

		AIGridPointDataArray[i] = nullptr;

		AIGridPointDataArray.RemoveAtSwap(i);

		i--;
	}
}

void UIDCrowdManager::AddNewAIGridPoints()
{
	AIGridPointDataArray += NewAIGridPointDataArray;

	for (FAIGridPointData* NewAIGridPointData : NewAIGridPointDataArray)
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			CrowdPawnAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdPawnAndAIGridPointLinkData, APawn*, FVector>(CrowdPawnData->Vertex, NewAIGridPointData->Vertex));
		}
		for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
		{
			CrowdTeamAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdTeamAndAIGridPointLinkData, FName, FVector>(CrowdTeamData->Vertex, NewAIGridPointData->Vertex));
		}
	}
	NewAIGridPointDataArray.Empty();
}
// AIGrid // End

// CrowdTeam + AIGrid // Begin
FVector UIDCrowdManager::TakeRelevantAIGridPoint(APawn* InPawn, bool bCovered)
{
	if (!InPawn) return FVector::ZeroVector;

	int32 CheckedLinksWithInquiringPawnNum = 0;

	if (AIDAIController* IDAIController = Cast<AIDAIController>(InPawn->GetController()))
	{
		TArray<FCrowdPawnAndAIGridPointLinkData*> InquiringCrowdPawnAndAIGridPointLinkDataArray;

		InquiringCrowdPawnAndAIGridPointLinkDataArray.Reserve(AIGridPointDataArray.Num());

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData->FirstVertex == InPawn)
			{
				InquiringCrowdPawnAndAIGridPointLinkDataArray.Add(CrowdPawnAndAIGridPointLinkData);

				CrowdPawnAndAIGridPointLinkData->bTaken = false;

				CheckedLinksWithInquiringPawnNum++;

				if (CheckedLinksWithInquiringPawnNum >= AIGridPointDataArray.Num()) break;
			}
		}
		FName InquiringPawnTeam = GetCrowdPawnData(InPawn)->TeamName;

		float MinPathLength = MAX_FLT;

		float CurrentPathLength = NULL;

		FVector RelevantAIGridPoint = FVector(4, 0, 4);

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData->FirstVertex == InPawn) continue;

			if (CrowdPawnAndAIGridPointLinkData->bCoveredFor != bCovered) continue;

			if (CrowdPawnAndAIGridPointLinkData->bTaken) continue;

			if (GetCrowdPawnData(CrowdPawnAndAIGridPointLinkData->FirstVertex)->TeamName == InquiringPawnTeam) continue;

			if (!CrowdPawnAndAIGridPointLinkData->PathFindingResult.IsSuccessful()) continue;

			CurrentPathLength = CrowdPawnAndAIGridPointLinkData->PathFindingResult.Path->GetLength();

			if (CurrentPathLength < MinPathLength)
			{
				RelevantAIGridPoint = CrowdPawnAndAIGridPointLinkData->SecondVertex;

				MinPathLength = CurrentPathLength;
			}
		}
		if (RelevantAIGridPoint != FVector(4, 0, 4))
		{
			for (FCrowdPawnAndAIGridPointLinkData* InquiringLinkData : InquiringCrowdPawnAndAIGridPointLinkDataArray)
			{
				if (InquiringLinkData->SecondVertex == RelevantAIGridPoint)
				{
					InquiringLinkData->bTaken = true;

					IDAIController->StoredAIGridPoint = RelevantAIGridPoint;
				}
			}
			return RelevantAIGridPoint;
		}
	}
	return FVector::ZeroVector;
}

bool UIDCrowdManager::TryFreeAIGridPoint(APawn* InPawn)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InPawn->GetController()))
	{
		FVector StoredAIGridPoint = IDAIController->StoredAIGridPoint;

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData->FirstVertex == InPawn && CrowdPawnAndAIGridPointLinkData->SecondVertex == StoredAIGridPoint)
			{
				CrowdPawnAndAIGridPointLinkData->bTaken = false;

				IDAIController->StoredAIGridPoint = FVector(4, 0, 4);

				return true;
			}
		}
	}
	return false;
}

void UIDCrowdManager::TryUpdateCrowdTeamAndAIGridPointLinkData()
{

}
// CrowdTeam + AIGrid // End

// CrowdPawn + AIGrid // Begin
void UIDCrowdManager::TryUpdateCrowdPawnAndAIGridPointLinkData()
{
	TryUpdateCrowdPawnAndAIGridPointLinkPathFindingResults();

	TryUpdateAIGridPointsCoverageFromCrowdPawns();

	TryUpdateAIGridPointsCoverageForCrowdPawns();

	TryUpdateAIGridPointBattlefieldZoneTypesForCrowdPawns();
}

void UIDCrowdManager::TryUpdateCrowdPawnAndAIGridPointLinkPathFindingResults()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastCrowdPawnAndAIGridPointLinkPathFindingResultsUpdateTime < Settings->CrowdPawnAndAIGridPointLinkPathFindingResultsUpdateDeltaTime) return;

	LastCrowdPawnAndAIGridPointLinkPathFindingResultsUpdateTime = WorldTime;

	APawn* CrowdPawn;

	FVector AIGridPoint;

	FVector CrowdPawnLocation;

	ANavigationData* NavigationData;

	int32 PathFindingQueryID;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		CrowdPawn = CrowdPawnAndAIGridPointLinkData->FirstVertex;

		AIGridPoint = CrowdPawnAndAIGridPointLinkData->SecondVertex;

		const FNavAgentProperties& NavAgentProperties = CrowdPawn->GetNavAgentPropertiesRef();

		CrowdPawnLocation = CrowdPawn->GetActorLocation();

		NavigationData = NavSystem->GetNavDataForProps(NavAgentProperties, CrowdPawnLocation);

		if (!NavigationData) NavigationData = NavSystem->GetDefaultNavDataInstance();

		FPathFindingQuery Query(CrowdPawn, *NavigationData, CrowdPawnLocation, AIGridPoint);

		Query.SetAllowPartialPaths(false);

		PathFindingQueryID = NavSystem->FindPathAsync(NavAgentProperties, Query, CrowdPawnToAIGridPointNavPathQueryDelegate);

		CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.AddTail(TPair<int32, FCrowdPawnAndAIGridPointLinkData*>(PathFindingQueryID, CrowdPawnAndAIGridPointLinkData));
	}
}

void UIDCrowdManager::OnCrowdPawnToAIGridPointNavPathQuery(int32 InUniqueQueryID, ENavigationQueryResult::Type InNavigationQueryResult, FNavPathSharedPtr InNavPathSharedPtr)
{
	for (TDoubleLinkedList<TPair<int32, FCrowdPawnAndAIGridPointLinkData*>>::TIterator It(CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.GetHead()); It; ++It)
	{
		if (It.GetNode()->GetValue().Key == InUniqueQueryID)
		{
			It.GetNode()->GetValue().Value->PathFindingResult.Result = InNavigationQueryResult;

			It.GetNode()->GetValue().Value->PathFindingResult.Path = InNavPathSharedPtr;

			CrowdPawnAndAIGridPointLinkDataForPathFindingQueryIDList.RemoveNode(It.GetNode());

			return;
		}
	}
}

void UIDCrowdManager::TryUpdateAIGridPointsCoverageFromCrowdPawns()
{
	UWorld* World = GetWorld();

	if (World->GetTimeSeconds() - LastAIGridPointFromCrowdPawnsCoverageUpdateTime < Settings->AIGridPointFromCrowdPawnsCoverageUpdateDeltaTime) return;

	LastAIGridPointFromCrowdPawnsCoverageUpdateTime = World->GetTimeSeconds();

	FVector CrowdPawnViewLocation;

	FCollisionQueryParams CollisionQueryParams = FCollisionQueryParams::DefaultQueryParam;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		CrowdPawnViewLocation = CrowdPawnAndAIGridPointLinkData->FirstVertex->GetPawnViewLocation();

		CollisionQueryParams.ClearIgnoredActors();

		CollisionQueryParams.AddIgnoredActor(CrowdPawnAndAIGridPointLinkData->FirstVertex);

		CrowdPawnAndAIGridPointLinkData->bCoveredFrom = World->LineTraceTestByChannel(CrowdPawnViewLocation, CrowdPawnAndAIGridPointLinkData->SecondVertex + FVector(0.0f, 0.0f, 50.f), ECC_OnlyCharacterIgnore, CollisionQueryParams);
	}
}

void UIDCrowdManager::TryUpdateAIGridPointsCoverageForCrowdPawns()
{
	UWorld* World = GetWorld();

	if (World->GetTimeSeconds() - LastAIGridPointForCrowdPawnsCoverageUpdateTime < Settings->AIGridPointForCrowdPawnsCoverageUpdateDeltaTime) return;

	LastAIGridPointForCrowdPawnsCoverageUpdateTime = World->GetTimeSeconds();

	FVector CrowdPawnViewLocation;

	TArray<FCrowdPawnAndAIGridPointLinkData*> CurrCrowdPawnLinkDataArray;

	CurrCrowdPawnLinkDataArray.Init(nullptr, AIGridPointDataArray.Num());

	int32 CurrPawnIndex = NULL;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->bValid) continue;

		CurrPawnIndex = 0;

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData->FirstVertex == CrowdPawnData->Vertex)
			{
				CrowdPawnAndAIGridPointLinkData->bCoveredFor = true;

				CurrCrowdPawnLinkDataArray[CurrPawnIndex] = CrowdPawnAndAIGridPointLinkData;

				CurrPawnIndex++;
			}
		}
		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnData->Vertex == CrowdPawnAndAIGridPointLinkData->FirstVertex) continue;

			if (GetCrowdPawnData(CrowdPawnAndAIGridPointLinkData->FirstVertex)->TeamName == CrowdPawnData->TeamName) continue;

			for (int32 i = 0; i < CurrCrowdPawnLinkDataArray.Num(); i++)
			{
				if (CurrCrowdPawnLinkDataArray[i]->bCoveredFor && CurrCrowdPawnLinkDataArray[i]->SecondVertex == CrowdPawnAndAIGridPointLinkData->SecondVertex)
				{
					if (!CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
					{
						CurrCrowdPawnLinkDataArray[i]->bCoveredFor = false;
					}
				}
			}
		}
	}
}

void UIDCrowdManager::TryUpdateAIGridPointBattlefieldZoneTypesForCrowdPawns()
{
	if (!bCanEditCrowdPawnData || !bCanEditAIGridPointData) return;

	if (GetWorld()->GetTimeSeconds() - LastAIGridPointBattlefieldZoneTypesUpdateTime < Settings->AIGridPointBattlefieldZoneTypeUpdateDeltaTime) return;

	LastAIGridPointBattlefieldZoneTypesUpdateTime = GetWorld()->GetTimeSeconds();

	bCanEditCrowdPawnData = bCanEditAIGridPointData = false;

	AsyncThread([&]()
	{
		APawn* CrowdPawn;

		FVector AIGridPoint;

		FVector CrowdPawnLocation;

		FVector CrowdPawnViewDirection;

		FVector CrowdPawnToAIGridPointDirection;

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			CrowdPawn = CrowdPawnAndAIGridPointLinkData->FirstVertex;

			AIGridPoint = CrowdPawnAndAIGridPointLinkData->SecondVertex;

			CrowdPawnLocation = CrowdPawn->GetActorLocation();

			if ((CrowdPawnLocation - AIGridPoint).SizeSquared() < 64e4)
			{
				CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(EBattlefieldZoneType::TeamZone);

				continue;
			}
			CrowdPawnViewDirection = CrowdPawn->Controller->GetControlRotation().Vector();

			CrowdPawnViewDirection.Z = 0.0f;

			CrowdPawnToAIGridPointDirection = AIGridPoint - CrowdPawnLocation;

			CrowdPawnToAIGridPointDirection.Z = 0.0f;

			CrowdPawnToAIGridPointDirection.Normalize();

			if (FMath::PointDistToLine(AIGridPoint, CrowdPawnViewDirection, CrowdPawnLocation) < 800.0f)
			{
				if ((CrowdPawnViewDirection + CrowdPawnToAIGridPointDirection).SizeSquared() > 1.4f) // Is AIGridPoint ahead of CrowdPawn?
				{
					CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(EBattlefieldZoneType::Front);
				}
				else
				{
					CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(EBattlefieldZoneType::Rear);
				}
			}
			else
			{
				CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(EBattlefieldZoneType::Flank);
			}
		}
		bCanEditCrowdPawnData = bCanEditAIGridPointData = true;
	});
}
// CrowdPawn + AIGrid // End

// Tactics // Begin
void UIDCrowdManager::AddTactic(TSubclassOf<AIDTacticMeta>& InTacticClass)
{
	//AIDTacticMeta* NewTacticMeta = InTacticClass.GetDefaultObject();

	FActorSpawnParameters ActorSpawnParameters;

	//ActorSpawnParameters.Template = NewTacticMeta;

	AIDTacticMeta* NewTacticMeta = Cast<AIDTacticMeta>(GetWorld()->SpawnActor(InTacticClass));

	if (!NewTacticMeta) return;

	TacticMetaArray.Add(NewTacticMeta);
}

void UIDCrowdManager::TakeTacticTask(APawn* InPawn)
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InPawn->GetController()))
	{
		for (FTacticTask* TacticTask : TacticTaskArray)
		{
			if (TacticTask->Executor == InPawn)
			{
				IDAIController->StoredTacticTask = *TacticTask;
			}
		}
	}
}

void UIDCrowdManager::TryChangeActiveTacticsForCrowdTeams()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastChangeActiveTacticsForCrowdTeamsTime < Settings->TryChangeActiveTacticsForCrowdTeamsDeltaTime) return;

	LastChangeActiveTacticsForCrowdTeamsTime = WorldTime;

	bool bChanged;

	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		bChanged = false;

		if (!CrowdTeamData->ActiveTactic)
		{
			for (AIDTacticMeta* TacticMeta : TacticMetaArray)
			{
				if (!TacticMeta->IsTacticGoalAchieved(CrowdTeamData->Vertex) && TacticMeta->IsTacticRelevant(CrowdTeamData->Vertex))
				{
					CrowdTeamData->ActiveTactic = TacticMeta;

					CrowdTeamData->CurrentTargetEnemyTeamName = GetRelevantEnemyTeamName(CrowdTeamData->Vertex);

					CrowdTeamData->NextTacticActionComplexIndex = 0;

					bChanged = true;

					break;
				}
			}
		}
		else if (CrowdTeamData->ActiveTactic->IsTacticGoalAchieved(CrowdTeamData->Vertex) || !CrowdTeamData->ActiveTactic->IsTacticRelevant(CrowdTeamData->Vertex))
		{
			for (AIDTacticMeta* TacticMeta : TacticMetaArray)
			{
				if (!TacticMeta->IsTacticGoalAchieved(CrowdTeamData->Vertex) && TacticMeta->IsTacticRelevant(CrowdTeamData->Vertex))
				{
					CrowdTeamData->ActiveTactic = TacticMeta;

					CrowdTeamData->CurrentTargetEnemyTeamName = GetRelevantEnemyTeamName(CrowdTeamData->Vertex);

					CrowdTeamData->NextTacticActionComplexIndex = 0;

					bChanged = true;

					break;
				}
			}
		}
		if (!bChanged && CrowdTeamData->ActiveTactic)
		{
			CrowdTeamData->ActiveTactic = nullptr;

			CrowdTeamData->NextTacticActionComplexIndex = 0;
		}
	}
}

void UIDCrowdManager::TryGenerateTacticTasks()
{
	TryChangeActiveTacticsForCrowdTeams();

	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastTryGenerateTacticTask < Settings->GenerateTacticTaskTryDeltaTime) return;

	LastTryGenerateTacticTask = WorldTime;

	bool bCrowdTeamNeedNewTacticTasks = true;

	for (int32 i = 0; i < TacticTaskArray.Num(); i++)
	{
		if (TacticTaskArray[i]->IsCompleted())
		{
			TacticTaskArray.RemoveAtSwap(i);
		}
	}
	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		if (!CrowdTeamData->ActiveTactic) continue;

		for (FTacticTask* TacticTask : TacticTaskArray)
		{
			if (GetCrowdPawnData(TacticTask->Executor)->TeamName == CrowdTeamData->Vertex)
			{
				bCrowdTeamNeedNewTacticTasks = false;

				break;
			}
		}
		if (!bCrowdTeamNeedNewTacticTasks) continue;

		RecomposeGroupsForNextTacticAction(CrowdTeamData);

		const TArray<FTacticActionComplex*> TacticActionComplexArray = CrowdTeamData->ActiveTactic->GetTacticActionComplexArray();

		const FTacticActionComplex* TacticActionComplex = TacticActionComplexArray[CrowdTeamData->NextTacticActionComplexIndex];

		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (!CrowdPawnData->bValid) continue;

			if (CrowdPawnData->Vertex && CrowdPawnData->GroupIndex != -1 && CrowdPawnData->TeamName == CrowdTeamData->Vertex)
			{
				FTacticTask* NewTacticTask = new FTacticTask(CrowdPawnData->Vertex);

				const FGroupTacticAction& GroupTacticAction = TacticActionComplex->GroupTacticActionArray[CrowdPawnData->GroupIndex];

				*NewTacticTask << GroupTacticAction;

				TacticTaskArray.Add(NewTacticTask);
			}
		}
		CrowdTeamData->NextTacticActionComplexIndex++;

		if (CrowdTeamData->NextTacticActionComplexIndex + 1 < TacticActionComplexArray.Num())
		{
			CrowdTeamData->NextTacticActionComplexIndex++;
		}
		else
		{
			CrowdTeamData->NextTacticActionComplexIndex = 0;
		}
	}
}

void UIDCrowdManager::RecomposeGroupsForNextTacticAction(FCrowdTeamData* InCrowdTeamData)
{
	if (!InCrowdTeamData || !InCrowdTeamData->ActiveTactic) return;

	const TArray<struct FTacticActionComplex*>& TacticActionComplexArray = InCrowdTeamData->ActiveTactic->GetTacticActionComplexArray();

	if (TacticActionComplexArray.IsEmpty()) return;

	const TArray<FGroupTacticAction>& GroupTacticActionArray = TacticActionComplexArray[InCrowdTeamData->NextTacticActionComplexIndex]->GroupTacticActionArray;

	TArray<FCrowdPawnData*> CurrTeamCrowdPawnDataArray;

	TArray<int32> OldCrowdPawnGroupIndexArray;

	CurrTeamCrowdPawnDataArray.Reserve(CrowdPawnDataArray.Num());

	OldCrowdPawnGroupIndexArray.Reserve(CrowdPawnDataArray.Num());

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->bValid) continue;

		if (CrowdPawnData->TeamName == InCrowdTeamData->Vertex)
		{
			CurrTeamCrowdPawnDataArray.Add(CrowdPawnData);

			OldCrowdPawnGroupIndexArray.Add(CrowdPawnData->GroupIndex);
		}
	}
	TArray<int32> NewCrowdPawnGroupIndexArray;

	NewCrowdPawnGroupIndexArray.Init(-1, CurrTeamCrowdPawnDataArray.Num());

	switch (TacticActionComplexArray[InCrowdTeamData->NextTacticActionComplexIndex]->GroupCompositionMode)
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
				int32 NewPawnNum = GroupTacticActionArray[i].GroupPercentageOfTeam / (100.0f / CurrTeamCrowdPawnDataArray.Num());

				for (int32 j = 0; j < CurrTeamCrowdPawnDataArray.Num(); j++)
				{
					if (NewPawnNum == 0) break;

					NewCrowdPawnGroupIndexArray[j] = i;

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
					int32 NewPawnNum = PreviousGroupPercentage.FromPreviousGroupPawnPercentage / (100.0f / OldCrowdPawnGroupIndexArray.Find(PreviousGroupPercentage.PreviousGroupIndex));

					for (int32 j = 0; j < OldCrowdPawnGroupIndexArray.Num(); j++)
					{
						if (NewPawnNum == 0) break;

						if (OldCrowdPawnGroupIndexArray[j] == PreviousGroupPercentage.PreviousGroupIndex)
						{
							NewCrowdPawnGroupIndexArray[j] = i;
	
							NewPawnNum--;
						}
					}
				}
			}
		}
		break;

		default: break;
	}
	for (int32 i = 0; i < CurrTeamCrowdPawnDataArray.Num(); i++)
	{
		CurrTeamCrowdPawnDataArray[i]->GroupIndex = NewCrowdPawnGroupIndexArray[i];
	}
}
// Tactics // End
