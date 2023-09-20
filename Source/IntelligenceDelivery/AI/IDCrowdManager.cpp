// Scientific Ways

#include "AI/IDCrowdManager.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"
#include "Framework/Analyst.h"

//#include "Gameplay/Types_Gameplay.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"
#include "AI/Tactics/IDTacticMeta.h"

#include "Interfaces/CenterActorInterface.h"

#include "Mapping/SquadHint_Defence.h"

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
		LastBattlefieldZoneTypeChangeTime = FirstVertex->Vertex->GetWorld()->GetTimeSeconds();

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

		AIDTacticMeta* ExecutorTacticMeta = nullptr;

		int32 ExecutorGroupIndex = INDEX_NONE;

		for (const FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (TacticProcessAndCrowdPawnLinkData->SecondVertex == ExecutorPawnData)
			{
				ExecutorTacticMeta = TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex;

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
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName, ExecutorTacticMeta, ExecutorGroupIndex);
			}
			break;

			case EContextType::OtherGroup:
			{
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName, ExecutorTacticMeta, InGroupTacticAction.DistanceFilter.OtherGroupIndex);
			}
			break;

			case EContextType::CurrentGroupTeam:
			{
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorPawnData->TeamName);
			}
			break;

			case EContextType::EnemyTeam:
			{
				ContextLocation = CrowdManager->GetCrowdPawnMeetingCenter(ExecutorTacticMeta->GetRelevantEnemyTeamName(ExecutorPawnData->TeamName));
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
				const TArray<FCrowdPawnAndAIGridPointLinkData*>& CrowdPawnAndAIGridPointLinkDataArray = CrowdManager->GetCrowdPawnAndAIGridPointLinks();

				for (const FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
				{
					if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != Executor) continue;

					if (!CrowdPawnAndAIGridPointLinkData->bContinuousPathToAIGridPoint) continue;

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

	AsyncCrowdTeamDataArray.Reserve(3);

	//bNeedRecordCrowdTeamDataArrayEditActions = false;
	// CrowdTeam // End

	// CrowdPawn // Begin
	CrowdPawnDataArray.Reserve(100);

	AsyncCrowdPawnDataArray.Reserve(100);

	//CrowdPawnDataArrayEditActionArray.Reserve(100);

	//bNeedRecordCrowdPawnDataArrayEditActions = false;

	LastCrowdPawnsValidationTime = FMath::RandRange(0.0f, 10.0f);
	// CrowdPawn // End

	// AIGrid // Begin
	NewAIGridPointArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	AIGridPointDataArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	AsyncAIGridPointDataArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	//AIGridPointDataArrayEditActionArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	//bNeedRecordAIGridPointDataArrayEditActions = false;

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
	CrowdTeamAndAIGridPointLinkDataArray.Reserve(3 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	//CrowdPawnAndAIGridPointLinkDataUpdateCompletion = CrowdPawnAndAIGridPointLinkDataUpdateCallback;

	//AsyncCrowdTeamAndAIGridPointLinkDataArray.Reserve(3 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	//CrowdTeamAndAIGridPointLinkDataArrayEditActionArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	//bNeedRecordCrowdTeamAndAIGridPointLinkDataArrayEditActions = false;
	// CrowdTeam + AIGrid // End

	// CrowdPawn + AIGrid // Begin
	CrowdPawnAndAIGridPointLinkDataArray.Reserve(100 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	AsyncCrowdPawnAndAIGridPointLinkDataArray.Reserve(100 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	//CrowdPawnAndAIGridPointLinkDataArrayEditActionArray.Reserve(100 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	//bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions = false;

	LastCrowdPawnAndAIGridPointLinkDataUpdateTime = FMath::RandRange(0.0f, 10.0f);

	bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess = false;
	// CrowdPawn + AIGrid // End

	// Tactics // Begin
	LastChangeTacticsForCrowdPawnsTime = FMath::RandRange(0.0f, 10.0f);

	LastTryGenerateTacticTaskTime = FMath::RandRange(0.0f, 10.0f);
	// Tactics // End

	// CrowdPawn + CrowdPawn // Begin
	CrowdPawnAndCrowdPawnLinkDataArray.Reserve(10000);

	//if (GetWorld()) Settings->MaxTimeToUpdateCrowdPawnAndCrowdPawnLinks = FMath::Clamp(Settings->MaxTimeToUpdateCrowdPawnAndCrowdPawnLinks, GetWorld()->GetDeltaSeconds(), Settings->TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaTime);

	LastCrowdPawnAndCrowdPawnLinkDataUpdateTime = 0.0f;
	// CrowdPawn + CrowdPawn // End
}

void UIDCrowdManager::OnNavDataRegistered(ANavigationData& InNavData) // UCrowdManagerBase
{
	Super::OnNavDataRegistered(InNavData);

	// Base // Begin
	NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());

	check(NavSystem);

	//IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	//check(IDGameMode);

	//Analyst = IDGameMode->GetAnalyst();

	//check(Analyst);
	// Base // End
}

void UIDCrowdManager::Tick(float InDeltaTime)
{
	Super::Tick(InDeltaTime);

	TryDrawAIGridDebug();

#if WITH_RECAST
	if (DetourCrowd && !CrowdPawnDataArray.IsEmpty())
	{
		int32 NumActive = DetourCrowd->cacheActiveAgents();

		if (NumActive > 0)
		{
			TryUpdateCrowdPawnData();

			TryUpdateNewAIGridCenter();

			TryRegenerateAIGrid();

			TryUpdateCrowdTeamAndAIGridPointLinkData();

			TryUpdateCrowdPawnAndAIGridPointLinkData();

			TryChangeTacticsForCrowdPawns();

			TryGenerateTacticTasks();

			//TryUpdateCrowdPawnAndCrowdPawnLinkData();
		}
	}
#endif // WITH_RECAST
}

//void UIDCrowdManager::TryRecordArrayEditAction(bool bRecord, TArray<FArrayEditAction>& InArrayEditActionArray, FArrayEditAction InArrayEditAction)
//{
//	if (bRecord)
//	{
//		InArrayEditActionArray.Add(InArrayEditAction);
//	}
//}

//template<typename ElementType>
//void UIDCrowdManager::ApplyArrayEditActions(TArray<FArrayEditAction>& InArrayEditActionArray, TArray<ElementType>& InAsyncArray, TArray<ElementType*>& InOriginalArray)
//{
//	for (const FArrayEditAction& ArrayEditAction : InArrayEditActionArray)
//	{
//		switch (ArrayEditAction.ArrayEditActionType)
//		{
//			case EArrayEditActionType::RemoveAtSwap:
//			{
//				InAsyncArray.RemoveAtSwap(ArrayEditAction.ElementIndex);
//			}
//			break;
//
//			case EArrayEditActionType::Add:
//			{
//				InAsyncArray.Add(*InOriginalArray[ArrayEditAction.ElementIndex]);
//			}
//			break;
//
//			default: break;
//		}
//	}
//	check(InAsyncArray.Num() == InOriginalArray.Num())
//}
// Base // End

// Graph structure common // Begin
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
// Graph structure common // End

// Debug // Begin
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

			for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
			{
				DrawDebugBox(World, AIGridPointData->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.ShowPureGridColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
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
			else if (Settings->AIGridDebugSettings.CoverageRelationType == ECoverageRelationType::FromContextPawn)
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
		break;

		default: break;
	}
	if (Settings->AIGridDebugSettings.bDrawTakenAIGridPointMarks && Settings->AIGridDebugSettings.AIGridDebugType != EAIGridDebugType::DoNotShow)
	{
		GEngine->AddOnScreenDebugMessage(10, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.TakenAIGridPointsMarkColor, TEXT("Taken AIGridPoint"));

		for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
		{
			if (AIGridPointData->HolderPawn)
			{
				DrawDebugBox(World, AIGridPointData->Vertex, AIGridPointExtent * 0.7f, Settings->AIGridDebugSettings.TakenAIGridPointsMarkColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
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
// Debug // End

TArray<FName> UIDCrowdManager::GetCrowdTeamNames() const
{
	TArray<FName> OutCrowdTeamNameArray;

	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		OutCrowdTeamNameArray.Add(CrowdTeamData->Vertex);
	}
	return OutCrowdTeamNameArray;
}

// CrowdTeam // Begin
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

// CrowdPawn // Begin
void UIDCrowdManager::TryAddCrowdPawn(APawn* InPawn)
{
	if (TScriptInterface<ITeamInterface> TeamInterface = InPawn)
	{
		FName TeamName = TeamInterface->GetTeamIdentity().TeamName;

		if (TeamName == FDefaultTeamNames::Spectators) return;

		for (const FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (CrowdPawnData->Vertex == InPawn) return;
		}
		FCrowdPawnData* NewCrowdPawnData = new FCrowdPawnData(InPawn, TeamName);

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

			//TryRecordArrayEditAction(bNeedRecordCrowdTeamDataArrayEditActions, CrowdTeamDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, CrowdTeamDataArray.Num() - 1));
		
			for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
			{
				CrowdTeamAndCrowdPawnLinkDataArray.Add(MakeLink<FCrowdTeamAndCrowdPawnLinkData, FCrowdTeamData, FCrowdPawnData>(AccordingCrowdTeamData, CrowdPawnData));
			}
		}
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			CrowdPawnAndCrowdPawnLinkDataArray.Add(MakeLink<FCrowdPawnAndCrowdPawnLinkData, FCrowdPawnData, FCrowdPawnData>(CrowdPawnData, NewCrowdPawnData));
		
			//TryRecordArrayEditAction(bNeedRecordCrowdPawnAndCrowdPawnLinkDataArrayEditActions, CrowdPawnAndCrowdPawnLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, CrowdPawnAndCrowdPawnLinkDataArray.Num() - 1));
		}
		CrowdPawnDataArray.Add(NewCrowdPawnData);

		//TryRecordArrayEditAction(bNeedRecordCrowdPawnDataArrayEditActions, CrowdPawnDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, CrowdPawnDataArray.Num() - 1));

		NewCrowdPawnData->AdditionTime = GetWorld()->GetTimeSeconds();

		for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
		{
			CrowdPawnAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>(NewCrowdPawnData, AIGridPointData));
		
			//TryRecordArrayEditAction(bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions, CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, CrowdPawnAndAIGridPointLinkDataArray.Num() - 1));
		}
		for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
		{
			CrowdTeamAndCrowdPawnLinkDataArray.Add(MakeLink<FCrowdTeamAndCrowdPawnLinkData, FCrowdTeamData, FCrowdPawnData>(CrowdTeamData, NewCrowdPawnData));

			// TryRecord...
		}
	}
}

bool UIDCrowdManager::RemoveCrowdPawn(APawn* InPawn)
{
	return RemoveCrowdPawnData(GetEditableCrowdPawnData(InPawn));
}

bool UIDCrowdManager::RemoveCrowdPawnData(FCrowdPawnData* InCrowdPawnData)
{
	if (!InCrowdPawnData) return false;

	for (int32 i = 0; i < CrowdPawnDataArray.Num(); i++)
	{
		if (CrowdPawnDataArray[i] == InCrowdPawnData)
		{
			CrowdPawnDataArray.RemoveAtSwap(i);

			//TryRecordArrayEditAction(bNeedRecordCrowdPawnDataArrayEditActions, CrowdPawnDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, i));
		}
	}
	DeleteLinksByFirstVertex<FCrowdPawnData, FCrowdPawnAndAIGridPointLinkData*>(InCrowdPawnData, CrowdPawnAndAIGridPointLinkDataArray/*, [&](int32 InCrowdPawnAndAIGridPointLinkDataIndex)
	{
		TryRecordArrayEditAction(bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions, CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, InCrowdPawnAndAIGridPointLinkDataIndex));
	}*/);
	DeleteLinksBySecondVertex<FCrowdPawnData, FCrowdTeamAndCrowdPawnLinkData*>(InCrowdPawnData, CrowdTeamAndCrowdPawnLinkDataArray);

	DeleteLinksByFirstVertex<FCrowdPawnData, FCrowdPawnAndCrowdPawnLinkData*>(InCrowdPawnData, CrowdPawnAndCrowdPawnLinkDataArray/*, [&](int32 InCrowdPawnAndCrowdPawnLinkDataIndex)
	{
		TryRecordArrayEditAction(bNeedRecordCrowdPawnAndCrowdPawnLinkDataArrayEditActions, CrowdPawnAndCrowdPawnLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, InCrowdPawnAndCrowdPawnLinkDataIndex));
	}*/);
	DeleteLinksBySecondVertex<FCrowdPawnData, FCrowdPawnAndCrowdPawnLinkData*>(InCrowdPawnData, CrowdPawnAndCrowdPawnLinkDataArray/*, [&](int32 InCrowdPawnAndCrowdPawnLinkDataIndex)
	{
		TryRecordArrayEditAction(bNeedRecordCrowdPawnAndCrowdPawnLinkDataArrayEditActions, CrowdPawnAndCrowdPawnLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, InCrowdPawnAndCrowdPawnLinkDataIndex));
	}*/);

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

				//TryRecordArrayEditAction(bNeedRecordCrowdTeamDataArrayEditActions, CrowdTeamDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, i));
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

FVector UIDCrowdManager::GetCrowdPawnMeetingCenter(FName InTeamName/* = FName(TEXT("All Crowd Teams"))*/, AIDTacticMeta* InTacticMeta/* = nullptr*/, int32 InGroupIndex/* = -1*/)
{
	bool bAllCrowdTeams = InTeamName == FName(TEXT("All Crowd Teams"));

	FVector SumVector = FVector::ZeroVector;

	int32 PawnCount = 0;

	if (InTacticMeta || InGroupIndex != -1)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			//if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->bValid) continue;

			if (!bAllCrowdTeams && TacticProcessAndCrowdPawnLinkData->SecondVertex->TeamName != InTeamName) continue;

			if (InTacticMeta && TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex != InTacticMeta) continue;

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

void UIDCrowdManager::GetCrowdPawns(TArray<APawn*>& OutCrowdPawnArray, FName InTeamName/* = FName(TEXT("All Crowd Teams"))*/, AIDTacticMeta* InTacticMeta/* = nullptr*/, int32 InGroupIndex/* = -1*/)
{
	OutCrowdPawnArray.Reset();

	bool bAllCrowdTeams = InTeamName == FName(TEXT("All Crowd Teams"));

	if (InTacticMeta || InGroupIndex != -1)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex || TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex->IsPendingKillPending()) continue;

			//if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->bValid) continue;

			if (!bAllCrowdTeams && TacticProcessAndCrowdPawnLinkData->SecondVertex->TeamName != InTeamName) continue;

			if (InTacticMeta && TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex != InTacticMeta) continue;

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

//void UIDCrowdManager::TryValidateCrowdPawns()
//{
//	float WorldTime = GetWorld()->GetTimeSeconds();
//
//	if (WorldTime - LastCrowdPawnsValidationTime < Settings->CrowdPawnsValidationDeltaTime) return;
//
//	LastCrowdPawnsValidationTime = WorldTime;
//
//	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
//	{
//		if ((CrowdPawnData->Location - AIGridCenter).SizeSquared() > FMath::Square(Settings->MaxRadiusForProcessCrowdPawns))
//		{
//			if (!CrowdPawnData->bValid) continue;
//
//			CrowdPawnData->bValid = false;
//
//			OnCrowdPawnInvalidity(CrowdPawnData);
//		}
//		else if (!CrowdPawnData->bValid)
//		{
//			CrowdPawnData->bValid = true;
//
//			OnCrowdPawnValidity(CrowdPawnData);
//		}
//	}
//}

//bool UIDCrowdManager::RemoveInvalidCrowdPawns()
//{
//	bool bRemovedSomething = false;
//
//	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
//	{
//		if (!CrowdPawnData->bValid)
//		{
//			RemoveCrowdPawnData(CrowdPawnData);
//
//			bRemovedSomething = true;
//		}
//	}
//	return bRemovedSomething;
//}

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
// CrowdPawn // End

// AIGrid // Begin
bool UIDCrowdManager::GetNearestAIGridPointOpenedFromPoint(FVector InPoint, APawn* InQuerierPawn, FVector& OutAIGridPoint, bool bUntakenOnly) const
{
	if (FAIGridPointData* OutAIGridPointData = GetNearestAIGridPointDataOpenedForPoint(InPoint, InQuerierPawn, bUntakenOnly))
	{
		OutAIGridPoint = OutAIGridPointData->Vertex;

		return true;
	}
	return false;
}

bool UIDCrowdManager::TakeNearestAIGridPointOpenedFromPoint(FVector InPoint, APawn* InQuerierPawn, FVector& OutAIGridPoint) const
{
	TryFreeAIGridPoints(InQuerierPawn);

	if (FAIGridPointData* AIGridPointData = GetNearestAIGridPointDataOpenedForPoint(InPoint, InQuerierPawn))
	{
		OutAIGridPoint = AIGridPointData->Vertex;

		return true;
	}
	return false;
}

bool UIDCrowdManager::TakeNearestAIGridPointOpenedFromPointInRadius(FVector InPoint, APawn* InQuerierPawn, FVector InCenterLocation, float InRadius, FVector& OutAIGridPoint) const
{
	TryFreeAIGridPoints(InQuerierPawn);

	if (FAIGridPointData* AIGridPointData = GetNearestAIGridPointDataOpenedForPointInRadius(InPoint, InQuerierPawn, InCenterLocation, InRadius))
	{
		OutAIGridPoint = AIGridPointData->Vertex;

		return true;
	}
	return false;
}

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
	if (!bAIGridRegenerationInProcess)
	{
		float TimeSeconds = GetWorld()->GetTimeSeconds();

		if ((TimeSeconds - LastAIGridRegenerationTime) < Settings->AIGridRegenerationMinDeltaTime) return;

		if ((NewAIGridCenter - AIGridCenter).SizeSquared() < FMath::Square(Settings->MinCenterDisplacementToAIGridRegeneration)) return;

		for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
		{
			AIGridPointData->bValid = false;
		}
		bAIGridRegenerationInProcess = true;

		AsyncTask(ENamedThreads::AnyNormalThreadNormalTask, [this]
		{
			UWorld* World = GetWorld();

			FVector FirstTraceStartLocation = NewAIGridCenter + FVector(Settings->AIGridParams.HalfSize, -Settings->AIGridParams.HalfSize, Settings->AIGridParams.PenetratingTraceLength / 2);

			FVector TraceStartLocation = FirstTraceStartLocation;

			FVector TraceEndLocation = FirstTraceStartLocation;

			FTraceHandle TraceHandle;

			FTraceDatum TraceDatum;

			for (int32 x = 0; x < Settings->AIGridParams.GridSize; x++)
			{
				for (int32 y = 0; y < Settings->AIGridParams.GridSize; y++)
				{
					TraceDatum.OutHits.Reset();

					TraceStartLocation.X = FirstTraceStartLocation.X - x * Settings->AIGridParams.SpaceBetween;

					TraceStartLocation.Y = FirstTraceStartLocation.Y + y * Settings->AIGridParams.SpaceBetween;

					TraceEndLocation = TraceStartLocation + FVector(0.f, 0.f, -Settings->AIGridParams.PenetratingTraceLength);

					World->LineTraceMultiByChannel(TraceDatum.OutHits, TraceStartLocation, TraceEndLocation, ECC_OverlapAllShapes);

					OnAIGridRegenerationTrace(TraceHandle, TraceDatum);

					//World->AsyncLineTraceByChannel(EAsyncTraceType::Multi, TraceStartLocation, TraceEndLocation, ECC_OverlapAllShapes, FCollisionQueryParams::DefaultQueryParam, FCollisionResponseParams::DefaultResponseParam, &AIGridTraceDelegate);
				}
			}
			AsyncTask(ENamedThreads::GameThread, [this]()
			{
				DeleteInvalidAIGridPoints();
			});
		});
	}
	else if (CurrAIGridTraceIndex >= Settings->AIGridParams.GridSizeSquared)
	{
		TryAddSomeNewAIGridPoints();

		if (NewAIGridPointArray.Num() == 0)
		{
			float TimeSeconds = GetWorld()->GetTimeSeconds();

			AIGridCenter = NewAIGridCenter;

			LastAIGridRegenerationTime = TimeSeconds;

			CurrAIGridTraceIndex = 0;

			bAIGridRegenerationInProcess = false;

			if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, TEXT("AIGrid regenerated"));
		}
	}
}

void UIDCrowdManager::OnAIGridRegenerationTrace(const FTraceHandle& InTraceHandle, FTraceDatum& InTraceDatum)
{
	TArray<FVector> ValidHitLocationArray;

	if (InTraceDatum.OutHits.Num() >= 1)
	{
		ValidHitLocationArray.Add(InTraceDatum.OutHits[0].ImpactPoint);

		for (int32 i = 1; i < InTraceDatum.OutHits.Num(); i++)
		{
			if (ValidHitLocationArray[ValidHitLocationArray.Num() - 1].Z - InTraceDatum.OutHits[i].ImpactPoint.Z > Settings->AIGridParams.MinVerticalSpaceBetween)
			{
				ValidHitLocationArray.Add(InTraceDatum.OutHits[i].ImpactPoint);
			}
		}
		/*int32 InvalidHitsNum = 0;

		for (int32 i = 1; i < InTraceDatum.OutHits.Num(); i++)
		{
			if (ValidHitLocationArray[i - InvalidHitsNum - 1].Z - InTraceDatum.OutHits[i].ImpactPoint.Z > Settings->AIGridParams.MinVerticalSpaceBetween)
			{
				ValidHitLocationArray.Add(InTraceDatum.OutHits[i].ImpactPoint);
			}
			else InvalidHitsNum++;
		}*/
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

		DeleteLinksBySecondVertex<FAIGridPointData, FCrowdPawnAndAIGridPointLinkData*>(AIGridPointDataArray[i], CrowdPawnAndAIGridPointLinkDataArray/*, [&](int32 InCrowdPawnAndAIGridPointLinkDataIndex)
		{
			TryRecordArrayEditAction(bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions, CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, InCrowdPawnAndAIGridPointLinkDataIndex));
		}*/);
		DeleteLinksBySecondVertex<FAIGridPointData, FCrowdTeamAndAIGridPointLinkData*>(AIGridPointDataArray[i], CrowdTeamAndAIGridPointLinkDataArray/*, [&](int32 InCrowdTeamAndAIGridPointLinkDataIndex)
		{
			TryRecordArrayEditAction(bNeedRecordCrowdTeamAndAIGridPointLinkDataArrayEditActions, CrowdTeamAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, InCrowdTeamAndAIGridPointLinkDataIndex));
		}*/);
		delete AIGridPointDataArray[i];

		AIGridPointDataArray[i] = nullptr;

		AIGridPointDataArray.RemoveAtSwap(i);

		//TryRecordArrayEditAction(bNeedRecordAIGridPointDataArrayEditActions, AIGridPointDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, i));

		i--;
	}
}

void UIDCrowdManager::TryAddSomeNewAIGridPoints()
{
	UWorld* World = GetWorld();

	int32 CheckedAIGridPointsNum = 0;

	FVector ReachContextLocation = GetNearestToLocationCrowdPawnLocation(AIGridCenter);

	FNavLocation NavLocation;

	FVector NavExtent(Settings->AIGridParams.SpaceBetween / 4, Settings->AIGridParams.SpaceBetween / 4, 20.0f);

	while (CheckedAIGridPointsNum < Settings->MaxCheckToAddNewAIGridPointsNumPerTick && !NewAIGridPointArray.IsEmpty())
	{
		if (NavSystem->ProjectPointToNavigation(NewAIGridPointArray[0], NavLocation, NavExtent))
		{
			AddNewAIGridPoint(new FAIGridPointData(NewAIGridPointArray[0]));
		}
		NewAIGridPointArray.RemoveAtSwap(0);

		CheckedAIGridPointsNum++;
	}
}

void UIDCrowdManager::AddNewAIGridPoint(FAIGridPointData* InAIGridPointData)
{
	AIGridPointDataArray.Add(InAIGridPointData);

	//TryRecordArrayEditAction(bNeedRecordAIGridPointDataArrayEditActions, AIGridPointDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, AIGridPointDataArray.Num() - 1));

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		CrowdPawnAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>(CrowdPawnData, InAIGridPointData));

		//TryRecordArrayEditAction(bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions, CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, CrowdPawnAndAIGridPointLinkDataArray.Num() - 1));
	}
	for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
	{
		CrowdTeamAndAIGridPointLinkDataArray.Add(MakeLink<FCrowdTeamAndAIGridPointLinkData, FCrowdTeamData, FAIGridPointData>(CrowdTeamData, InAIGridPointData));

		//TryRecordArrayEditAction(bNeedRecordCrowdTeamAndAIGridPointLinkDataArrayEditActions, CrowdTeamAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, CrowdTeamAndAIGridPointLinkDataArray.Num() - 1));
	}
}

FAIGridPointData* UIDCrowdManager::GetNearestAIGridPointDataOpenedForPoint(FVector InPoint, APawn* InContextPawn, bool bUntakenOnly/* = true*/) const
{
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

FAIGridPointData* UIDCrowdManager::GetNearestAIGridPointDataOpenedForPointInRadius(FVector InPoint, APawn* InContextPawn, FVector InCenterLocation, float InRadius, bool bUntakenOnly) const
{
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
// AIGrid // End

// CrowdTeam + AIGrid // Begin
void UIDCrowdManager::TryUpdateCrowdTeamAndAIGridPointLinkData()
{

}
// CrowdTeam + AIGrid // End

// CrowdPawn + AIGrid // Begin
FVector UIDCrowdManager::TakeRelevantAIGridPoint(APawn* InQuerierPawn, bool bCovered)
{
	if (!InQuerierPawn) return FVector::ZeroVector;

	TryFreeAIGridPoints(InQuerierPawn);

	FVector QuerierCrowdPawnLocation = InQuerierPawn->GetActorLocation();

	float MinSquaredDistance = MAX_FLT;

	float CurrentSquaredDistance = NULL;

	FAIGridPointData* RelevantAIGridPointData = nullptr;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (!CrowdPawnAndAIGridPointLinkData->bContinuousPathToAIGridPoint) continue;

		if (CrowdPawnAndAIGridPointLinkData->bCoveredFor != bCovered) continue;

		if (CrowdPawnAndAIGridPointLinkData->SecondVertex->HolderPawn) continue;

		CurrentSquaredDistance = (QuerierCrowdPawnLocation - CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared();

		if (CurrentSquaredDistance < MinSquaredDistance)
		{
			RelevantAIGridPointData = CrowdPawnAndAIGridPointLinkData->SecondVertex;

			MinSquaredDistance = CurrentSquaredDistance;
		}
	}
	if (RelevantAIGridPointData)
	{
		RelevantAIGridPointData->HolderPawn = InQuerierPawn;

		return RelevantAIGridPointData->Vertex;
	}
	else
	{
		return FVector::ZeroVector;
	}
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

bool UIDCrowdManager::TryFreeAIGridPoints(APawn* InQuerierPawn) const
{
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

void UIDCrowdManager::GetPointsBorderingWithCoveredAIGridPoints(const APawn* InQuerierPawn, TArray<FVector>& OutPointArray)
{
	// AIGrid has problems for full check by following method

	const FCrowdPawnAndAIGridPointLinkData* LastAcceptableCrowdPawnAndAIGridPointLinkData = nullptr;

	for (const FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != InQuerierPawn) continue;

		if (LastAcceptableCrowdPawnAndAIGridPointLinkData && CrowdPawnAndAIGridPointLinkData && (LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex - CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared() < FMath::Square(1.3f * Settings->AIGridParams.SpaceBetween))
		{
			if (!LastAcceptableCrowdPawnAndAIGridPointLinkData->bCoveredFrom && CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
			{
				OutPointArray.Add(LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex);

				DrawDebugString(GetWorld(), LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex + FVector(0, 0, 40), TEXT("!"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 4.0f);
			}
			else if (LastAcceptableCrowdPawnAndAIGridPointLinkData->bCoveredFrom && !CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
			{
				OutPointArray.Add(CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex);

				DrawDebugString(GetWorld(), CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex + FVector(0, 0, 40), TEXT("!"), 0, FColor::Red, Settings->AIGridDebugSettings.DrawDebugLifeTime, false, 4.0f);
			}
		}
		LastAcceptableCrowdPawnAndAIGridPointLinkData = CrowdPawnAndAIGridPointLinkData;
	}
}

void UIDCrowdManager::TryUpdateCrowdPawnAndAIGridPointLinkData()
{






	return;
	
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastCrowdPawnAndAIGridPointLinkDataUpdateTime < Settings->CrowdPawnAndAIGridPointLinkDataUpdateDeltaTime) return;

	if (bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess) return;

	if (bIsCrowdPawnAndCrowdPawnLinkDataUpdateInProcess) return; 

	LastCrowdPawnAndAIGridPointLinkDataUpdateTime = WorldTime;

	AsyncCrowdPawnDataArray.Reset(CrowdPawnDataArray.Num());
																																																																	
	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		AsyncCrowdPawnDataArray.Add(*CrowdPawnData);
	}
	AsyncAIGridPointDataArray.Reset(AIGridPointDataArray.Num());

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		AsyncAIGridPointDataArray.Add(*AIGridPointData);
	}
	AsyncCrowdPawnAndAIGridPointLinkDataArray.Reset(CrowdPawnAndAIGridPointLinkDataArray.Num());

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		AsyncCrowdPawnAndAIGridPointLinkDataArray.Add(*CrowdPawnAndAIGridPointLinkData);
	}
	AsyncCrowdPawnAndCrowdPawnLinkDataArray.Reset(CrowdPawnAndCrowdPawnLinkDataArray.Num());

	int32 LinksCount = 0;

	for (int32 i = 0; i < CrowdPawnDataArray.Num(); i++)
	{
		LinksCount = 0;

		for (FCrowdPawnAndAIGridPointLinkData& CrowdPawnAndAIGridPointLinkData : AsyncCrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData.FirstVertex == CrowdPawnDataArray[i])
			{
				CrowdPawnAndAIGridPointLinkData.FirstVertex = &AsyncCrowdPawnDataArray[i];

				LinksCount++;
			}
			if (LinksCount >= AIGridPointDataArray.Num()) break;
		}
		for (FCrowdPawnAndCrowdPawnLinkData& AsyncCrowdPawnAndCrowdPawnLinkData : AsyncCrowdPawnAndCrowdPawnLinkDataArray)
		{
			if (AsyncCrowdPawnAndCrowdPawnLinkData.FirstVertex == CrowdPawnDataArray[i])
			{
				AsyncCrowdPawnAndCrowdPawnLinkData.FirstVertex = &AsyncCrowdPawnDataArray[i];
			}
			else if (AsyncCrowdPawnAndCrowdPawnLinkData.SecondVertex == CrowdPawnDataArray[i])
			{
				AsyncCrowdPawnAndCrowdPawnLinkData.SecondVertex = &AsyncCrowdPawnDataArray[i];
			}
		}
	}
	for (int32 i = 0; i < AIGridPointDataArray.Num(); i++)
	{
		LinksCount = 0;

		for (FCrowdPawnAndAIGridPointLinkData& CrowdPawnAndAIGridPointLinkData : AsyncCrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData.SecondVertex == AIGridPointDataArray[i])
			{
				CrowdPawnAndAIGridPointLinkData.SecondVertex = &AsyncAIGridPointDataArray[i];

				LinksCount++;
			}
			if (LinksCount >= CrowdPawnDataArray.Num()) break;
		}
	}
	bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess = true;

	//CrowdPawnAndAIGridPointLinkDataArrayEditActionArray.Reset();

	//bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions = true;

	//ApplyArrayEditActions<FCrowdPawnAndAIGridPointLinkData>(CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, AsyncCrowdPawnAndAIGridPointLinkDataArray, CrowdPawnAndAIGridPointLinkDataArray);

	//bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions = false;

	bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess = false;

	return;





	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [this]()
	{
		UpdateCrowdPawnAndAIGridPointLinkPathFindingResults();

		UpdateAIGridPointsCoverageFromCrowdPawns();

		UpdateAIGridPointsCoverageForCrowdPawns();

		UpdateAIGridPointBattlefieldZoneTypesForCrowdPawns();

		AsyncTask(ENamedThreads::GameThread, [this]()
		{
			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
			{
				for (int32 i = 0; i < AsyncCrowdPawnAndAIGridPointLinkDataArray.Num(); i++)
				{
					if (AsyncCrowdPawnAndAIGridPointLinkDataArray[i].FirstVertex->Vertex != CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex) continue;

					if (AsyncCrowdPawnAndAIGridPointLinkDataArray[i].SecondVertex->Vertex != CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex) continue;

					AsyncCrowdPawnAndAIGridPointLinkDataArray[i].FirstVertex = CrowdPawnAndAIGridPointLinkData->FirstVertex;

					AsyncCrowdPawnAndAIGridPointLinkDataArray[i].SecondVertex = CrowdPawnAndAIGridPointLinkData->SecondVertex;

					*CrowdPawnAndAIGridPointLinkData = AsyncCrowdPawnAndAIGridPointLinkDataArray[i];

					AsyncCrowdPawnAndAIGridPointLinkDataArray.RemoveAtSwap(i);

					break;
				}
			}
			//ApplyArrayEditActions<FCrowdPawnAndAIGridPointLinkData>(CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, AsyncCrowdPawnAndAIGridPointLinkDataArray, CrowdPawnAndAIGridPointLinkDataArray);

			//bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions = false;

			bIsCrowdPawnAndAIGridPointLinkDataUpdateInProcess = false;
		});
	});
}

void UIDCrowdManager::UpdateCrowdPawnAndAIGridPointLinkPathFindingResults()
{
	UWorld* World = GetWorld();

	FPathFindingQuery Query(World, *NavSystem->GetDefaultNavDataInstance(), FVector::ZeroVector, FVector::ZeroVector);

	Query.SetAllowPartialPaths(false);

	TArray<bool> IsCrowdPawnAndAIGridPointLinkDataUpdatedArray;

	IsCrowdPawnAndAIGridPointLinkDataUpdatedArray.Init(false, AsyncCrowdPawnAndAIGridPointLinkDataArray.Num());

	TArray<FCrowdPawnData*> CapableToReachCurrentCrowdPawnDataArray;

	TArray<FCrowdPawnAndAIGridPointLinkData*> CurrentCrowdPawnAndAIGridPointLinkDataArray;

	FCrowdPawnData* PreviousUsedCrowdPawnData = nullptr;

	bool bNeedPathFinding = false;

	for (FCrowdPawnData& AsyncCrowdPawnData : AsyncCrowdPawnDataArray)
	{
		bNeedPathFinding = false;

		if (PreviousUsedCrowdPawnData)
		{
			for (FCrowdPawnAndCrowdPawnLinkData& AsyncCrowdPawnAndCrowdPawnLinkData : AsyncCrowdPawnAndCrowdPawnLinkDataArray)
			{
				if (AsyncCrowdPawnAndCrowdPawnLinkData.FirstVertex == &AsyncCrowdPawnData && AsyncCrowdPawnAndCrowdPawnLinkData.SecondVertex == PreviousUsedCrowdPawnData)
				{
					bNeedPathFinding = !AsyncCrowdPawnAndCrowdPawnLinkData.bContinuousPathFromSecondToFirst;

					break;
				}
				else if (AsyncCrowdPawnAndCrowdPawnLinkData.SecondVertex == &AsyncCrowdPawnData && AsyncCrowdPawnAndCrowdPawnLinkData.FirstVertex == PreviousUsedCrowdPawnData)
				{
					bNeedPathFinding = !AsyncCrowdPawnAndCrowdPawnLinkData.bContinuousPathFromFirstToSecond;

					break;
				}
			}
		}
		else bNeedPathFinding = true;

		PreviousUsedCrowdPawnData = &AsyncCrowdPawnData;

		CapableToReachCurrentCrowdPawnDataArray.Reset();

		if (bNeedPathFinding)
		{
			Query.StartLocation = AsyncCrowdPawnData.Location;

			for (int32 i = 0; i < AsyncCrowdPawnAndAIGridPointLinkDataArray.Num(); i++)
			{
				if (IsCrowdPawnAndAIGridPointLinkDataUpdatedArray[i]) continue;

				if (AsyncCrowdPawnAndAIGridPointLinkDataArray[i].FirstVertex == &AsyncCrowdPawnData)
				{
					Query.EndLocation = AsyncCrowdPawnAndAIGridPointLinkDataArray[i].SecondVertex->Vertex;

					AsyncCrowdPawnAndAIGridPointLinkDataArray[i].bContinuousPathToAIGridPoint = NavSystem->TestPathSync(Query);

					CurrentCrowdPawnAndAIGridPointLinkDataArray.Add(&AsyncCrowdPawnAndAIGridPointLinkDataArray[i]);

					IsCrowdPawnAndAIGridPointLinkDataUpdatedArray[i] = true;
				}
			}
		}
		for (FCrowdPawnAndCrowdPawnLinkData& AsyncCrowdPawnAndCrowdPawnLinkData : AsyncCrowdPawnAndCrowdPawnLinkDataArray)
		{
			if (AsyncCrowdPawnAndCrowdPawnLinkData.FirstVertex == &AsyncCrowdPawnData)
			{
				if (AsyncCrowdPawnAndCrowdPawnLinkData.bContinuousPathFromSecondToFirst)
				{
					CapableToReachCurrentCrowdPawnDataArray.Add(AsyncCrowdPawnAndCrowdPawnLinkData.SecondVertex);
				}
			}
			else if (AsyncCrowdPawnAndCrowdPawnLinkData.SecondVertex == &AsyncCrowdPawnData)
			{
				if (AsyncCrowdPawnAndCrowdPawnLinkData.bContinuousPathFromFirstToSecond)
				{
					CapableToReachCurrentCrowdPawnDataArray.Add(AsyncCrowdPawnAndCrowdPawnLinkData.SecondVertex);
				}
			}
		}
		if (!CapableToReachCurrentCrowdPawnDataArray.IsEmpty())
		{
			for (int32 i = 0; i < AsyncCrowdPawnAndAIGridPointLinkDataArray.Num(); i++)
			{
				if (IsCrowdPawnAndAIGridPointLinkDataUpdatedArray[i]) continue;

				if (!CapableToReachCurrentCrowdPawnDataArray.Contains(AsyncCrowdPawnAndAIGridPointLinkDataArray[i].FirstVertex)) continue;

				for (FCrowdPawnAndAIGridPointLinkData* CurrentCrowdPawnAndAIGridPointLinkData : CurrentCrowdPawnAndAIGridPointLinkDataArray)
				{
					if (CurrentCrowdPawnAndAIGridPointLinkData->SecondVertex != AsyncCrowdPawnAndAIGridPointLinkDataArray[i].SecondVertex) continue;

					AsyncCrowdPawnAndAIGridPointLinkDataArray[i].bContinuousPathToAIGridPoint = CurrentCrowdPawnAndAIGridPointLinkData->bContinuousPathToAIGridPoint;

					break;
				}
				IsCrowdPawnAndAIGridPointLinkDataUpdatedArray[i] = true;
			}
		}
	}
}

//static TAutoConsoleVariable<float> DebugTraceParams(TEXT("AIGridPoints_CoveredFrom"), 0.0f, TEXT("Description."), ECVF_SetByConsole);

void UIDCrowdManager::UpdateAIGridPointsCoverageFromCrowdPawns()
{
	UWorld* World = GetWorld();

	FVector CrowdPawnViewLocation;

	FCollisionQueryParams CollisionQueryParams = FCollisionQueryParams::DefaultQueryParam;

	int32 UpdatedCoveredFromsNum = 0;

	APawn* PreviousCrowdPawn = nullptr;

	for (FCrowdPawnAndAIGridPointLinkData& CrowdPawnAndAIGridPointLinkData : AsyncCrowdPawnAndAIGridPointLinkDataArray)
	{
		if (PreviousCrowdPawn != CrowdPawnAndAIGridPointLinkData.FirstVertex->Vertex)
		{
			PreviousCrowdPawn = CrowdPawnAndAIGridPointLinkData.FirstVertex->Vertex;

			CrowdPawnViewLocation = CrowdPawnAndAIGridPointLinkData.FirstVertex->ViewLocation;

			CollisionQueryParams.ClearIgnoredActors();

			CollisionQueryParams.AddIgnoredActor(CrowdPawnAndAIGridPointLinkData.FirstVertex->Vertex);
		}
		CrowdPawnAndAIGridPointLinkData.bCoveredFrom = World->LineTraceTestByChannel(CrowdPawnViewLocation, CrowdPawnAndAIGridPointLinkData.SecondVertex->Vertex + FVector(0.0f, 0.0f, 50.f), ECC_OnlyCharacterIgnore, CollisionQueryParams);
	
		//if (CrowdPawnAndAIGridPointLinkData.bCoveredFrom && DebugTraceParams.GetValueOnAnyThread() > 0) DrawDebugLine(World, CrowdPawnViewLocation, CrowdPawnAndAIGridPointLinkData.SecondVertex->Vertex + FVector(0.0f, 0.0f, 50.f), FColor::Orange, false, DebugTraceParams.GetValueOnGameThread(), 0, 1);
	
		/*if (CrowdPawnAndAIGridPointLinkData.bCoveredFrom)
		{
			DrawDebugLine(World, CrowdPawnViewLocation, CrowdPawnAndAIGridPointLinkData.SecondVertex->Vertex + FVector(0.0f, 0.0f, 50.f), FColor::Orange, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 1);
		}*/
	}
}

void UIDCrowdManager::UpdateAIGridPointsCoverageForCrowdPawns()
{
	TArray<FCrowdPawnAndAIGridPointLinkData*> CurrCrowdPawnLinkDataArray;

	CurrCrowdPawnLinkDataArray.Init(nullptr, AsyncAIGridPointDataArray.Num());
	
	int32 CurrPawnIndex = NULL;

	for (const FCrowdPawnData& CrowdPawnData : AsyncCrowdPawnDataArray)
	{
		//if (!CrowdPawnData.bValid) continue;

		CurrPawnIndex = 0;

		for (FCrowdPawnAndAIGridPointLinkData& CrowdPawnAndAIGridPointLinkData : AsyncCrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData.FirstVertex == &CrowdPawnData)
			{
				CrowdPawnAndAIGridPointLinkData.bCoveredFor = true;

				CurrCrowdPawnLinkDataArray[CurrPawnIndex] = &CrowdPawnAndAIGridPointLinkData;

				CurrPawnIndex++;
			}
		}
		for (FCrowdPawnAndAIGridPointLinkData& CrowdPawnAndAIGridPointLinkData : AsyncCrowdPawnAndAIGridPointLinkDataArray)
		{
			if (&CrowdPawnData == CrowdPawnAndAIGridPointLinkData.FirstVertex) continue;

			if (CrowdPawnAndAIGridPointLinkData.FirstVertex->TeamName == CrowdPawnData.TeamName) continue;

			for (int32 i = 0; i < CurrCrowdPawnLinkDataArray.Num(); i++)
			{
				if (!CurrCrowdPawnLinkDataArray[i]->bCoveredFor) continue;

				if (CurrCrowdPawnLinkDataArray[i]->SecondVertex != CrowdPawnAndAIGridPointLinkData.SecondVertex) continue;

				if (!CrowdPawnAndAIGridPointLinkData.bCoveredFrom)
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

	for (FCrowdPawnAndAIGridPointLinkData& CrowdPawnAndAIGridPointLinkData : AsyncCrowdPawnAndAIGridPointLinkDataArray)
	{
		AIGridPoint = CrowdPawnAndAIGridPointLinkData.SecondVertex->Vertex;

		CrowdPawnLocation = CrowdPawnAndAIGridPointLinkData.FirstVertex->Location;

		if ((CrowdPawnLocation - AIGridPoint).SizeSquared() < 64e4)
		{
			CrowdPawnAndAIGridPointLinkData.SetBattlefieldZoneType(World, EBattlefieldZoneType::TeamZone);

			continue;
		}
		CrowdPawnViewDirection = CrowdPawnAndAIGridPointLinkData.FirstVertex->ViewDirection;

		CrowdPawnViewDirection.Z = 0.0f;

		CrowdPawnToAIGridPointDirection = AIGridPoint - CrowdPawnLocation;

		CrowdPawnToAIGridPointDirection.Z = 0.0f;

		CrowdPawnToAIGridPointDirection.Normalize();

		if (FMath::PointDistToLine(AIGridPoint, CrowdPawnViewDirection, CrowdPawnLocation) < 800.0f)
		{
			if ((CrowdPawnViewDirection + CrowdPawnToAIGridPointDirection).SizeSquared() > 1.4f) // Is AIGridPoint ahead of CrowdPawn?
			{
				CrowdPawnAndAIGridPointLinkData.SetBattlefieldZoneType(World, EBattlefieldZoneType::Front);
			}
			else
			{
				CrowdPawnAndAIGridPointLinkData.SetBattlefieldZoneType(World, EBattlefieldZoneType::Rear);
			}
		}
		else
		{
			CrowdPawnAndAIGridPointLinkData.SetBattlefieldZoneType(World, EBattlefieldZoneType::Flank);
		}
	}
}

//void UIDCrowdManager::OnCrowdPawnInvalidity(FCrowdPawnData* InCrowdPawnData)
//{
//	if (InCrowdPawnData->bValid) return;
//
//	DeleteLinksByFirstVertex<FCrowdPawnData, FCrowdPawnAndAIGridPointLinkData*>(InCrowdPawnData, CrowdPawnAndAIGridPointLinkDataArray, [&](int32 InCrowdPawnAndAIGridPointLinkDataIndex)
//	{
//		TryRecordArrayEditAction(bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions, CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::RemoveAtSwap, InCrowdPawnAndAIGridPointLinkDataIndex));
//	});
//}

//void UIDCrowdManager::OnCrowdPawnValidity(FCrowdPawnData* InCrowdPawnData)
//{
//	if (!InCrowdPawnData->bValid) return;
//
//	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
//	{
//		CrowdPawnAndAIGridPointLinkDataArray.Add((MakeLink<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>(InCrowdPawnData, AIGridPointData)));
//	
//		TryRecordArrayEditAction(bNeedRecordCrowdPawnAndAIGridPointLinkDataArrayEditActions, CrowdPawnAndAIGridPointLinkDataArrayEditActionArray, FArrayEditAction(EArrayEditActionType::Add, CrowdPawnAndAIGridPointLinkDataArray.Num() - 1));
//	}
//}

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
// CrowdPawn + AIGrid // End

// CrowdTeam + CrowdPawn // Begin
void UIDCrowdManager::TryUpdateCrowdTeamContactData(APawn* InQuerierPawn, APawn* InContactCrowdPawn)
{
	if (TScriptInterface<ITeamInterface> TeamInterface = InQuerierPawn)
	{
		FName QuerierTeamName = TeamInterface->GetTeamIdentity().TeamName;

		for (FCrowdTeamAndCrowdPawnLinkData* CrowdTeamAndCrowdPawnLinkData : CrowdTeamAndCrowdPawnLinkDataArray)
		{
			if (CrowdTeamAndCrowdPawnLinkData->FirstVertex->Vertex == QuerierTeamName && CrowdTeamAndCrowdPawnLinkData->SecondVertex->Vertex == InContactCrowdPawn)
			{
				CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocation = InContactCrowdPawn->GetActorLocation();

				CrowdTeamAndCrowdPawnLinkData->CrowdPawnLastPerceivedLocationRecordTime = GetWorld()->GetTimeSeconds();

				break;
			}
		}
	}
}

bool UIDCrowdManager::GetRelevantPerceivedEnemyLastLocation(APawn* InQuerierPawn, FVector& OutLocation, float& OutLocationAge)
{
 	bool bFound = false;

	UWorld* World = GetWorld();

	double WorldTime = World->GetTimeSeconds();

	OutLocationAge = MAX_FLT;

	bool bPreviousOpened = false;

	if (TScriptInterface<ITeamInterface> TeamInterface = InQuerierPawn)
	{
		FVector QuerierPawnLocation = InQuerierPawn->GetActorLocation();

		FName QuerierTeamName = TeamInterface->GetTeamIdentity().TeamName;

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
// CrowdTeam + CrowdPawn // End

// Tactics // Begin
void UIDCrowdManager::AddTactic(TSubclassOf<AIDTacticMeta>& InTacticClass)
{
	FActorSpawnParameters ActorSpawnParameters;

	AIDTacticMeta* NewTacticMeta = Cast<AIDTacticMeta>(GetWorld()->SpawnActor(InTacticClass));

	if (!NewTacticMeta) return;

	TacticMetaArray.Add(NewTacticMeta);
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

AIDTacticMeta* UIDCrowdManager::GetRelevantTacticForCrowdPawn(FCrowdPawnData* InCrowdPawnData, TArray<AIDTacticMeta*> IgnoringTacticMetaArray)
{
	AIDTacticMeta* RelevantTacticMeta = nullptr;

	float CurrentTacticRelevance = NULL;

	float MaxTacticRelevance = 0.0f;

	TArray<AIDTacticMeta*> RelevantTacticMetaArray;

	for (AIDTacticMeta* TacticMeta : TacticMetaArray)
	{
		if (IgnoringTacticMetaArray.Contains(TacticMeta)) continue;

		if (!TacticMeta->IsAllowedFollowerTeam(InCrowdPawnData->TeamName)) continue;

		if (!TacticMeta->IsCurrentlyAllowedForPawn(InCrowdPawnData->Vertex)) continue;

		if (TacticMeta->IsTacticGoalAchievedForPawn(InCrowdPawnData->Vertex)) continue;

		CurrentTacticRelevance = TacticMeta->GetTacticRelevanceForPawn(InCrowdPawnData->Vertex);

		if (CurrentTacticRelevance < Settings->MinTacticRelevanceForFollow) continue;

		if (CurrentTacticRelevance > MaxTacticRelevance)
		{
			RelevantTacticMeta = TacticMeta;

			MaxTacticRelevance = CurrentTacticRelevance;
		}
	}
	return RelevantTacticMeta;
}

void UIDCrowdManager::TryChangeTacticsForCrowdPawns()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastChangeTacticsForCrowdPawnsTime < Settings->TryChangeTacticsForCrowdPawnsDeltaTime) return;

	LastChangeTacticsForCrowdPawnsTime = WorldTime;

	TArray<AIDTacticMeta*> RelevantTacticMetaForCrowdPawnArray;

	TArray<AIDTacticMeta*> IgnoringTacticMetaArray;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		RelevantTacticMetaForCrowdPawnArray.Add(GetRelevantTacticForCrowdPawn(CrowdPawnData, IgnoringTacticMetaArray));
	}
	int32 CurrentTacticNum = 0;

	bool bEnoughFollowerPawns = false;

	bool bTooManyFollowerPawns = false;

	int32 CurrentTacticMinFollowerPawnsNum = NULL;

	int32 CurrentTacticMaxFollowerPawnsNum = NULL;

	for (AIDTacticMeta* CurrentTacticMeta : TacticMetaArray)
	{
		bEnoughFollowerPawns = false;

		CurrentTacticMinFollowerPawnsNum = CurrentTacticMeta->GetMinFollowerPawnsNum();

		CurrentTacticMaxFollowerPawnsNum = CurrentTacticMeta->GetMaxFollowerPawnsNum();

		for (int32 i = 0; i < RelevantTacticMetaForCrowdPawnArray.Num(); i++)
		{
			CurrentTacticNum = 0;

			if (RelevantTacticMetaForCrowdPawnArray[i] == CurrentTacticMeta)
			{
				CurrentTacticNum++;
			}
			if (!bEnoughFollowerPawns && CurrentTacticNum >= CurrentTacticMinFollowerPawnsNum)
			{
				bEnoughFollowerPawns = true;
			}
			if (!bTooManyFollowerPawns && CurrentTacticNum > CurrentTacticMaxFollowerPawnsNum)
			{
				IgnoringTacticMetaArray.Add(CurrentTacticMeta);

				bTooManyFollowerPawns = true;
			}
			if (bTooManyFollowerPawns)
			{
				RelevantTacticMetaForCrowdPawnArray[i] = GetRelevantTacticForCrowdPawn(CrowdPawnDataArray[i], IgnoringTacticMetaArray);
			}
		}
		if (!bEnoughFollowerPawns)
		{
			IgnoringTacticMetaArray.Add(CurrentTacticMeta);

			for (int32 i = 0; i < RelevantTacticMetaForCrowdPawnArray.Num(); i++)
			{
				if (RelevantTacticMetaForCrowdPawnArray[i] == CurrentTacticMeta)
				{
					RelevantTacticMetaForCrowdPawnArray[i] = GetRelevantTacticForCrowdPawn(CrowdPawnDataArray[i], IgnoringTacticMetaArray);
				}
			}
		}
	}
	FTacticProcessData* RelevantTacticProcess = nullptr;

	FTacticProcessAndCrowdPawnLinkData* CurrentCrowdPawnLinkData = nullptr;
	
	for (int32 i = 0; i < CrowdPawnDataArray.Num(); i++)
	{
		if (RelevantTacticMetaForCrowdPawnArray[i])
		{
			for (FTacticProcessData* TacticProcessData : TacticProcessDataArray)
			{
				if (TacticProcessData->Vertex == RelevantTacticMetaForCrowdPawnArray[i])
				{
					RelevantTacticProcess = TacticProcessData;

					break;
				}
			}
			if (!RelevantTacticProcess)
			{
				TacticProcessDataArray.Add(RelevantTacticProcess = new FTacticProcessData(RelevantTacticMetaForCrowdPawnArray[i]));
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
			if (TacticTask->TacticMeta != TacticProcessData->Vertex) continue;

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
				if (TacticTaskArray[i]->TacticMeta != TacticProcessData->Vertex) continue;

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

	if (WorldTime - LastTryGenerateTacticTaskTime < Settings->GenerateTacticTaskTryDeltaTime) return;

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

bool UIDCrowdManager::IsPawnFollowThisTactic(APawn* InPawn, AIDTacticMeta* InTacticMeta)
{
	for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
	{
		if (TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex == InPawn)
		{
			return TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex == InTacticMeta;
		}
	}
	return false;
}
// Tactics // End

// CrowdPawn + Tactics // Begin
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
// CrowdPawn + Tactics // End

// CrowdPawn + CrowdPawn // Begin
//void UIDCrowdManager::TryUpdateCrowdPawnAndCrowdPawnLinkData()
//{
//	float WorldTime = GetWorld()->GetTimeSeconds();
//
//	if (WorldTime - LastCrowdPawnAndCrowdPawnLinkDataUpdateTime < Settings->TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaTime) return;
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
// CrowdPawn + CrowdPawn // End
