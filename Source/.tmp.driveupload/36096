// Scientific Ways

#include "AI/IDCrowdManager.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"
#include "Framework/Analyst.h"

//#include "Gameplay/Types_Gameplay.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"
#include "AI/Tactics/IDTactic.h"

#include "Interfaces/CenterActorInterface.h"

//#include "KismetTraceUtils.h"

FCrowdPawnData::FCrowdPawnData() : FCrowdPawnData(nullptr, FName()) {}

FCrowdPawnData::FCrowdPawnData(APawn* InPawn, FName InTeamName) : FVertexData(InPawn), TeamName(InTeamName)
{
	//bValid = true;

	NavAgentProperties = InPawn ? InPawn->GetNavAgentPropertiesRef() : FNavAgentProperties::DefaultProperties;
}

void FCrowdPawnAndAIGridPointLinkData::SetBattlefieldZoneType(UWorld* InWorld, EBattlefieldZoneType InBattlefieldZoneType)
{
	if (BattlefieldZoneType != InBattlefieldZoneType)
	{
		LastBattlefieldZoneTypeChangeTime = InWorld->GetTimeSeconds();

		BattlefieldZoneType = InBattlefieldZoneType;
	}
}

void FTacticTask::operator << (const FGroupTacticAction& InGroupTacticAction)
{
	GroupTacticActionType = InGroupTacticAction.GroupTacticActionType;

	ActionRequirementLevel = InGroupTacticAction.ActionRequirementLevel;

	bSuppressiveFire = InGroupTacticAction.bSuppressiveFire;

	TargetCenterType = InGroupTacticAction.TargetCenterType;

	MinExecutionTime = InGroupTacticAction.MinExecutionTime;

	DesiredRadius = InGroupTacticAction.DesiredRadius;

	RequiredRadius = InGroupTacticAction.RequiredRadius;

	if ((GroupTacticActionType == EGroupTacticActionType::StayInRadius || GroupTacticActionType == EGroupTacticActionType::Relocation)
	&& (InGroupTacticAction.TargetCenterType == ETargetCenterType::AIGridPoint || InGroupTacticAction.TargetCenterType == ETargetCenterType::CenterActor))
	{
		UIDCrowdManager* CrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(Executor));

		const FCrowdPawnData* ExecutorPawnData = CrowdManager->GetCrowdPawnData(Executor);

		TArray<FTacticProcessAndCrowdPawnLinkData*> TacticProcessAndCrowdPawnLinkDataArray = CrowdManager->GetTacticProcessAndCrowdPawnLinks();

		AIDTactic* ExecutorTactic = nullptr;

		int32 ExecutorGroupIndex = INDEX_NONE;

		for (const FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (TacticProcessAndCrowdPawnLinkData->SecondVertex == ExecutorPawnData)
			{
				ExecutorTactic = TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex;

				ExecutorGroupIndex = TacticProcessAndCrowdPawnLinkData->GroupIndex;
			}
		}
		float CurrSquaredDestance = NULL;

		FVector ContextLocation(0);

		switch (InGroupTacticAction.DistanceFilter.ContextType)
		{
			case EContextType::CurrentFollower:
			{
				ContextLocation = Executor->GetActorLocation();
			}
			break;

			case EContextType::CurrentGroup:
			{
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName, ExecutorTactic, ExecutorGroupIndex);
			}
			break;

			case EContextType::OtherGroup:
			{
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName, ExecutorTactic, InGroupTacticAction.DistanceFilter.OtherGroupIndex);
			}
			break;

			case EContextType::CurrentGroupTeam:
			{
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName);
			}
			break;

			case EContextType::EnemyTeam:
			{
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorTactic->GetRelevantEnemyTeamName(ExecutorPawnData->TeamName));
			}
			break;

			default: break;
		}

		float MinSquaredDistance = MAX_FLT;

		float MaxSquaredDistance = 0.0f;

		FVector ExecutorLocation = Executor->GetActorLocation();

		switch (InGroupTacticAction.TargetCenterType)
		{
			case ETargetCenterType::AIGridPoint:
			{
				const TArray<FCrowdPawnAndAIGridPointLinkData*>* CrowdPawnAndAIGridPointLinkDataArray = CrowdManager->TryGetCrowdPawnAndAIGridPointLinks();

				if (!CrowdPawnAndAIGridPointLinkDataArray) return;

				for (const FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : *CrowdPawnAndAIGridPointLinkDataArray)
				{
					if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != Executor) continue;

					if (!CrowdPawnAndAIGridPointLinkData->PathFindingResult.IsSuccessful()) continue;

					if (InGroupTacticAction.AIGridPointFilter.bOnlyCoveredAIGridPoint && !CrowdPawnAndAIGridPointLinkData->bCoveredFor) continue;

					if (InGroupTacticAction.AIGridPointFilter.bOnlyUnoveredAIGridPoint && CrowdPawnAndAIGridPointLinkData->bCoveredFor) continue;

					if (InGroupTacticAction.AIGridPointFilter.UnallowableEnemyBattlefieldZoneTypeArray.Contains(CrowdPawnAndAIGridPointLinkData->BattlefieldZoneType)) continue;

					CurrSquaredDestance = (ContextLocation - CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared();

					switch (InGroupTacticAction.DistanceFilter.DistanceFilterType)
					{
						case EDistanceFilterType::Min:
						{
							if (CurrSquaredDestance < MinSquaredDistance && CurrSquaredDestance > FMath::Square(InGroupTacticAction.DistanceFilter.MinDistance))
							{
								MinSquaredDistance = CurrSquaredDestance;

								TargetCenterLocation = CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex;
							}
						}
						break;

						case EDistanceFilterType::Max:
						{
							if (CurrSquaredDestance > MaxSquaredDistance && CurrSquaredDestance < FMath::Square(InGroupTacticAction.DistanceFilter.MaxDistance))
							{
								MaxSquaredDistance = CurrSquaredDestance;

								TargetCenterLocation = CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex;
							}
						}
						break;

						default: break;
					}
				}
			}
			break;

			case ETargetCenterType::CenterActor:
			{
				TArray<AActor*> CenterActorArray;

				UGameplayStatics::GetAllActorsWithInterface(Executor, UCenterActorInterface::StaticClass(), CenterActorArray);

				FVector CenterActorLocation(0);

				if (InGroupTacticAction.CenterActorFilter.bMinimalFilling)
				{
					switch (InGroupTacticAction.DistanceFilter.DistanceFilterType)
					{
						case EDistanceFilterType::Min:
						{
							Algo::Sort(CenterActorArray, [&ContextLocation](AActor* InFirstActor, AActor* InSecondActor)
							{
								ICenterActorInterface* FirstCenterActorInterface = Cast<ICenterActorInterface>(InFirstActor);

								ICenterActorInterface* SecondCenterActorInterface = Cast<ICenterActorInterface>(InSecondActor);

								return (FirstCenterActorInterface->GetSurroundingPawns().Num() < SecondCenterActorInterface->GetSurroundingPawns().Num())
								|| ((FirstCenterActorInterface->GetSurroundingPawns().Num() == SecondCenterActorInterface->GetSurroundingPawns().Num())
								&& (InFirstActor->GetActorLocation() - ContextLocation).SizeSquared() < (InSecondActor->GetActorLocation() - ContextLocation).SizeSquared());
							});
						}
						break;

						case EDistanceFilterType::Max:
						{
							Algo::Sort(CenterActorArray, [&ContextLocation](AActor* InFirstActor, AActor* InSecondActor)
							{
								ICenterActorInterface* FirstCenterActorInterface = Cast<ICenterActorInterface>(InFirstActor);

								ICenterActorInterface* SecondCenterActorInterface = Cast<ICenterActorInterface>(InSecondActor);

								return (FirstCenterActorInterface->GetSurroundingPawns().Num() < SecondCenterActorInterface->GetSurroundingPawns().Num())
								|| ((FirstCenterActorInterface->GetSurroundingPawns().Num() == SecondCenterActorInterface->GetSurroundingPawns().Num())
								&& (InFirstActor->GetActorLocation() - ContextLocation).SizeSquared() > (InSecondActor->GetActorLocation() - ContextLocation).SizeSquared());
							});
						}
						break;

						default: break;
					}
				}
				else
				{
					switch (InGroupTacticAction.DistanceFilter.DistanceFilterType)
					{
						case EDistanceFilterType::Min:
						{
							Algo::Sort(CenterActorArray, [&ExecutorLocation](AActor* InFirstActor, AActor* InSecondActor)
							{
								return (InFirstActor->GetActorLocation() - ExecutorLocation).SizeSquared() < (InSecondActor->GetActorLocation() - ExecutorLocation).SizeSquared();
							});
						}
						break;

						case EDistanceFilterType::Max:
						{
							Algo::Sort(CenterActorArray, [&ExecutorLocation](AActor* InFirstActor, AActor* InSecondActor)
							{
								return (InFirstActor->GetActorLocation() - ExecutorLocation).SizeSquared() > (InSecondActor->GetActorLocation() - ExecutorLocation).SizeSquared();
							});
						}
						break;

						default: break;
					}
				}
				ICenterActorInterface* CenterActorInterface = nullptr;

				for (AActor* CurrCenterActor : CenterActorArray)
				{
					CenterActorInterface = Cast<ICenterActorInterface>(CurrCenterActor);

					if (!CenterActorInterface->IsFull())
					{
						switch (InGroupTacticAction.DistanceFilter.DistanceFilterType)
						{
							case EDistanceFilterType::Min:
							{
								if ((CurrCenterActor->GetActorLocation() - ContextLocation).SizeSquared() > InGroupTacticAction.DistanceFilter.MinDistance)
								{
									CenterActor = CurrCenterActor;

									TargetCenterLocation = CenterActor->GetActorLocation();
								}
							}
							break;

							case EDistanceFilterType::Max:
							{
								if ((CurrCenterActor->GetActorLocation() - ContextLocation).SizeSquared() < InGroupTacticAction.DistanceFilter.MaxDistance)
								{
									CenterActor = CurrCenterActor;

									TargetCenterLocation = CenterActor->GetActorLocation();
								}
							}
							break;

							default: break;
						}
					}
					if (CenterActor) break;
				}
				DesiredRadius = CenterActorInterface->GetDesiredRadius();

				RequiredRadius = CenterActorInterface->GetRequiredRadius();
			}
		}
	}
	else
	{
		//InGroupTacticAction.TargetCenterType == ETargetCenterType::AIGridPoint

		if 
		((InGroupTacticAction.GroupTacticActionType == EGroupTacticActionType::StayInRadius
		|| InGroupTacticAction.GroupTacticActionType == EGroupTacticActionType::Relocation)
		&& InGroupTacticAction.TargetCenterType == ETargetCenterType::FollowerExecutionStartLocation)
		{
			TargetCenterLocation = Executor->GetActorLocation();
		}
	}
}

bool FTacticTask::IsInfinite()
{
	switch (GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehavior: return true; break;

		case EGroupTacticActionType::StayInRadius: return true; break;

		case EGroupTacticActionType::Relocation: return false; break;

		default: break;
	}
	return true;
}

bool FTacticTask::CanBeCompletedNow()
{
	switch (GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehavior:
		{
			return Executor->GetWorld()->GetTimeSeconds() - ExecutionStartTime > MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::StayInRadius:
		{
			return Executor->GetWorld()->GetTimeSeconds() - ExecutionStartTime > MinExecutionTime;
		}
		break;

		case EGroupTacticActionType::Relocation:
		{
			return IsCompleted();
		}
		default: break;
	}
	return true;
}

bool FTacticTask::IsCompleted()
{
	switch (GroupTacticActionType)
	{
		case EGroupTacticActionType::DefaultBehavior: return false; break;

		case EGroupTacticActionType::StayInRadius: return false; break;

		case EGroupTacticActionType::Relocation:
		{
			if (TargetCenterType == ETargetCenterType::AIGridPoint || TargetCenterType == ETargetCenterType::FollowerExecutionStartLocation)
			{
				return (Executor->GetActorLocation() - TargetCenterLocation).SizeSquared() < FMath::Square(RequiredRadius);
			}
			else if (TargetCenterType == ETargetCenterType::CenterActor)
			{
				return (Executor->GetActorLocation() - CenterActor->GetActorLocation()).SizeSquared() < FMath::Square(RequiredRadius);
			}
		}
		default: break;
	}
	return true;
}

int32 FTacticProcessData::AddTacticStepIndex(int32 InNumber/* = 1*/)
{
	int32 TacticStepsNum = Vertex->GetTacticStepsNum();

	if (InNumber > 0)
	{
		LoopIndex += InNumber / TacticStepsNum;
	}
	int32 NewIndex = TacticStepIndex + InNumber % TacticStepsNum;

	if (NewIndex < 0)
	{
		NewIndex = TacticStepsNum - NewIndex;
	}
	else if (TacticStepsNum < NewIndex)
	{
		NewIndex = NewIndex - TacticStepsNum;
	}
	return TacticStepIndex = NewIndex;
}

// Base
UIDCrowdManager::UIDCrowdManager()
{
	// Base
	Settings = Cast<AIDCrowdManagerSettings>(AIDCrowdManagerSettings::StaticClass()->GetDefaultObject());
	// ~Base

	// Debug
	LastDrawAIGridDebugTime = 0.0f;

	DebugContextPawn = nullptr;
	// ~Debug
	
	// CrowdTeam
	CrowdTeamDataArray.Reserve(3);

	AsyncCrowdTeamDataArray.Reserve(3);

	//bNeedRecordCrowdTeamDataArrayEditActions = false;
	// ~CrowdTeam

	// CrowdPawn
	CrowdPawnDataArray.Reserve(100);

	LastCrowdPawnsValidationTime = FMath::RandRange(0.0f, 10.0f);
	// ~CrowdPawn

	// AIGrid
	NewAIGridPointArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	AIGridPointDataArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	LastNewAIGridCenterUpdateTime = FMath::RandRange(0.0f, 10.0f);

	LastAIGridRegenerationTime = FMath::RandRange(0.0f, 10.0f);

	NewAIGridCenter = FVector::ZeroVector;

	AIGridCenter = FVector::ZeroVector;

	CurrAIGridTraceIndex = 0;
	// ~AIGrid

	// CrowdTeam + AIGrid
	//CrowdTeamAndAIGridPointLinkDataArray.Reserve(3 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);
	// ~CrowdTeam + AIGrid

	// CrowdPawn + AIGrid
	CrowdPawnAndAIGridPointLinkDataArray.Reserve(100 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	LastCrowdPawnAndAIGridPointLinkDataUpdateTime = FMath::RandRange(0.0f, 10.0f);

	NavPathQueryDelegate = FNavPathQueryDelegate::CreateLambda([this](int32 InQueryID, ENavigationQueryResult::Type InNavigationQueryResult, const FNavPathSharedPtr& InPath)
	{
		RecordCrowdPawnAndAIGridPointLinkDataPathFindingResult(InQueryID, InNavigationQueryResult, InPath);
	});
	// ~CrowdPawn + AIGrid

	// Tactics
	LastChangeTacticsForCrowdPawnsTime = FMath::RandRange(0.0f, 10.0f);

	LastTryGenerateTacticTaskTime = FMath::RandRange(0.0f, 10.0f);
	// ~Tactics

	// CrowdPawn + CrowdPawn
	//CrowdPawnAndCrowdPawnLinkDataArray.Reserve(10000);

	//LastCrowdPawnAndCrowdPawnLinkDataUpdateTime = 0.0f;
	// ~CrowdPawn + CrowdPawn
}

void UIDCrowdManager::SetSettings(AIDCrowdManagerSettings* InSettings)
{
	check(InSettings);

	Settings = InSettings;
}

void UIDCrowdManager::OnNavDataRegistered(ANavigationData& InNavData) // UCrowdManagerBase
{
	Super::OnNavDataRegistered(InNavData);

	// Base
	NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());

	check(NavSystem);

	//IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	//check(IDGameMode);

	//Analyst = IDGameMode->GetAnalyst();

	//check(Analyst);
	// Base
}

void UIDCrowdManager::Tick(float InDeltaSeconds)
{
	Super::Tick(InDeltaSeconds);

	TryDrawAIGridDebug();

	TryAddPendingCrowdPawns();

	TryRemovePendingCrowdPawns();

#if WITH_RECAST
	if (DetourCrowd && !CrowdPawnDataArray.IsEmpty())
	{
		int32 NumActive = DetourCrowd->cacheActiveAgents();

		if (NumActive > 0)
		{
			TryUpdateCrowdPawnData();

			TryUpdateNewAIGridCenter();

			TryRegenerateAIGrid();

			//TryUpdateCrowdTeamAndAIGridPointLinkData();

			TryUpdateCrowdPawnAndAIGridPointLinkData();

			TryChangeTacticsForCrowdPawns();

			TryGenerateTacticTasks();
		}
	}
#endif // WITH_RECAST
}
// ~Base

// Graph structure common
template<typename LinkDataType, typename FirstVertexType, typename SecondVertexType>
LinkDataType* UIDCrowdManager::MakeLink(FirstVertexType* InFirstVertex, SecondVertexType* InSecondVertex)
{
	return new LinkDataType(InFirstVertex, InSecondVertex);
}

template<typename FirstVertexType, typename LinkDataArrayType>
bool UIDCrowdManager::DeleteLinksByFirstVertex(FirstVertexType* InVertex, TArray<LinkDataArrayType>& InLinkDataArray, TFunction<void(int32)> InBeforeDeleteLinkExecution/* = TFunction(nullptr)*/)
{
	bool bRemovedSomething = false;

	for (int32 i = 0; i < InLinkDataArray.Num(); i++)
	{
		if (InLinkDataArray[i]->FirstVertex == InVertex)
		{
			if (InBeforeDeleteLinkExecution)
			{
				InBeforeDeleteLinkExecution(i);
			}
			delete InLinkDataArray[i];

			InLinkDataArray[i] = nullptr;

			InLinkDataArray.RemoveAtSwap(i);

			i--;

			bRemovedSomething = true;
		}
	}
	return bRemovedSomething;
}

template<typename SecondVertexType, typename LinkDataArrayType>
bool UIDCrowdManager::DeleteLinksBySecondVertex(SecondVertexType* InVertex, TArray<LinkDataArrayType>& InLinkDataArray, TFunction<void(int32)> InBeforeDeleteLinkExecution/* = TFunction(nullptr)*/)
{
	bool bRemovedSomething = false;

	for (int32 i = 0; i < InLinkDataArray.Num(); i++)
	{
		check(InLinkDataArray[i]); // LinkDataArray mustn't contain nullptr

		if (InLinkDataArray[i]->SecondVertex == InVertex)
		{
			if (InBeforeDeleteLinkExecution)
			{
				InBeforeDeleteLinkExecution(i);
			}
			delete InLinkDataArray[i];

			InLinkDataArray[i] = nullptr;

			InLinkDataArray.RemoveAtSwap(i);

			i--;

			bRemovedSomething = true;
		}
	}
	return bRemovedSomething;
}

template<typename FirstVertexType, typename LinkDataArrayType>
bool UIDCrowdManager::FindLinksByFirstVertex(const FirstVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray)
{
	OutFoundLinkDataArray.Reset();

	bool bFoundSomething = false;

	for (LinkDataArrayType* LinkData : InLinkDataArray)
	{
		if (LinkData->FirstVertex == InVertex)
		{
			OutFoundLinkDataArray.Add(LinkData);

			bFoundSomething = true;
		}
	}
	return bFoundSomething;
}

template<typename SecondVertexType, typename LinkDataArrayType>
bool UIDCrowdManager::FindLinksBySecondVertex(const SecondVertexType* InVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray)
{
	OutFoundLinkDataArray.Reset();

	bool bFoundSomething = false;

	for (LinkDataArrayType* LinkData : InLinkDataArray)
	{
		if (LinkData->SecondVertex == InVertex)
		{
			OutFoundLinkDataArray.Add(LinkData);

			bFoundSomething = true;
		}
	}
	return bFoundSomething;
}

template<typename FirstVertexType, typename SecondVertexType, typename LinkDataArrayType>
bool UIDCrowdManager::FindLinks(const FirstVertexType* InFirstVertex, const SecondVertexType* InSecondVertex, const TArray<LinkDataArrayType>& InLinkDataArray, TArray<LinkDataArrayType>& OutFoundLinkDataArray)
{
	OutFoundLinkDataArray.Reset();
	bool bFoundSomething = false;

	for (LinkDataArrayType* LinkData : InLinkDataArray)
	{
		if (LinkData->FirstVertex == InFirstVertex && LinkData->SecondVertex == InSecondVertex)
		{
			OutFoundLinkDataArray.Add(LinkData);
			bFoundSomething = true;
		}
	}
	return bFoundSomething;
}
// ~Graph structure common

// Debug
void UIDCrowdManager::TryDrawAIGridDebug()
{
	UWorld* World = GetWorld();

	if (World->GetTimeSeconds() - Settings->AIGridDebugSettings.DrawDebugLifeTime < LastDrawAIGridDebugTime) return;

	LastDrawAIGridDebugTime = World->GetTimeSeconds();

	if (Settings->AIGridDebugSettings.bDrawPenetratingTracesVolume)
	{
		FVector Start = AIGridCenter + FVector(Settings->AIGridParams.HalfSize, -Settings->AIGridParams.HalfSize, Settings->AIGridParams.PenetratingTraceLength / 2);

		FVector End = Start + FVector(0.f, 0.f, -Settings->AIGridParams.PenetratingTraceLength);

		float Width = Settings->AIGridParams.HalfSize * 2;

		float Height = Settings->AIGridParams.PenetratingTraceLength;

		DrawDebugLine(World, Start, End, FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, Start, Start + FVector(0, Width, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, End, End + FVector(0, Width, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, Start + FVector(0, Width, 0), Start + FVector(0, Width, -Height), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);

		DrawDebugLine(World, Start, Start + FVector(-Width, 0, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, End, End + FVector(-Width, 0, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, Start + FVector(0, Width, 0), Start + FVector(-Width, Width, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, End + FVector(0, Width, 0), End + FVector(-Width, Width, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);

		DrawDebugLine(World, Start + FVector(-Width, 0, 0), Start + FVector(-Width, 0, -Height), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, Start + FVector(-Width, 0, 0), Start + FVector(-Width, Width, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, End + FVector(-Width, 0, 0), End + FVector(-Width, Width, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
		DrawDebugLine(World, Start + FVector(-Width, Width, 0), End + FVector(-Width, Width, 0), FColor::Red, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 50.f);
	}

	FVector AIGridPointExtent = FVector(30.0f, 30.0f, 5.0f);

	switch (Settings->AIGridDebugSettings.AIGridDebugType)
	{
		case EAIGridDebugType::ShowPureGrid:
		{
			if (GEngine) GEngine->AddOnScreenDebugMessage(0, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.ShowPureGridColor, TEXT("AIGridPoint"));

			if (AIGridPointDataArrayMutex.IsReadingAllowed())
			{
				for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
				{
					DrawDebugBox(World, AIGridPointData->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.ShowPureGridColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
				}
			}
		}
		break;

		case EAIGridDebugType::ShowCoverage:
		{
			if (!DebugContextPawn) return;

			DrawDebugString(GetWorld(), DebugContextPawn->GetActorLocation() + FVector(0.0f, 0.0f, 130.0f), TEXT("Debug Context Pawn"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 2.0f);

			if (Settings->AIGridDebugSettings.CoverageRelationType == ECoverageRelationType::ForContextPawn)
			{
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(0, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.CoveredAIGridPointColor, TEXT("Covered AIGridPoint for ContextPawn"));
					GEngine->AddOnScreenDebugMessage(1, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.UncoveredAIGridPointColor, TEXT("Uncovered AIGridPoint for ContextPawn"));
				}
				if (CrowdPawnAndAIGridPointLinkDataArrayMutex.IsReadingAllowed())
				{
					for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
					{
						if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex == DebugContextPawn)
						{
							if (CrowdPawnAndAIGridPointLinkData->bCoveredFor)
							{
								DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.CoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
							}
							else
							{
								DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.UncoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
							}
						}
					}
				}
			}
			else if (Settings->AIGridDebugSettings.CoverageRelationType == ECoverageRelationType::FromContextPawn)
			{
				if (CrowdPawnAndAIGridPointLinkDataArrayMutex.IsReadingAllowed())
				{
					for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
					{
						if (GEngine)
						{
							GEngine->AddOnScreenDebugMessage(0, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.CoveredAIGridPointColor, TEXT("Covered AIGridPoint from ContextPawn"));
							GEngine->AddOnScreenDebugMessage(1, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.UncoveredAIGridPointColor, TEXT("Uncovered AIGridPoint from ContextPawn"));
						}
						if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex == DebugContextPawn)
						{
							if (CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
							{
								DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.CoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
							}
							else
							{
								DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.UncoveredAIGridPointColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
							}
						}
					}
				}
			}
		}
		break;

		case EAIGridDebugType::ShowBattlefieldZones:
		{
			if (!DebugContextPawn) return;

			DrawDebugString(GetWorld(), DebugContextPawn->GetActorLocation() + FVector(0.0f, 0.0f, 130.0f), TEXT("Debug Context Pawn"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 2.0f);

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(0, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.TeamZoneColor, TEXT("TeamZone's AIGridPoint"));
				GEngine->AddOnScreenDebugMessage(1, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.FrontZoneColor, TEXT("FrontZone's AIGridPoint"));
				GEngine->AddOnScreenDebugMessage(2, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.RearZoneColor, TEXT("RearZone's AIGridPoint"));
				GEngine->AddOnScreenDebugMessage(3, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.FlankZoneColor, TEXT("FlankZone's AIGridPoint"));
			}
			if (CrowdPawnAndAIGridPointLinkDataArrayMutex.IsReadingAllowed())
			{
				for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
				{
					if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != DebugContextPawn) continue;

					switch (CrowdPawnAndAIGridPointLinkData->BattlefieldZoneType)
					{
					case EBattlefieldZoneType::TeamZone:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.TeamZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					case EBattlefieldZoneType::Front:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.FrontZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					case EBattlefieldZoneType::Rear:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.RearZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					case EBattlefieldZoneType::Flank:
					{
						DrawDebugBox(World, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.FlankZoneColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
					}
					break;

					default: break;
					}
				}
			}
		}
		break;

		default: break;
	}
	if (Settings->AIGridDebugSettings.bDrawTakenAIGridPointMarks && Settings->AIGridDebugSettings.AIGridDebugType != EAIGridDebugType::DoNotShow)
	{
		GEngine->AddOnScreenDebugMessage(10, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.TakenAIGridPointsMarkColor, TEXT("Taken AIGridPoint"));

		if (AIGridPointDataArrayMutex.IsReadingAllowed())
		{
			for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
			{
				if (AIGridPointData->HolderPawn)
				{
					DrawDebugBox(World, AIGridPointData->Vertex, AIGridPointExtent * 0.7f, Settings->AIGridDebugSettings.TakenAIGridPointsMarkColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
				}
			}
		}
	}
	if (Settings->bDrawDebugTacticLabels)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			DrawDebugString(World, TacticProcessAndCrowdPawnLinkData->SecondVertex->Location + FVector(0.0f, 0.0f, 130.0f), TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex->GetActorNameOrLabel(), 0, Settings->DebugTacticLabelColor, Settings->AIGridDebugSettings.DrawDebugLifeTime, true, 1.0f);
		}
	}
}
// ~Debug

TArray<FName> UIDCrowdManager::GetCrowdTeamNames() const
{
	TArray<FName> OutCrowdTeamNameArray;

	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		OutCrowdTeamNameArray.Add(CrowdTeamData->Vertex);
	}
	return OutCrowdTeamNameArray;
}

// CrowdTeam
FName UIDCrowdManager::GetNearestEnemyTeamName(FVector InContextLocation, TArray<FName> InIgnoringTeamNameArray)
{
	FName OutRelevantTeamName = FDefaultTeamNames::None;

	FVector EnemyTeamCenterLocation;

	float MinSquaredDistance = MAX_FLT;

	float CurrSquaredDistance = NULL;

	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		if (InIgnoringTeamNameArray.Contains(CrowdTeamData->Vertex)) continue;

		EnemyTeamCenterLocation = GetCrowdPawnMeetingCenter(CrowdTeamData->Vertex);

		CurrSquaredDistance = (EnemyTeamCenterLocation - InContextLocation).SizeSquared();

		if (CurrSquaredDistance < MinSquaredDistance)
		{
			MinSquaredDistance = CurrSquaredDistance;

			OutRelevantTeamName = CrowdTeamData->Vertex;
		}
	}
	return OutRelevantTeamName;
}

const FCrowdTeamData* UIDCrowdManager::GetCrowdTeamData(FName InTeamName)
{
	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		if (CrowdTeamData->Vertex == InTeamName)
		{
			return CrowdTeamData;
		}
	}
	return nullptr;
}

// CrowdPawn
void UIDCrowdManager::RequestAddCrowdPawn(APawn* InPawn)
{
	if (InPawn) PendingToAddCrowdPawnArray.AddUnique(InPawn);
}

void UIDCrowdManager::RequestRemoveCrowdPawn(APawn* InPawn)
{
	if (InPawn) PendingToRemoveCrowdPawnArray.AddUnique(InPawn);
}

const FCrowdPawnData* UIDCrowdManager::GetCrowdPawnData(const APawn* InPawn)
{
	return GetEditableCrowdPawnData(InPawn);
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

FVector UIDCrowdManager::GetCrowdPawnMeetingCenter(FName InTeamName/* = FName(TEXT("All Crowd Teams"))*/, AIDTactic* InTactic/* = nullptr*/, int32 InGroupIndex/* = -1*/)
{
	bool bAllCrowdTeams = InTeamName == FName(TEXT("All Crowd Teams"));

	FVector SumVector = FVector::ZeroVector;

	int32 PawnCount = 0;

	if (InTactic || InGroupIndex != -1)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			//if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->bValid) continue;

			if (!bAllCrowdTeams && TacticProcessAndCrowdPawnLinkData->SecondVertex->TeamName != InTeamName) continue;

			if (InTactic && TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex != InTactic) continue;

			if (InGroupIndex != -1 && TacticProcessAndCrowdPawnLinkData->GroupIndex == InGroupIndex) continue;

			SumVector += TacticProcessAndCrowdPawnLinkData->SecondVertex->Location;

			PawnCount++;
		}
	}
	else
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			//if (!CrowdPawnData->bValid) continue;

			if (!bAllCrowdTeams && CrowdPawnData->TeamName != InTeamName) continue;

			SumVector += CrowdPawnData->Location;

			PawnCount++;
		}
	}
	return SumVector / PawnCount;
}

void UIDCrowdManager::GetCrowdPawns(TArray<APawn*>& OutCrowdPawnArray, FName InTeamName/* = FName(TEXT("All Crowd Teams"))*/, AIDTactic* InTactic/* = nullptr*/, int32 InGroupIndex/* = -1*/)
{
	OutCrowdPawnArray.Reset();

	bool bAllCrowdTeams = InTeamName == FName(TEXT("All Crowd Teams"));

	if (InTactic || InGroupIndex != -1)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex || TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex->IsPendingKillPending()) continue;

			//if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->bValid) continue;

			if (!bAllCrowdTeams && TacticProcessAndCrowdPawnLinkData->SecondVertex->TeamName != InTeamName) continue;

			if (InTactic && TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex != InTactic) continue;

			if (InGroupIndex != -1 && TacticProcessAndCrowdPawnLinkData->GroupIndex == InGroupIndex) continue;

			OutCrowdPawnArray.Add(TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex);
		}
	}
	else
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (!CrowdPawnData->Vertex || CrowdPawnData->Vertex->IsPendingKillPending()) continue;

			if (!bAllCrowdTeams && CrowdPawnData->TeamName != InTeamName) continue;

			OutCrowdPawnArray.Add(CrowdPawnData->Vertex);
		}
	}
}

FName UIDCrowdManager::GetCrowdPawnTeamName(APawn* InPawn)
{
	if (InPawn && !InPawn->IsPendingKillPending())
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (CrowdPawnData->Vertex == InPawn)
			{
				return CrowdPawnData->TeamName;
			}
		}
	}
	return NAME_None;
}

double UIDCrowdManager::GetCrowdPawnAdditionTime(APawn* InPawn)
{
	if (InPawn && !InPawn->IsPendingKillPending())
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (CrowdPawnData->Vertex == InPawn)
			{
				return CrowdPawnData->AdditionTime;
			}
		}
	}
	return MAX_dbl;
}

void UIDCrowdManager::TryAddPendingCrowdPawns()
{
	if (PendingToAddCrowdPawnArray.IsEmpty()) return;

	if (CrowdPawnDataArrayMutex.IsLocked() || !AIGridPointDataArrayMutex.IsReadingAllowed() || CrowdPawnAndAIGridPointLinkDataArrayMutex.IsLocked()) return;

	CrowdPawnDataArrayMutex.Lock();

	AIGridPointDataArrayMutex.LockForReadOnly();

	CrowdPawnAndAIGridPointLinkDataArrayMutex.Lock();

	int32 PendingToAddCrowdPawnsNum = PendingToAddCrowdPawnArray.Num();

	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [this, PendingToAddCrowdPawnsNum]()
	{
		for (int32 i = 0; i < PendingToAddCrowdPawnsNum; i++)
		{
			if (TScriptInterface<ITeamInterface> TeamInterface = PendingToAddCrowdPawnArray[i])
			{
				FName TeamName = TeamInterface->GetTeamName();

				if (TeamName == FDefaultTeamNames::Spectators) return;

				for (const FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
				{
					if (CrowdPawnData->Vertex == PendingToAddCrowdPawnArray[i]) return;
				}
				FCrowdPawnData* NewCrowdPawnData = new FCrowdPawnData(PendingToAddCrowdPawnArray[i], TeamName);

				FCrowdTeamData* AccordingCrowdTeamData = nullptr;

				for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
				{
					if (CrowdTeamData->Vertex == TeamName)
					{
						AccordingCrowdTeamData = CrowdTeamData;

						break;
					}
				}
				if (!AccordingCrowdTeamData)
				{
					AccordingCrowdTeamData = new FCrowdTeamData(TeamName);

					CrowdTeamDataArray.Add(AccordingCrowdTeamData);

					for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
					{
						CrowdTeamAndCrowdPawnLinkDataArray.Add(MakeLink<FCrowdTeamAndCrowdPawnLinkData, FCrowdTeamData, FCrowdPawnData>(AccordingCrowdTeamData, CrowdPawnData));
					}
				}
				/*for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
				{
					CrowdPawnAndCrowdPawnLinkDataArray.Add(MakeLink<FCrowdPawnAndCrowdPawnLinkData, FCrowdPawnData, FCrowdPawnData>(CrowdPawnData, NewCrowdPawnData));
				}*/
				CrowdPawnDataArray.Add(NewCrowdPawnData);

				NewCrowdPawnData->AdditionTime = GetWorld()->GetTimeSeconds();

				for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
				{
					CrowdPawnAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>(NewCrowdPawnData, AIGridPointData));
				}
				for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
				{
					CrowdTeamAndCrowdPawnLinkDataArray.Add(MakeLink<FCrowdTeamAndCrowdPawnLinkData, FCrowdTeamData, FCrowdPawnData>(CrowdTeamData, NewCrowdPawnData));
				}
			}
		}
		CrowdPawnDataArrayMutex.TryUnlock();

		AIGridPointDataArrayMutex.TryUnlock();

		CrowdPawnAndAIGridPointLinkDataArrayMutex.TryUnlock();

		AsyncTask(ENamedThreads::GameThread, [this, PendingToAddCrowdPawnsNum]()
		{
			PendingToAddCrowdPawnArray.RemoveAt(0, PendingToAddCrowdPawnsNum);
		});
	});
}

void UIDCrowdManager::TryRemovePendingCrowdPawns()
{
	if (PendingToRemoveCrowdPawnArray.IsEmpty()) return;

	if (CrowdPawnDataArrayMutex.IsLocked() || !AIGridPointDataArrayMutex.IsReadingAllowed() || CrowdPawnAndAIGridPointLinkDataArrayMutex.IsLocked()) return;

	CrowdPawnDataArrayMutex.Lock();

	AIGridPointDataArrayMutex.LockForReadOnly();

	CrowdPawnAndAIGridPointLinkDataArrayMutex.Lock();

	int32 PendingToRemoveCrowdPawnsNum = PendingToRemoveCrowdPawnArray.Num();

	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [this, PendingToRemoveCrowdPawnsNum]()
	{
		for (int32 i = 0; i < PendingToRemoveCrowdPawnsNum; i++)
		{
			RemoveCrowdPawnData(GetEditableCrowdPawnData(PendingToRemoveCrowdPawnArray[i]));
		}
		CrowdPawnDataArrayMutex.TryUnlock();

		AIGridPointDataArrayMutex.TryUnlock();

		CrowdPawnAndAIGridPointLinkDataArrayMutex.TryUnlock();

		AsyncTask(ENamedThreads::GameThread, [this, PendingToRemoveCrowdPawnsNum]()
		{
			PendingToRemoveCrowdPawnArray.RemoveAt(0, PendingToRemoveCrowdPawnsNum);
		});
	});
}

bool UIDCrowdManager::RemoveCrowdPawnData(FCrowdPawnData* InCrowdPawnData)
{
	if (!InCrowdPawnData) return false;

	for (int32 i = 0; i < CrowdPawnDataArray.Num(); i++)
	{
		if (CrowdPawnDataArray[i] == InCrowdPawnData)
		{
			CrowdPawnDataArray.RemoveAtSwap(i);
		}
	}
	DeleteLinksByFirstVertex<FCrowdPawnData, FCrowdPawnAndAIGridPointLinkData*>(InCrowdPawnData, CrowdPawnAndAIGridPointLinkDataArray);

	DeleteLinksBySecondVertex<FCrowdPawnData, FCrowdTeamAndCrowdPawnLinkData*>(InCrowdPawnData, CrowdTeamAndCrowdPawnLinkDataArray);

	//DeleteLinksByFirstVertex<FCrowdPawnData, FCrowdPawnAndCrowdPawnLinkData*>(InCrowdPawnData, CrowdPawnAndCrowdPawnLinkDataArray);

	//DeleteLinksBySecondVertex<FCrowdPawnData, FCrowdPawnAndCrowdPawnLinkData*>(InCrowdPawnData, CrowdPawnAndCrowdPawnLinkDataArray);

	bool bNeedDeleteTeamData = true;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (CrowdPawnData->TeamName == InCrowdPawnData->TeamName)
		{
			bNeedDeleteTeamData = false;

			break;
		}
	}
	if (bNeedDeleteTeamData)
	{
		for (int32 i = 0; i < CrowdTeamDataArray.Num(); i++)
		{
			if (CrowdTeamDataArray[i]->Vertex == InCrowdPawnData->TeamName)
			{
				delete CrowdTeamDataArray[i];

				CrowdTeamDataArray[i] = nullptr;

				CrowdTeamDataArray.RemoveAtSwap(i);
			}
		}
	}
	for (int32 i = 0; i < TacticTaskArray.Num(); i++)
	{
		if (TacticTaskArray[i]->Executor == InCrowdPawnData->Vertex)
		{
			delete TacticTaskArray[i];

			TacticTaskArray[i] = nullptr;

			TacticTaskArray.RemoveAtSwap(i);
		}
	}
	DeleteLinksBySecondVertex<FCrowdPawnData, FTacticProcessAndCrowdPawnLinkData*>(InCrowdPawnData, TacticProcessAndCrowdPawnLinkDataArray);

	delete InCrowdPawnData;

	return true;
}

void UIDCrowdManager::TryUpdateCrowdPawnData()
{
	//TryValidateCrowdPawns();

	if (CrowdPawnDataArrayMutex.IsLocked()) return;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->Vertex || CrowdPawnData->Vertex->IsPendingKillPending())
		{
			RemoveCrowdPawnData(CrowdPawnData);
		}
		else
		{
			CrowdPawnData->Location = CrowdPawnData->Vertex->GetActorLocation();

			CrowdPawnData->ViewLocation = CrowdPawnData->Vertex->GetPawnViewLocation();

			if (CrowdPawnData->Vertex->GetController())
			{
				CrowdPawnData->ViewDirection = CrowdPawnData->Vertex->GetController()->GetControlRotation().Vector();
			}
		}
	}
}

FCrowdPawnData* UIDCrowdManager::GetEditableCrowdPawnData(const APawn* InPawn)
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
// ~CrowdPawn

// AIGrid
bool UIDCrowdManager::TryGetNearestAIGridPointOpenedFromPoint(const FVector InPoint, const APawn* InQuerierPawn, FVector& OutAIGridPoint, bool const bUntakenOnly)
{
	if (FAIGridPointData* OutAIGridPointData = TryGetNearestAIGridPointDataOpenedForPoint(InPoint, InQuerierPawn, bUntakenOnly))
	{
		OutAIGridPoint = OutAIGridPointData->Vertex;

		return true;
	}
	return false;
}

bool UIDCrowdManager::TryTakeNearestAIGridPointOpenedFromPoint(const FVector InPoint, APawn* InQuerierPawn, FVector& OutAIGridPoint)
{
	if (AIGridPointDataArrayMutex.IsLocked()) return false;

	TryFreeAIGridPoints(InQuerierPawn);

	if (FAIGridPointData* AIGridPointData = TryGetNearestAIGridPointDataOpenedForPoint(InPoint, InQuerierPawn))
	{
		AIGridPointData->HolderPawn = InQuerierPawn;

		OutAIGridPoint = AIGridPointData->Vertex;

		return true;
	}
	return false;
}

bool UIDCrowdManager::TryTakeNearestAIGridPointOpenedFromPointInRadius(const FVector InPoint, APawn* InQuerierPawn, const FVector InCenterLocation, const float InRadius, FVector& OutAIGridPoint)
{
	if (AIGridPointDataArrayMutex.IsLocked()) return false;

	TryFreeAIGridPoints(InQuerierPawn);

	if (FAIGridPointData* AIGridPointData = TryGetNearestAIGridPointDataOpenedForPointInRadius(InPoint, InQuerierPawn, InCenterLocation, InRadius))
	{
		AIGridPointData->HolderPawn = InQuerierPawn;

		OutAIGridPoint = AIGridPointData->Vertex;

		return true;
	}
	return false;
}

void UIDCrowdManager::TryUpdateNewAIGridCenter()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastNewAIGridCenterUpdateTime < Settings->NewAIGridCenterUpdateDeltaSeconds) return;

	LastNewAIGridCenterUpdateTime = WorldTime;

	NewAIGridCenter = GetCrowdPawnMeetingCenter();

	double ReminderByX = static_cast<int32>(NewAIGridCenter.X - AIGridCenter.X) % static_cast<int32>(Settings->AIGridParams.SpaceBetween);

	double ReminderByY = static_cast<int32>(NewAIGridCenter.Y - AIGridCenter.Y) % static_cast<int32>(Settings->AIGridParams.SpaceBetween);

	NewAIGridCenter.X = ReminderByX > 0 ? NewAIGridCenter.X - ReminderByX : NewAIGridCenter.X + ReminderByX;

	NewAIGridCenter.Y = ReminderByY > 0 ? NewAIGridCenter.Y - ReminderByY : NewAIGridCenter.Y + ReminderByY;
}

void UIDCrowdManager::TryRegenerateAIGrid()
{
	float WorldTimeSeconds = GetWorld()->GetTimeSeconds();

	if ((WorldTimeSeconds - LastAIGridRegenerationTime) < Settings->AIGridRegenerationMinDeltaSeconds) return;

	if ((NewAIGridCenter - AIGridCenter).SizeSquared() < FMath::Square(Settings->MinCenterDisplacementToAIGridRegeneration)) return;

	if (!CrowdPawnDataArrayMutex.IsReadingAllowed() || AIGridPointDataArrayMutex.IsLocked() || CrowdPawnAndAIGridPointLinkDataArrayMutex.IsLocked()) return;

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		AIGridPointData->bValid = false;
	}
	CrowdPawnDataArrayMutex.LockForReadOnly();

	AIGridPointDataArrayMutex.Lock();

	CrowdPawnAndAIGridPointLinkDataArrayMutex.Lock();

	AIGridCenter = NewAIGridCenter;

	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("AIGrid regeneration started"));

	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [this]()
	{
		UWorld* World = GetWorld();

		FVector FirstTraceStartLocation = AIGridCenter + FVector(Settings->AIGridParams.HalfSize, -Settings->AIGridParams.HalfSize, Settings->AIGridParams.PenetratingTraceLength / 2);

		FVector TraceStartLocation = FirstTraceStartLocation;

		FVector TraceEndLocation = FirstTraceStartLocation;

		TArray<FHitResult> HitResultArray;

		for (int32 x = 0; x < Settings->AIGridParams.GridSize; x++)
		{
			for (int32 y = 0; y < Settings->AIGridParams.GridSize; y++)
			{
				HitResultArray.Reset();

				TraceStartLocation.X = FirstTraceStartLocation.X - x * Settings->AIGridParams.SpaceBetween;

				TraceStartLocation.Y = FirstTraceStartLocation.Y + y * Settings->AIGridParams.SpaceBetween;

				TraceEndLocation = TraceStartLocation + FVector(0.f, 0.f, -Settings->AIGridParams.PenetratingTraceLength);

				World->LineTraceMultiByChannel(HitResultArray, TraceStartLocation, TraceEndLocation, ECC_OverlapAllShapes);

				OnAIGridPenetratingTrace(HitResultArray);
			}
		}
		TryAddSomeNewAIGridPoints();

		DeleteInvalidAIGridPoints();

		AsyncTask(ENamedThreads::GameThread, [this]()
		{
			LastAIGridRegenerationTime = GetWorld()->GetTimeSeconds();

			CrowdPawnDataArrayMutex.TryUnlock();

			AIGridPointDataArrayMutex.TryUnlock();

			CrowdPawnAndAIGridPointLinkDataArrayMutex.TryUnlock();

			if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("AIGrid regenerated"));
		});
	});
}

void UIDCrowdManager::OnAIGridPenetratingTrace(TArray<FHitResult>& InHitResultArray)
{
	TArray<FVector> ValidHitLocationArray;

	if (InHitResultArray.Num() >= 1)
	{
		ValidHitLocationArray.Add(InHitResultArray[0].ImpactPoint);

		for (int32 i = 1; i < InHitResultArray.Num(); i++)
		{
			if (ValidHitLocationArray[ValidHitLocationArray.Num() - 1].Z - InHitResultArray[i].ImpactPoint.Z > Settings->AIGridParams.MinVerticalSpaceBetween)
			{
				ValidHitLocationArray.Add(InHitResultArray[i].ImpactPoint);
			}
		}
	}
	bool bAIGridHasSamePoint = false;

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
		if (!bAIGridHasSamePoint)
		{
			NewAIGridPointArray.Add(ValidHitLocation);
		}
	}
	CurrAIGridTraceIndex++;
}

void UIDCrowdManager::DeleteInvalidAIGridPoints()
{
	for (int32 i = 0; i < AIGridPointDataArray.Num(); i++)
	{
		if (AIGridPointDataArray[i]->bValid) continue;

		DeleteLinksBySecondVertex<FAIGridPointData, FCrowdPawnAndAIGridPointLinkData*>(AIGridPointDataArray[i], CrowdPawnAndAIGridPointLinkDataArray);

		//DeleteLinksBySecondVertex<FAIGridPointData, FCrowdTeamAndAIGridPointLinkData*>(AIGridPointDataArray[i], CrowdTeamAndAIGridPointLinkDataArray);

		delete AIGridPointDataArray[i];

		AIGridPointDataArray[i] = nullptr;

		AIGridPointDataArray.RemoveAtSwap(i);

		i--;
	}
}

void UIDCrowdManager::TryAddSomeNewAIGridPoints()
{
	UWorld* World = GetWorld();

	int32 CheckedAIGridPointsNum = 0;

	FNavLocation NavLocation;

	FVector NavExtent(Settings->AIGridParams.SpaceBetween / 4, Settings->AIGridParams.SpaceBetween / 4, 20.0f);

	while (/*CheckedAIGridPointsNum < Settings->MaxCheckToAddNewAIGridPointsNumPerTick && */!NewAIGridPointArray.IsEmpty())
	{
		if (NavSystem->ProjectPointToNavigation(NewAIGridPointArray[0], NavLocation, NavExtent))
		{
			AddNewAIGridPoint(new FAIGridPointData(NewAIGridPointArray[0]));
		}
		NewAIGridPointArray.RemoveAtSwap(0);

		//CheckedAIGridPointsNum++;
	}
}

void UIDCrowdManager::AddNewAIGridPoint(FAIGridPointData* InAIGridPointData)
{
	AIGridPointDataArray.Add(InAIGridPointData);

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		CrowdPawnAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>(CrowdPawnData, InAIGridPointData));
	}
	/*for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		CrowdTeamAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdTeamAndAIGridPointLinkData, FCrowdTeamData, FAIGridPointData>(CrowdTeamData, InAIGridPointData));
	}*/
}

FAIGridPointData* UIDCrowdManager::TryGetNearestAIGridPointDataOpenedForPoint(const FVector InPoint, const APawn* InContextPawn, const bool bUntakenOnly/* = true*/)
{
	if (!AIGridPointDataArrayMutex.IsReadingAllowed()) return nullptr;

	UWorld* World = GetWorld();

	float CurrSquaredDistance = NULL;

	float MinSquaredDistance = MAX_FLT;

	FAIGridPointData* OutAIGridPointData = nullptr;

	FVector ContextPawnLocation = InContextPawn->GetActorLocation();

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		if (bUntakenOnly && AIGridPointData->HolderPawn && AIGridPointData->HolderPawn != InContextPawn) continue;

		CurrSquaredDistance = (AIGridPointData->Vertex - ContextPawnLocation).SizeSquared();

		if (CurrSquaredDistance < MinSquaredDistance)
		{
			if (World->LineTraceTestByChannel(AIGridPointData->Vertex + FVector(0.0f, 0.0f, 160.0f), InPoint, ECC_Visibility)) continue;

			MinSquaredDistance = CurrSquaredDistance;

			OutAIGridPointData = AIGridPointData;
		}
	}
	return OutAIGridPointData;
}

FAIGridPointData* UIDCrowdManager::TryGetNearestAIGridPointDataOpenedForPointInRadius(const FVector InPoint, const APawn* InContextPawn, const FVector InCenterLocation, const float InRadius, const bool bUntakenOnly)
{
	if (!AIGridPointDataArrayMutex.IsReadingAllowed()) return nullptr;

	UWorld* World = GetWorld();

	float CurrSquaredDistance = NULL;

	float MinSquaredDistance = MAX_FLT;

	FAIGridPointData* OutAIGridPointData = nullptr;

	FVector ContextPawnLocation = InContextPawn->GetActorLocation();

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		if (bUntakenOnly && AIGridPointData->HolderPawn && AIGridPointData->HolderPawn != InContextPawn) continue;

		if ((AIGridPointData->Vertex - InCenterLocation).SizeSquared() > InRadius * InRadius) continue;

		CurrSquaredDistance = (AIGridPointData->Vertex - ContextPawnLocation).SizeSquared();

		if (CurrSquaredDistance < MinSquaredDistance)
		{
			if (World->LineTraceTestByChannel(AIGridPointData->Vertex + FVector(0.0f, 0.0f, 160.0f), InPoint, ECC_Visibility)) continue;

			MinSquaredDistance = CurrSquaredDistance;

			OutAIGridPointData = AIGridPointData;
		}
	}
	return OutAIGridPointData;
}
// ~AIGrid

// CrowdTeam + AIGrid

// ~CrowdTeam + AIGrid

// CrowdPawn + AIGrid
bool UIDCrowdManager::TryTakeRelevantAIGridPoint(APawn* InQuerierPawn, const bool bCovered, FVector& OutAIGridPoint)
{
	if (!InQuerierPawn) return false;

	if (!CrowdPawnAndAIGridPointLinkDataArrayMutex.IsReadingAllowed()) return false;

	TryFreeAIGridPoints(InQuerierPawn);

	FVector QuerierCrowdPawnLocation = InQuerierPawn->GetActorLocation();

	float MinPathLength = MAX_FLT;

	float CurrentPathLength = NULL;

	FAIGridPointData* RelevantAIGridPointData = nullptr;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != InQuerierPawn) continue;

		if (!CrowdPawnAndAIGridPointLinkData->PathFindingResult.IsSuccessful()) continue;

		if (CrowdPawnAndAIGridPointLinkData->bCoveredFor != bCovered) continue;

		if (CrowdPawnAndAIGridPointLinkData->SecondVertex->HolderPawn) continue;

		CurrentPathLength = CrowdPawnAndAIGridPointLinkData->PathFindingResult.Path.Get()->GetLength();

		if (CurrentPathLength < MinPathLength)
		{
			RelevantAIGridPointData = CrowdPawnAndAIGridPointLinkData->SecondVertex;

			MinPathLength = CurrentPathLength;
		}
	}
	if (RelevantAIGridPointData)
	{
		RelevantAIGridPointData->HolderPawn = InQuerierPawn;

		OutAIGridPoint = RelevantAIGridPointData->Vertex;

		return true;
	}
	return false;
}

void UIDCrowdManager::GetAIGridPointsTakenByPawn(APawn* InPawn, TArray<FVector>& OutAIGridPointArray) const
{
	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		if (AIGridPointData->HolderPawn == InPawn)
		{
			OutAIGridPointArray.Add(AIGridPointData->Vertex);
		}
	}
}

bool UIDCrowdManager::TryFreeAIGridPoints(const APawn* InQuerierPawn)
{
	if (AIGridPointDataArrayMutex.IsLocked()) return false;

	if (!InQuerierPawn) return false;

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		if (AIGridPointData->HolderPawn == InQuerierPawn)
		{
			AIGridPointData->HolderPawn = nullptr;

			return true;
		}
	}
	return false;
}

const TArray<FCrowdPawnAndAIGridPointLinkData*>* UIDCrowdManager::TryGetCrowdPawnAndAIGridPointLinks()
{
	if (CrowdPawnAndAIGridPointLinkDataArrayMutex.IsReadingAllowed())
	{
		return &CrowdPawnAndAIGridPointLinkDataArray;
	}
	return nullptr;
}

void UIDCrowdManager::GetPointsBorderingWithCoveredAIGridPoints(const APawn* InQuerierPawn, TArray<FVector>& OutPointArray)
{
	// AIGrid has problems for full check by following method

	const FCrowdPawnAndAIGridPointLinkData* LastAcceptableCrowdPawnAndAIGridPointLinkData = nullptr;

	float CheckSquaredRadius = FMath::Square(1.3f * Settings->AIGridParams.SpaceBetween);

	for (const FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != InQuerierPawn) continue;

		if (LastAcceptableCrowdPawnAndAIGridPointLinkData && CrowdPawnAndAIGridPointLinkData && (LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex - CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared() < CheckSquaredRadius)
		{
			if (!LastAcceptableCrowdPawnAndAIGridPointLinkData->bCoveredFrom && CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
			{
				OutPointArray.Add(LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex);

				//DrawDebugString(GetWorld(), LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex + FVector(0, 0, 40), TEXT("!"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 4.0f);
			}
			else if (LastAcceptableCrowdPawnAndAIGridPointLinkData->bCoveredFrom && !CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
			{
				OutPointArray.Add(CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex);

				//DrawDebugString(GetWorld(), CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex + FVector(0, 0, 40), TEXT("!"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 4.0f);
			}
		}
		LastAcceptableCrowdPawnAndAIGridPointLinkData = CrowdPawnAndAIGridPointLinkData;
	}
}

void UIDCrowdManager::TryUpdateCrowdPawnAndAIGridPointLinkData()
{
	UWorld* World = GetWorld();

	double WorldTime = World->GetTimeSeconds();

	if (WorldTime - LastCrowdPawnAndAIGridPointLinkDataUpdateTime < Settings->CrowdPawnAndAIGridPointLinkDataUpdateDeltaSeconds) return;

	if (!CrowdPawnDataArrayMutex.IsReadingAllowed() || !AIGridPointDataArrayMutex.IsReadingAllowed() || CrowdPawnAndAIGridPointLinkDataArrayMutex.IsLocked()) return;

	if (NavSystem->IsNavigationBeingBuiltOrLocked(World)) return;

#if WITH_EDITOR
	if (NavSystem->IsNavigationUpdateLocked()) return;
#endif // WITH_EDITOR

	CrowdPawnDataArrayMutex.LockForReadOnly();

	AIGridPointDataArrayMutex.LockForReadOnly();

	CrowdPawnAndAIGridPointLinkDataArrayMutex.Lock();

#if WITH_EDITOR
	NavSystem->AddNavigationUpdateLock(1);
#endif // WITH_EDITOR

	NavSystem->AddNavigationBuildLock(1);

	//SetNavigationOctreeLock(bool bLock);

	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("CP & AIGP Links update started"));

	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [this]()
	{
		UpdateCrowdPawnAndAIGridPointLinkPathFindingResults();

		UpdateAIGridPointsCoverageFromCrowdPawns();

		UpdateAIGridPointsCoverageForCrowdPawns();

		UpdateAIGridPointBattlefieldZoneTypesForCrowdPawns();

		AsyncTask(ENamedThreads::GameThread, [this]()
		{
			CrowdPawnDataArrayMutex.TryUnlock();

			AIGridPointDataArrayMutex.TryUnlock();

			CrowdPawnAndAIGridPointLinkDataArrayMutex.TryUnlock();

#if WITH_EDITOR
			NavSystem->RemoveNavigationUpdateLock(1);
#endif // WITH_EDITOR

			NavSystem->RemoveNavigationBuildLock(1);

			if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("CP & AIGP Links update completed"));

			LastCrowdPawnAndAIGridPointLinkDataUpdateTime = GetWorld()->GetTimeSeconds();
		});
	});
}

void UIDCrowdManager::UpdateCrowdPawnAndAIGridPointLinkPathFindingResults()
{
	UWorld* World = GetWorld();

	double WorldTime = World->GetTimeSeconds();

	FPathFindingQuery Query(World, *NavSystem->GetDefaultNavDataInstance(), FVector::ZeroVector, FVector::ZeroVector);

	Query.SetAllowPartialPaths(false);

	//float Distance = NULL;

	//float CurrentUpdateDeltaSeconds = NULL;

	//float RequiredUpdateDeltaSeconds = NULL;

	//int32 Number = 0;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		//CurrentUpdateDeltaSeconds = WorldTime - CrowdPawnAndAIGridPointLinkData->LastUpdateTime;

		//Distance = (CrowdPawnAndAIGridPointLinkData->FirstVertex->Location - CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).Size();

		//if (CurrentUpdateDeltaSeconds < CrowdPawnAndAIGridPointLinkData->LastUpdateDeltaSeconds * 0.9f) continue;

		//RequiredUpdateDeltaSeconds = Settings->CrowdPawnAndAIGridPointLinkDataUpdateDeltaSecondsDependingDistanceFloatCurve->GetFloatValue(Distance);

		//if (CurrentUpdateDeltaSeconds < RequiredUpdateDeltaSeconds) continue;

		//CrowdPawnAndAIGridPointLinkData->LastUpdateTime = WorldTime;

		//CrowdPawnAndAIGridPointLinkData->LastUpdateDeltaSeconds = RequiredUpdateDeltaSeconds;

		Query.StartLocation = CrowdPawnAndAIGridPointLinkData->FirstVertex->Location;

		Query.EndLocation = CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex;

		CrowdPawnAndAIGridPointLinkData->PathFindingResult = NavSystem->FindPathSync(Query);

		//Number++;

		//CrowdPawnAndAIGridPointLinkData->PathFindingQueryID = NavSystem->FindPathAsync(CrowdPawnAndAIGridPointLinkData->FirstVertex->NavAgentProperties, Query, NavPathQueryDelegate);
	}
	//if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, FString::SanitizeFloat(static_cast<float>(Number)) + " / " + FString::SanitizeFloat(static_cast<float>(CrowdPawnAndAIGridPointLinkDataArray.Num())));





	

}

void UIDCrowdManager::RecordCrowdPawnAndAIGridPointLinkDataPathFindingResult(int32 InQueryID, ENavigationQueryResult::Type InNavigationQueryResult,  const FNavPathSharedPtr& InPath)
{
	/*for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (CrowdPawnAndAIGridPointLinkData->PathFindingQueryID == InQueryID)
		{
			CrowdPawnAndAIGridPointLinkData->PathFindingResult.Result = InNavigationQueryResult;

			CrowdPawnAndAIGridPointLinkData->PathFindingResult.Path = InPath;

			return;
		}
	}*/
}

void UIDCrowdManager::UpdateAIGridPointsCoverageFromCrowdPawns()
{
	UWorld* World = GetWorld();

	FVector CrowdPawnViewLocation = FVector::ZeroVector;

	FCollisionQueryParams CollisionQueryParams = FCollisionQueryParams::DefaultQueryParam;

	int32 UpdatedCoveredFromsNum = 0;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
 		CrowdPawnAndAIGridPointLinkData->bCoveredFrom = World->LineTraceTestByChannel(CrowdPawnAndAIGridPointLinkData->FirstVertex->ViewLocation, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex + FVector(0.0f, 0.0f, 50.f), ECC_OnlyCharacterIgnore, CollisionQueryParams);
	}
}

void UIDCrowdManager::UpdateAIGridPointsCoverageForCrowdPawns()
{
	TArray<FCrowdPawnAndAIGridPointLinkData*> CurrCrowdPawnLinkDataArray;

	for (const FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		//if (!CrowdPawnData.bValid) continue;

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData->FirstVertex == CrowdPawnData)
			{
				CrowdPawnAndAIGridPointLinkData->bCoveredFor = true;

				CurrCrowdPawnLinkDataArray.Add(CrowdPawnAndAIGridPointLinkData);
			}
		}
		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnData == CrowdPawnAndAIGridPointLinkData->FirstVertex) continue;

			if (CrowdPawnAndAIGridPointLinkData->FirstVertex->TeamName == CrowdPawnData->TeamName) continue;

			for (int32 i = 0; i < CurrCrowdPawnLinkDataArray.Num(); i++)
			{
				if (!CurrCrowdPawnLinkDataArray[i]->bCoveredFor) continue;

				if (CurrCrowdPawnLinkDataArray[i]->SecondVertex != CrowdPawnAndAIGridPointLinkData->SecondVertex) continue;

				if (!CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
				{
					CurrCrowdPawnLinkDataArray[i]->bCoveredFor = false;

					break;
				}
			}
		}
	}
}

void UIDCrowdManager::UpdateAIGridPointBattlefieldZoneTypesForCrowdPawns()
{
	UWorld* World = GetWorld();

	FVector AIGridPoint;

	FVector CrowdPawnLocation;

	FVector CrowdPawnViewDirection;

	FVector CrowdPawnToAIGridPointDirection;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		AIGridPoint = CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex;

		CrowdPawnLocation = CrowdPawnAndAIGridPointLinkData->FirstVertex->Location;

		if ((CrowdPawnLocation - AIGridPoint).SizeSquared() < 64e4)
		{
			CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(World, EBattlefieldZoneType::TeamZone);

			continue;
		}
		CrowdPawnViewDirection = CrowdPawnAndAIGridPointLinkData->FirstVertex->ViewDirection;

		CrowdPawnViewDirection.Z = 0.0f;

		CrowdPawnToAIGridPointDirection = AIGridPoint - CrowdPawnLocation;

		CrowdPawnToAIGridPointDirection.Z = 0.0f;

		CrowdPawnToAIGridPointDirection.Normalize();

		if (FMath::PointDistToLine(AIGridPoint, CrowdPawnViewDirection, CrowdPawnLocation) < 800.0f)
		{
			if ((CrowdPawnViewDirection + CrowdPawnToAIGridPointDirection).SizeSquared() > 1.4f) // Is AIGridPoint ahead of CrowdPawn?
			{
				CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(World, EBattlefieldZoneType::Front);
			}
			else
			{
				CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(World, EBattlefieldZoneType::Rear);
			}
		}
		else
		{
			CrowdPawnAndAIGridPointLinkData->SetBattlefieldZoneType(World, EBattlefieldZoneType::Flank);
		}
	}
}

FVector UIDCrowdManager::GetNearestToLocationCrowdPawnLocation(FVector InLocation)
{
	FVector OutLocation = FVector::ZeroVector; 

	float CurrentSquaredDistance = NULL;

	float MinSquaredDistance = MAX_FLT;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		CurrentSquaredDistance = (CrowdPawnData->Location - InLocation).SizeSquared();

		if (CurrentSquaredDistance < MinSquaredDistance)
		{
			MinSquaredDistance = CurrentSquaredDistance;

			OutLocation = CrowdPawnData->Location;
		}
	}
	return OutLocation;
}
// ~CrowdPawn + AIGrid

// CrowdTeam + CrowdPawn
bool UIDCrowdManager::TryUpdateCrowdTeamContactData(APawn* InQuerierPawn, APawn* InContactCrowdPawn)
{
	if (!CrowdPawnDataArrayMutex.IsReadingAllowed()) return false;

	if (TScriptInterface<ITeamInterface> TeamInterface = InQuerierPawn)
	{
		FName QuerierTeamName = TeamInterface->GetTeamName();

		for (FCrowdTeamAndCrowdPawnLinkData* CrowdTeamAndCrowdPawnLinkData : CrowdTeamAndCrowdPawnLinkDataArray)
		{
			if (CrowdTeamAndCrowdPawnLinkData->FirstVertex->Vertex == QuerierTeamName && CrowdTeamAndCrowdPawnLinkData->SecondVertex->Vertex == InContactCrowdPawn)
			{
				CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocation = InContactCrowdPawn->GetActorLocation();

				CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocationRecordTime = GetWorld()->GetTimeSeconds();

				return true;
			}
		}
	}
	return false;
}

bool UIDCrowdManager::TryGetRelevantPerceivedEnemyLastLocation(APawn* InQuerierPawn, FVector& OutLocation, float& OutLocationAge)
{
	if (!CrowdPawnDataArrayMutex.IsReadingAllowed()) return false;

 	bool bFound = false;

	UWorld* World = GetWorld();

	double WorldTime = World->GetTimeSeconds();

	OutLocationAge = MAX_FLT;

	bool bPreviousOpened = false;

	if (TScriptInterface<ITeamInterface> TeamInterface = InQuerierPawn)
	{
		FVector QuerierPawnLocation = InQuerierPawn->GetActorLocation();

		FName QuerierTeamName = TeamInterface->GetTeamName();

		float CurrAge = NULL;

		float CurrSquaredDistance = NULL;

		float MinSquaredDistance = FLT_MAX;

		for (FCrowdTeamAndCrowdPawnLinkData* CrowdTeamAndCrowdPawnLinkData : CrowdTeamAndCrowdPawnLinkDataArray)
		{
			if (CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocation == FVector::ZeroVector) continue;

			if (CrowdTeamAndCrowdPawnLinkData->SecondVertex->TeamName == QuerierTeamName) continue;

			if (CrowdTeamAndCrowdPawnLinkData->FirstVertex->Vertex == QuerierTeamName)
			{
				if (bPreviousOpened && World->LineTraceTestByChannel(QuerierPawnLocation, CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocation, ECC_OnlyCharacterIgnore)) continue;

				CurrSquaredDistance = (CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocation - QuerierPawnLocation).SizeSquared();

				if (CurrSquaredDistance < MinSquaredDistance)
				{
					CurrAge = WorldTime - CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocationRecordTime;

					if (CurrAge < OutLocationAge)
					{
						bFound = true;

						OutLocation = CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocation;

						OutLocationAge = CurrAge;

						MinSquaredDistance = CurrSquaredDistance;

						bPreviousOpened = true;
					}
				}
			}
		}
	}
	return bFound;
}
// ~CrowdTeam + CrowdPawn

// Tactics
void UIDCrowdManager::AddTactic(TSubclassOf<AIDTactic>& InTacticClass)
{
	FActorSpawnParameters ActorSpawnParameters;

	AIDTactic* NewTactic = Cast<AIDTactic>(GetWorld()->SpawnActor(InTacticClass));

	if (!NewTactic) return;

	TacticArray.Add(NewTactic);
}

FTacticTask* UIDCrowdManager::TryTakeTacticTask(APawn* InPawn)
{
	for (FTacticTask* TacticTask : TacticTaskArray)
	{
		if (TacticTask->Executor == InPawn)
		{
			if (TacticTask->bExecutionStarted) return TacticTask;

			TacticTask->bExecutionStarted = true;

			TacticTask->ExecutionStartTime = GetWorld()->GetTimeSeconds();
		}
	}
	return nullptr;
}

AIDTactic* UIDCrowdManager::TryGetRelevantTacticForCrowdPawn(FCrowdPawnData* InCrowdPawnData, TArray<AIDTactic*> IgnoringTacticArray)
{
	if (!CrowdPawnDataArrayMutex.IsReadingAllowed()) return nullptr;

	AIDTactic* RelevantTactic = nullptr;

	float CurrentTacticRelevance = NULL;

	float MaxTacticRelevance = 0.0f;

	TArray<AIDTactic*> RelevantTacticArray;

	for (AIDTactic* Tactic : TacticArray)
	{
		if (IgnoringTacticArray.Contains(Tactic)) continue;

		if (!Tactic->IsAllowedFollowerTeam(InCrowdPawnData->TeamName)) continue;

		if (!Tactic->IsCurrentlyAllowedForPawn(InCrowdPawnData->Vertex)) continue;

		if (Tactic->IsTacticGoalAchievedForPawn(InCrowdPawnData->Vertex)) continue;

		CurrentTacticRelevance = Tactic->GetTacticRelevanceForPawn(InCrowdPawnData->Vertex);

		if (CurrentTacticRelevance < Settings->MinTacticRelevanceForFollow) continue;

		if (CurrentTacticRelevance > MaxTacticRelevance)
		{
			RelevantTactic = Tactic;

			MaxTacticRelevance = CurrentTacticRelevance;
		}
	}
	return RelevantTactic;
}

void UIDCrowdManager::TryChangeTacticsForCrowdPawns()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastChangeTacticsForCrowdPawnsTime < Settings->TryChangeTacticsForCrowdPawnsDeltaSeconds) return;

	if (!CrowdPawnDataArrayMutex.IsReadingAllowed()) return;

	LastChangeTacticsForCrowdPawnsTime = WorldTime;

	TArray<AIDTactic*> RelevantTacticForCrowdPawnArray;

	TArray<AIDTactic*> IgnoringTacticArray;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		RelevantTacticForCrowdPawnArray.Add(TryGetRelevantTacticForCrowdPawn(CrowdPawnData, IgnoringTacticArray));
	}
	int32 CurrentTacticNum = 0;

	bool bEnoughFollowerPawns = false;

	bool bTooManyFollowerPawns = false;

	int32 CurrentTacticMinFollowerPawnsNum = NULL;

	int32 CurrentTacticMaxFollowerPawnsNum = NULL;

	for (AIDTactic* CurrentTactic : TacticArray)
	{
		bEnoughFollowerPawns = false;

		CurrentTacticMinFollowerPawnsNum = CurrentTactic->GetMinFollowerPawnsNum();

		CurrentTacticMaxFollowerPawnsNum = CurrentTactic->GetMaxFollowerPawnsNum();

		for (int32 i = 0; i < RelevantTacticForCrowdPawnArray.Num(); i++)
		{
			CurrentTacticNum = 0;

			if (RelevantTacticForCrowdPawnArray[i] == CurrentTactic)
			{
				CurrentTacticNum++;
			}
			if (!bEnoughFollowerPawns && CurrentTacticNum >= CurrentTacticMinFollowerPawnsNum)
			{
				bEnoughFollowerPawns = true;
			}
			if (!bTooManyFollowerPawns && CurrentTacticNum > CurrentTacticMaxFollowerPawnsNum)
			{
				IgnoringTacticArray.Add(CurrentTactic);

				bTooManyFollowerPawns = true;
			}
			if (bTooManyFollowerPawns)
			{
				RelevantTacticForCrowdPawnArray[i] = TryGetRelevantTacticForCrowdPawn(CrowdPawnDataArray[i], IgnoringTacticArray);
			}
		}
		if (!bEnoughFollowerPawns)
		{
			IgnoringTacticArray.Add(CurrentTactic);

			for (int32 i = 0; i < RelevantTacticForCrowdPawnArray.Num(); i++)
			{
				if (RelevantTacticForCrowdPawnArray[i] == CurrentTactic)
				{
					RelevantTacticForCrowdPawnArray[i] = TryGetRelevantTacticForCrowdPawn(CrowdPawnDataArray[i], IgnoringTacticArray);
				}
			}
		}
	}
	FTacticProcessData* RelevantTacticProcess = nullptr;

	FTacticProcessAndCrowdPawnLinkData* CurrentCrowdPawnLinkData = nullptr;
	
	for (int32 i = 0; i < CrowdPawnDataArray.Num(); i++)
	{
		if (RelevantTacticForCrowdPawnArray[i])
		{
			for (FTacticProcessData* TacticProcessData : TacticProcessDataArray)
			{
				if (TacticProcessData->Vertex == RelevantTacticForCrowdPawnArray[i])
				{
					RelevantTacticProcess = TacticProcessData;

					break;
				}
			}
			if (!RelevantTacticProcess)
			{
				TacticProcessDataArray.Add(RelevantTacticProcess = new FTacticProcessData(RelevantTacticForCrowdPawnArray[i]));
			}
			for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
			{
				if (TacticProcessAndCrowdPawnLinkData->SecondVertex == CrowdPawnDataArray[i])
				{
					CurrentCrowdPawnLinkData = TacticProcessAndCrowdPawnLinkData;
				}
			}
			if (CurrentCrowdPawnLinkData)
			{
				CurrentCrowdPawnLinkData->FirstVertex = RelevantTacticProcess;

				TryDeleteTacticTaskByExecutorPawn(CurrentCrowdPawnLinkData->SecondVertex->Vertex);
			}
			else
			{
				TacticProcessAndCrowdPawnLinkDataArray.Add(MakeLink<FTacticProcessAndCrowdPawnLinkData, FTacticProcessData, FCrowdPawnData>(RelevantTacticProcess, CrowdPawnDataArray[i]));
			}
		}
	}
	bool bTacticProcessHasLink = false;

	for (int32 i = 0; i < TacticProcessDataArray.Num(); i++)
	{
		bTacticProcessHasLink = false;

		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (TacticProcessDataArray[i] == TacticProcessAndCrowdPawnLinkData->FirstVertex)
			{
				bTacticProcessHasLink = true;

				break;
			}
		}
		if (!bTacticProcessHasLink)
		{
			delete TacticProcessDataArray[i];

			TacticProcessDataArray.RemoveAtSwap(i);
		}
	}
}

void UIDCrowdManager::TryDeleteOldTacticTasks()
{
	bool bCanDeleteOldTacticTasks = true;

	for (FTacticProcessData* TacticProcessData : TacticProcessDataArray)
	{
		for (FTacticTask* TacticTask : TacticTaskArray)
		{
			if (TacticTask->Tactic != TacticProcessData->Vertex) continue;

			if (TacticTask->IsInfinite())
			{
				if (!TacticTask->CanBeCompletedNow())
				{
					bCanDeleteOldTacticTasks = false;

					break;
				}
			}
			else if (!TacticTask->IsCompleted())
			{
				bCanDeleteOldTacticTasks = false;

				break;
			}
		}
		if (bCanDeleteOldTacticTasks)
		{
			TacticProcessData->AddTacticStepIndex();

			for (int32 i = 0; i < TacticTaskArray.Num(); i++)
			{
				if (TacticTaskArray[i]->Tactic != TacticProcessData->Vertex) continue;

				delete TacticTaskArray[i];

				TacticTaskArray.RemoveAtSwap(i);
			}
		}
	}
}

void UIDCrowdManager::TryRecomposeTacticGroups()
{
	TArray<FGroupedCrowdPawn> GroupedCrowdPawnArray;

	for (FTacticProcessData* TacticProcessData : TacticProcessDataArray)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (TacticProcessAndCrowdPawnLinkData->FirstVertex == TacticProcessData)
			{
				GroupedCrowdPawnArray.Add(FGroupedCrowdPawn(TacticProcessAndCrowdPawnLinkData));
			}
		}
		GroupedCrowdPawnArray = TacticProcessData->Vertex->GetCrowdPawnGroupsComposition(GroupedCrowdPawnArray, TacticProcessData->TacticStepIndex);

		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			for (int32 i = 0; i < GroupedCrowdPawnArray.Num(); i++)
			{
				if (TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex == GroupedCrowdPawnArray[i].CrowdPawn)
				{
					TacticProcessAndCrowdPawnLinkData->GroupIndex = GroupedCrowdPawnArray[i].GroupIndex;

					GroupedCrowdPawnArray.RemoveAtSwap(i);

					break;
				}
			}
		}
	}
}

void UIDCrowdManager::TryGenerateTacticTasks()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastTryGenerateTacticTaskTime < Settings->GenerateTacticTaskTryDeltaSeconds) return;

	if (!CrowdPawnDataArrayMutex.IsReadingAllowed() || !CrowdPawnDataArrayMutex.IsReadingAllowed()) return;

	LastTryGenerateTacticTaskTime = WorldTime;

	TryDeleteOldTacticTasks();

	TryRecomposeTacticGroups();

	bool bCrowdPawnHasTacticTask = false;

	FTacticProcessData* TacticProcessData = nullptr;

	FTacticTask* NewTacticTask = nullptr;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		for (FTacticTask* TacticTask : TacticTaskArray)
		{
			if (TacticTask->Executor == CrowdPawnData->Vertex)
			{
				bCrowdPawnHasTacticTask = true;

				break;
			}
		}
		if (!bCrowdPawnHasTacticTask)
		{
			for (const FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
			{
				TacticProcessData = TacticProcessAndCrowdPawnLinkData->FirstVertex;

				if (TacticProcessAndCrowdPawnLinkData->SecondVertex == CrowdPawnData)
				{
					if (const FGroupTacticAction* GroupTacticAction = TacticProcessData->Vertex->GetGroupTacticAction(TacticProcessData->TacticStepIndex, TacticProcessAndCrowdPawnLinkData->GroupIndex))
					{
						for (const FIntPoint& ExecutableLoopIndexRange : GroupTacticAction->ExecutableLoopIndexRangeArray)
						{
							if (ExecutableLoopIndexRange.X <= TacticProcessData->LoopIndex && TacticProcessData->LoopIndex <= ExecutableLoopIndexRange.Y)
							{
								NewTacticTask = new FTacticTask(CrowdPawnData->Vertex);

								*NewTacticTask << *GroupTacticAction;

								TacticTaskArray.Add(NewTacticTask);

								break;
							}
						}
					}
				}
			}
		}
	}
}

bool UIDCrowdManager::TryDeleteTacticTaskByExecutorPawn(APawn* InPawn)
{
	for (int32 i = 0; i < TacticTaskArray.Num(); i++)
	{
		if (TacticTaskArray[i]->Executor == InPawn)
		{
			TacticTaskArray.RemoveAtSwap(i);

			return true;
		}
	}
	return false;
}

bool UIDCrowdManager::IsPawnFollowThisTactic(APawn* InPawn, AIDTactic* InTactic)
{
	for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
	{
		if (TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex == InPawn)
		{
			return TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex == InTactic;
		}
	}
	return false;
}
// ~Tactics

// CrowdPawn + Tactics
float UIDCrowdManager::GetGroupPercentage(int32 InGroupIndex, TArray<FGroupedCrowdPawn>& InGroupedCrowdPawnArray) const
{
	int32 RequiredGroupPawsNum = 0;

	for (FGroupedCrowdPawn& GroupedCrowdPawn : InGroupedCrowdPawnArray)
	{
		if (GroupedCrowdPawn.GroupIndex == InGroupIndex)
		{
			RequiredGroupPawsNum++;
		}
	}
	return 100.0f * static_cast<float>(RequiredGroupPawsNum) / InGroupedCrowdPawnArray.Num();
}

void UIDCrowdManager::SortGroupedCrowdPawnsByDistanceTo(FVector InLocation, TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray)
{
	Algo::Sort(OutGroupedCrowdPawnArray, [&](FGroupedCrowdPawn& InFirstGroupedCrowdPawn, FGroupedCrowdPawn& InSecondGroupedCrowdPawn)
	{
		return (InFirstGroupedCrowdPawn.CrowdPawn->GetActorLocation() - InLocation).SizeSquared() > (InSecondGroupedCrowdPawn.CrowdPawn->GetActorLocation() - InLocation).SizeSquared();
	});
}

void UIDCrowdManager::SortCrowdPawnsByDistanceTo(FVector InLocation, TArray<APawn*>& OutPawnArray)
{
	Algo::Sort(OutPawnArray, [&](APawn* InFirstPawn, APawn* InSecondPawn)
	{
		return (InFirstPawn->GetActorLocation() - InLocation).SizeSquared() > (InSecondPawn->GetActorLocation() - InLocation).SizeSquared();
	});
}
// ~CrowdPawn + Tactics

// CrowdPawn + CrowdPawn
//void UIDCrowdManager::TryUpdateCrowdPawnAndCrowdPawnLinkData()
//{
//	float WorldTime = GetWorld()->GetTimeSeconds();
//
//	if (WorldTime - LastCrowdPawnAndCrowdPawnLinkDataUpdateTime < Settings->TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaSeconds) return;
//
//	if (bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess) return;
//
//	if (bIsCrowdPawnAndCrowdPawnLinkDataUpdateInProcess) return;
//
//	LastCrowdPawnAndCrowdPawnLinkDataUpdateTime = WorldTime;
//
//	AsyncCrowdPawnDataArray.Reset(CrowdPawnDataArray.Num());
//
//	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
//	{
//		AsyncCrowdPawnDataArray.Add(*CrowdPawnData);
//	}
//	AsyncCrowdPawnAndCrowdPawnLinkDataArray.Reset(CrowdPawnAndCrowdPawnLinkDataArray.Num());
//
//	for (FCrowdPawnAndCrowdPawnLinkData* CrowdPawnAndCrowdPawnLinkData : CrowdPawnAndCrowdPawnLinkDataArray)
//	{
//		AsyncCrowdPawnAndCrowdPawnLinkDataArray.Add(*CrowdPawnAndCrowdPawnLinkData);
//	}
//	for (int32 i = 0; i < CrowdPawnDataArray.Num(); i++)
//	{
//		for (FCrowdPawnAndCrowdPawnLinkData* CrowdPawnAndCrowdPawnLinkData : CrowdPawnAndCrowdPawnLinkDataArray)
//		{
//			if (CrowdPawnAndCrowdPawnLinkData->FirstVertex == CrowdPawnDataArray[i])
//			{
//				CrowdPawnAndCrowdPawnLinkData->FirstVertex = &AsyncCrowdPawnDataArray[i];
//			}
//			else if (CrowdPawnAndCrowdPawnLinkData->SecondVertex == CrowdPawnDataArray[i])
//			{
//				CrowdPawnAndCrowdPawnLinkData->SecondVertex = &AsyncCrowdPawnDataArray[i];
//			}
//		}
//	}
//	bIsCrowdPawnAndCrowdPawnLinkDataUpdateInProcess = true;
//
//	//CrowdPawnAndCrowdPawnLinkDataArrayEditActionArray.Reset();
//
//	//bNeedRecordCrowdPawnAndCrowdPawnLinkDataArrayEditActions = true;
//
//	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [this]()
//	{
//		UWorld* World = GetWorld();
//
//		FPathFindingQuery Query(World, *NavSystem->GetDefaultNavDataInstance(), FVector::ZeroVector, FVector::ZeroVector);
//
//		Query.SetAllowPartialPaths(false);
//
//		for (FCrowdPawnAndCrowdPawnLinkData* CrowdPawnAndCrowdPawnLinkData : CrowdPawnAndCrowdPawnLinkDataArray)
//		{
//			Query.StartLocation = CrowdPawnAndCrowdPawnLinkData->FirstVertex->Location;
//
//			Query.EndLocation = CrowdPawnAndCrowdPawnLinkData->SecondVertex->Location;
//
//			CrowdPawnAndCrowdPawnLinkData->bContinuousPathFromFirstToSecond = NavSystem->TestPathSync(Query);
//
//			Query.StartLocation = CrowdPawnAndCrowdPawnLinkData->SecondVertex->Location;
//
//			Query.EndLocation = CrowdPawnAndCrowdPawnLinkData->FirstVertex->Location;
//
//			CrowdPawnAndCrowdPawnLinkData->bContinuousPathFromSecondToFirst = NavSystem->TestPathSync(Query);
//		}
//		AsyncTask(ENamedThreads::GameThread, [this]()
//		{
//			//ApplyArrayEditActions<FCrowdPawnAndCrowdPawnLinkData>(CrowdPawnAndCrowdPawnLinkDataArrayEditActionArray, AsyncCrowdPawnAndCrowdPawnLinkDataArray, CrowdPawnAndCrowdPawnLinkDataArray);
//
//			for (FCrowdPawnAndCrowdPawnLinkData* CrowdPawnAndCrowdPawnLinkData : CrowdPawnAndCrowdPawnLinkDataArray)
//			{
//				for (int32 i = 0; i < AsyncCrowdPawnAndCrowdPawnLinkDataArray.Num(); i++)
//				{
//					if (AsyncCrowdPawnAndCrowdPawnLinkDataArray[i].FirstVertex->Vertex != CrowdPawnAndCrowdPawnLinkData->FirstVertex->Vertex) continue;
//
//					if (AsyncCrowdPawnAndCrowdPawnLinkDataArray[i].SecondVertex->Vertex != CrowdPawnAndCrowdPawnLinkData->SecondVertex->Vertex) continue;
//
//					AsyncCrowdPawnAndCrowdPawnLinkDataArray[i].FirstVertex = CrowdPawnAndCrowdPawnLinkData->FirstVertex;
//
//					AsyncCrowdPawnAndCrowdPawnLinkDataArray[i].SecondVertex = CrowdPawnAndCrowdPawnLinkData->SecondVertex;
//
//					*CrowdPawnAndCrowdPawnLinkData = AsyncCrowdPawnAndCrowdPawnLinkDataArray[i];
//
//					AsyncCrowdPawnAndCrowdPawnLinkDataArray.RemoveAtSwap(i);
//
//					break;
//				}
//			}
//			//bNeedRecordCrowdPawnAndCrowdPawnLinkDataArrayEditActions = false;
//
//			bIsCrowdPawnAndCrowdPawnLinkDataUpdateInProcess = false;
//		});
//	});
//}
// CrowdPawn + CrowdPawn
