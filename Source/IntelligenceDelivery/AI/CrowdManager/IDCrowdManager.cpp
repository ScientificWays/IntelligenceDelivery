// Scientific Ways

#include "IDCrowdManager.h"

#include "IDCrowdManagerSettings.h"
#include "AI/Tactics/TacticSettingTypes.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"
#include "Framework/Analyst.h"
#include "Framework/IDGraphStructureHelpers.h"

#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"
#include "AI/Tactics/IDTactic.h"

#include "Interfaces/CenterActorInterface.h"

//DEFINE_LOG_CATEGORY(IDCrowdManagerLogCategory);

FCrowdPawnData::FCrowdPawnData() : FCrowdPawnData(nullptr, FName()) {}

FCrowdPawnData::FCrowdPawnData(APawn* InPawn, FName InTeamName) : FVertexData(InPawn), TeamName(InTeamName)
{
	//bValid = true;

	CreationTime = InPawn->GetWorld()->GetTimeSeconds();
	
	NavAgentProperties = InPawn ? InPawn->GetNavAgentPropertiesRef() : FNavAgentProperties::DefaultProperties;
}

// Base
UIDCrowdManager::UIDCrowdManager()
{
	// Base
	NewSettings = nullptr;

	Settings = Cast<AIDCrowdManagerSettings>(AIDCrowdManagerSettings::StaticClass()->GetDefaultObject());

	PreviousSettings = nullptr;
	// ~Base

	// Debug
	LastDrawAIGridDebugTime = FMath::RandRange(1.0f, 10.0f);

	DebugContextPawn = nullptr;
	// ~Debug
	
	// CrowdTeam
	CrowdTeamDataArray.Reserve(3);

	//bNeedRecordCrowdTeamDataArrayEditActions = false;
	// ~CrowdTeam

	// CrowdPawn
	CrowdPawnDataArray.Reserve(100);

	PendingToDeleteCrowdPawnDataNum = 0;
	// ~CrowdPawn

	// CrowdPawn + AIGrid
	LastNewAIGridCenterUpdateTime = 0.0;

	LastAIGridRegenerationTime = FMath::RandRange(0.0f, 10.0f);

	AIGridCenter = FVector(MIN_flt);

	LastUsedIDCrowdManagerSettings = nullptr;

	PendingToAddAIGridPointArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	AIGridPointDataArray.Reserve(Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	PendingToDeleteAIGridPointDataNum = 0;

	CrowdPawnAndAIGridPointLinkDataArray.Reserve(100 * Settings->AIGridParams.GridSizeSquared * Settings->AIGridParams.MaxPointsNumPerTrace);

	PendingToDeleteCrowdPawnAndAIGridPointLinkDataNum = 0;

	NavPathQueryDelegate = FNavPathQueryDelegate::CreateLambda([this](int32 InQueryID, ENavigationQueryResult::Type InNavigationQueryResult, const FNavPathSharedPtr& InPath)
	{
		RecordCrowdPawnAndAIGridPointLinkData_PathFindingResult(InQueryID, InNavigationQueryResult, InPath);
	});

	
	//ReceivedCrowdPawnAndAIGridPointLinkDataPathFindingResultsNum = 0;
	// ~CrowdPawn + AIGrid

	// CrowdTeam + CrowdPawn
	PendingToDeleteCrowdTeamAndCrowdPawnLinkDataNum = 0;
	// ~CrowdTeam + CrowdPawn

	PendingToDeleteTacticProcessAndCrowdPawnLinkDataNum = 0;
}

void UIDCrowdManager::RequestSetup(AIDCrowdManagerSettings* InSettings)
{
	check(InSettings);

	NewSettings = InSettings;
}

void UIDCrowdManager::OnNavDataRegistered(ANavigationData& InNavData) // UCrowdManagerBase
{
	Super::OnNavDataRegistered(InNavData);

	NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());

	check(NavSystem);
}

void UIDCrowdManager::Tick(float InDeltaSeconds)
{
	Super::Tick(InDeltaSeconds);

	TrySetup();

	double WorldTime = GetWorld()->GetTimeSeconds();

	TryDrawAIGridDebug();

	TryCreateAndAddCrowdPawnData();

#if WITH_RECAST

	if (DetourCrowd && !CrowdPawnDataArray.IsEmpty())
	{
		int32 NumActive = DetourCrowd->cacheActiveAgents();

		if (NumActive > 0)
		{
			TryUpdateCrowdPawnData();

			TryDeletePendingCrowdTeamAndCrowdPawnLinkData();

			TryDeletePendingCrowdPawnAndAIGridPointLinkData();

			TryDeletePendingAIGridPointData();

			TryUpdateNewAIGridCenter();

			TryCreateAndAddAIGridPointData();

			TryAddPendingCrowdPawnAndAIGridPointLinkData();

			// CrowdPawnAndAIGridPointLinkData PathFindingResult update

			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
			{
				FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_PathFindingResult(CrowdPawnAndAIGridPointLinkData);

				if (CrowdPawnAndAIGridPointLinkData->bPathFindingResultPendingToUpdate)
				{
					if (RequestUpdateCrowdPawnAndAIGridPointLinkData_PathFindingResult(CrowdPawnAndAIGridPointLinkData))
					{
						CrowdPawnAndAIGridPointLinkData->bPathFindingResultPendingToUpdate = false;

						CrowdPawnAndAIGridPointLinkData->PathFindingResultLastUpdateTime = WorldTime;
					}
				}
			}

			// CrowdPawnAndAIGridPointLinkData bCoveredFor update
			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
			{
				FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFor(CrowdPawnAndAIGridPointLinkData);
			}
			RequestUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFor();

			// CrowdPawnAndAIGridPointLinkData bCoveredFrom update
			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
			{
				FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFrom(CrowdPawnAndAIGridPointLinkData);
			}
			RequestUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFrom();

			// CrowdPawnAndAIGridPointLinkData BattlefieldZoneType update
			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
			{
				FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_BattlefieldZoneType(CrowdPawnAndAIGridPointLinkData);

				if (CrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypePendingToUpdate)
				{
					if (RequestUpdateCrowdPawnAndAIGridPointLinkData_BattlefieldZoneType(CrowdPawnAndAIGridPointLinkData))
					{
						CrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypePendingToUpdate = false;

						CrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime = WorldTime;
					}
				}
			}
			TryDeletePendingTacticProcessAndCrowdPawnLinkData();

			TryGenerateTacticTasks();

			RequestAIGridRegeneration();

			TryDeletePendingCrowdPawnData();

			TryDeletePendingTacticProcessAndCrowdPawnLinkData();
		}
	}
#endif // WITH_RECAST
}

void UIDCrowdManager::TrySetup()
{
	if (!NewSettings) return;

	if (SettingsMutex.IsLocked()) return;

	if (Settings == NewSettings) return;

	PreviousSettings = Settings;

	Settings = NewSettings;
}
// ~Base

// Debug
void UIDCrowdManager::/* CHECK FOR MUTEXES */TryDrawAIGridDebug()
{
	UWorld* World = GetWorld();

	if (World->GetTimeSeconds() - Settings->AIGridDebugSettings.DrawDebugLifeTime < LastDrawAIGridDebugTime) return;

	LastDrawAIGridDebugTime = World->GetTimeSeconds();

	if (Settings->AIGridDebugSettings.bDrawPenetratingTracesVolume)
	{
		FVector Start = AIGridCenter + FVector(Settings->AIGridParams.SquareSize / 2, -Settings->AIGridParams.SquareSize / 2, Settings->AIGridParams.PenetratingTraceLength / 2);

		FVector End = Start + FVector(0.f, 0.f, -Settings->AIGridParams.PenetratingTraceLength);

		float Width = Settings->AIGridParams.SquareSize;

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
				if (AIGridPointData->VertexMutex.IsReadingAllowed()) DrawDebugBox(World, AIGridPointData->Vertex, AIGridPointExtent, Settings->AIGridDebugSettings.ShowPureGridColor, false, Settings->AIGridDebugSettings.DrawDebugLifeTime, 0, 5.0f);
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
						if (CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed())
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
				for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
				{
					if (GEngine)
					{
						GEngine->AddOnScreenDebugMessage(0, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.CoveredAIGridPointColor, TEXT("Covered AIGridPoint from ContextPawn"));
						GEngine->AddOnScreenDebugMessage(1, Settings->AIGridDebugSettings.DrawDebugLifeTime, Settings->AIGridDebugSettings.UncoveredAIGridPointColor, TEXT("Uncovered AIGridPoint from ContextPawn"));
					}
					if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex == DebugContextPawn)
					{
						if (!CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) continue;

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
				if (!CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) continue;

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
			if (!AIGridPointData->VertexMutex.IsReadingAllowed()) continue;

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
			if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->LocationMutex.IsReadingAllowed()) continue;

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

		EnemyTeamCenterLocation = GetCrowdPawnsMeetingCenter(CrowdTeamData->Vertex);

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

void UIDCrowdManager::DeleteCrowdTeamData(const FName& InTeamName)
{
	for (int32 i = 0; i < CrowdTeamDataArray.Num(); i++)
	{
		if (CrowdTeamDataArray[i]->Vertex == InTeamName)
		{
			delete CrowdTeamDataArray[i];

			CrowdTeamDataArray.RemoveAtSwap(i);

			break;
		}
	}
	CrowdTeamDataMap.Remove(InTeamName);
}
// ~CrowdTeam

// CrowdPawn
void UIDCrowdManager::RequestAddCrowdPawn(APawn* InPawn)
{
	if (InPawn && !InPawn->IsPendingKillPending()) PendingToAddCrowdPawnArray.Add(InPawn);
}

void UIDCrowdManager::RequestRemoveCrowdPawn(APawn* InPawn)
{
	if (InPawn && !InPawn->IsPendingKillPending())
	{
		if (FCrowdPawnData* CrowdPawnData = GetEditableCrowdPawnData(InPawn))
		{
			RequestDeleteCrowdPawnData(CrowdPawnData);
		}
	}
}

TArray<FCrowdPawnData*>& UIDCrowdManager::GetCrowdPawnDataArray()
{
	return CrowdPawnDataArray;
}

const FCrowdPawnData* UIDCrowdManager::GetCrowdPawnData(const APawn* InPawn)
{
	return GetEditableCrowdPawnData(InPawn);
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

double UIDCrowdManager::GetCrowdPawnCreationTime(APawn* InPawn)
{
	if (InPawn && !InPawn->IsPendingKillPending())
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (CrowdPawnData->Vertex == InPawn)
			{
				return CrowdPawnData->CreationTime;
			}
		}
	}
	return MAX_dbl;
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

bool UIDCrowdManager::IsCrowdPawnInCover(APawn* InPawn, TArray<FVector>& InSpecificLocationArray)
{
	UWorld* World = GetWorld();

	FVector QuerierLocation = InPawn->GetActorLocation();

	for (FVector& SpecificLocation : InSpecificLocationArray)
	{
		if (!World->LineTraceTestByChannel(SpecificLocation, InPawn->GetActorLocation(), ECC_OnlyCharacterIgnore)) return false;
	}
	if (TScriptInterface<ITeamInterface> QuerierTeamInterface = InPawn)
	{
		const FName& OwnerTeamName = QuerierTeamInterface->GetTeamName();

		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (CrowdPawnData->TeamName == OwnerTeamName) continue;

			if (!CrowdPawnData->LocationMutex.IsReadingAllowed()) continue;

			if (!World->LineTraceTestByChannel(CrowdPawnData->Location, QuerierLocation, ECC_OnlyCharacterIgnore)) return false;
		}
	}
	return true;
}

void UIDCrowdManager::TryCreateAndAddCrowdPawnData()
{
	if (PendingToAddCrowdPawnArray.IsEmpty()) return;

	//UE_LOG(IDCrowdManagerLogCategory, Display, TEXT("Adding %d new crowd pawns started"), PendingToAddCrowdPawnArray.Num());

	FCrowdPawnData* NewCrowdPawnData = nullptr;

	FCrowdTeamData** AccordingCrowdTeamData = nullptr;

	FCrowdTeamData* NewCrowdTeamData = nullptr;

	for (APawn* PendingToAddCrowdPawn : PendingToAddCrowdPawnArray)
	{
		if (TScriptInterface<ITeamInterface> TeamInterface = PendingToAddCrowdPawn)
		{
			if (!PendingToAddCrowdPawn || PendingToAddCrowdPawn->IsPendingKillPending()) continue;

			if (CrowdPawnDataMap.Contains(PendingToAddCrowdPawn)) continue;

			FName TeamName = TeamInterface->GetTeamIdentity().TeamName;

			if (TeamName == FDefaultTeamNames::Spectators) continue;

			NewCrowdPawnData = new FCrowdPawnData(PendingToAddCrowdPawn, TeamName);

			CrowdPawnDataArray.Add(NewCrowdPawnData);

			CrowdPawnDataMap.Add(PendingToAddCrowdPawn, NewCrowdPawnData);

			AccordingCrowdTeamData = CrowdTeamDataMap.Find(TeamName);

			if (!AccordingCrowdTeamData)
			{
				NewCrowdTeamData = new FCrowdTeamData(TeamName);
				
				CrowdTeamDataArray.Add(NewCrowdTeamData);

				CrowdTeamDataMap.Add(TeamName, NewCrowdTeamData);
			}
			for (FCrowdTeamData* CrowdTeamData : CrowdTeamDataArray)
			{
				CrowdTeamAndCrowdPawnLinkDataArray.Add(UIDGraphStructureFunctionLibrary::CreateLinkData<FCrowdTeamAndCrowdPawnLinkData, FCrowdTeamData, FCrowdPawnData>(CrowdTeamData, NewCrowdPawnData));
			}
			for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
			{
				PendingToAddCrowdPawnAndAIGridPointLinkDataArray.Add(UIDGraphStructureFunctionLibrary::CreateLinkData<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>(NewCrowdPawnData, AIGridPointData));
			}
		}
	}
	PendingToAddCrowdPawnArray.Reset();

	//UE_LOG(IDCrowdManagerLogCategory, Display, TEXT("Adding %d new crowd pawns completed"), PendingToAddCrowdPawnArray.Num());
}

void UIDCrowdManager::RequestDeleteCrowdPawnData(FCrowdPawnData* InCrowdPawnData)
{
	if (!InCrowdPawnData->bPendingToDelete)
	{
		PendingToDeleteCrowdPawnDataNum++;

		InCrowdPawnData->bPendingToDelete = true;

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
		{
			if (CrowdPawnAndAIGridPointLinkData->FirstVertex == InCrowdPawnData)
			{
				RequestDeleteCrowdPawnAndAIGridPointLinkData(CrowdPawnAndAIGridPointLinkData);
			}
		}
		for (FCrowdTeamAndCrowdPawnLinkData* CrowdTeamAndCrowdPawnLinkData : CrowdTeamAndCrowdPawnLinkDataArray)
		{
			if (CrowdTeamAndCrowdPawnLinkData->SecondVertex == InCrowdPawnData)
			{
				RequestDeleteCrowdTeamAndCrowdPawnLinkData(CrowdTeamAndCrowdPawnLinkData);
			}
		}
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (TacticProcessAndCrowdPawnLinkData->SecondVertex == InCrowdPawnData)
			{
				RequestDeleteTacticProcessAndCrowdPawnLinkData(TacticProcessAndCrowdPawnLinkData);
			}
		}
		TryDeleteTacticTaskByExecutorPawn(InCrowdPawnData->Vertex);
	}
}

void UIDCrowdManager::TryDeletePendingCrowdPawnData()
{
	if (PendingToDeleteCrowdPawnDataNum == 0) return;

	//UE_LOG(IDCrowdManagerLogCategory, Display, TEXT("Removing crowd pawns started"));

	FCrowdPawnData* CrowdPawnDataToDelete = nullptr;

	bool bDeleteTeamData = true;

	for (int32 i = 0; i < CrowdPawnDataArray.Num(); i++)
	{
		bDeleteTeamData = true;

		CrowdPawnDataToDelete = CrowdPawnDataArray[i];

		if (CrowdPawnDataToDelete->bPendingToDelete && CrowdPawnDataToDelete->LinksNum == 0 && CrowdPawnDataToDelete->MutedFieldsNum == 0)
		{
			CrowdPawnDataArray.RemoveAtSwap(i);

			i--;

			for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
			{
				if (CrowdPawnData->TeamName == CrowdPawnDataToDelete->TeamName)
				{
					bDeleteTeamData = false;

					break;
				}
			}
			if (bDeleteTeamData) DeleteCrowdTeamData(CrowdPawnDataToDelete->TeamName);

			delete CrowdPawnDataArray[i];

			PendingToDeleteCrowdPawnDataNum--;
		}
	}
	//UE_LOG(IDCrowdManagerLogCategory, Display, TEXT("Removing crowd pawns completed"));
}

void UIDCrowdManager::TryUpdateCrowdPawnData()
{
	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->Vertex || CrowdPawnData->Vertex->IsPendingKillPending())
		{
			RequestDeleteCrowdPawnData(CrowdPawnData);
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
FVector UIDCrowdManager::GetNearestAIGridPointOpenedForPoint(const FVector& InPoint, const APawn* InContextPawn, bool const bUntakenOnly)
{
	if (FAIGridPointData* AIGridPointData = GetNearestAIGridPointDataOpenedForPointInRadius(InPoint, InContextPawn, InPoint, MAX_FLT, bUntakenOnly))
	{
		return AIGridPointData->Vertex;
	}
	check(false);

	return FVector::ZeroVector;
}

FVector UIDCrowdManager::TakeNearestAIGridPointOpenedForPoint(const FVector InPoint, APawn* InContextPawn)
{
	TryFreeAIGridPoints(InContextPawn);

	if (FAIGridPointData* AIGridPointData = GetNearestAIGridPointDataOpenedForPointInRadius(InPoint, InContextPawn, InPoint, MAX_FLT))
	{
		AIGridPointData->HolderPawn = InContextPawn;

		return AIGridPointData->Vertex;
	}
	check(false);

	return FVector::ZeroVector;
}

FVector UIDCrowdManager::TakeNearestAIGridPointOpenedForPointInRadius(const FVector InPoint, APawn* InContextPawn, const FVector InCenterLocation, const float InRadius)
{
	TryFreeAIGridPoints(InContextPawn);

	if (FAIGridPointData* AIGridPointData = GetNearestAIGridPointDataOpenedForPointInRadius(InPoint, InContextPawn, InCenterLocation, InRadius))
	{
		AIGridPointData->HolderPawn = InContextPawn;

		return AIGridPointData->Vertex;
	}
	check(false);

	return FVector::ZeroVector;
}

FAIGridPointData* UIDCrowdManager::GetNearestAIGridPointDataOpenedForPointInRadius(const FVector InPoint, const APawn* InContextPawn, const FVector InCenterLocation, const float InRadius, const bool bUntakenOnly)
{
	UWorld* World = GetWorld();

	float CurrSquaredDistance = NULL;

	float MinSquaredDistance = MAX_FLT;

	FAIGridPointData* OutAIGridPointData = nullptr;

	FVector ContextPawnLocation = InContextPawn->GetActorLocation();

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		if (!AIGridPointData->VertexMutex.IsReadingAllowed()) continue;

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

// CrowdPawn + AIGrid
FVector UIDCrowdManager::TakeRelevantAIGridPoint(APawn* InContextPawn, const bool bCoveredFor)
{
	check(InContextPawn);

	TryFreeAIGridPoints(InContextPawn);

	float MinPathLength = MAX_FLT;

	float CurrentPathLength = NULL;

	FAIGridPointData* RelevantAIGridPointData = nullptr;

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != InContextPawn) continue;

		if (!CrowdPawnAndAIGridPointLinkData->PathFindingResultMutex.IsReadingAllowed()) continue;

		if (!CrowdPawnAndAIGridPointLinkData->PathFindingResult.IsSuccessful()) continue;

		if (!CrowdPawnAndAIGridPointLinkData->CoveredForMutex.IsReadingAllowed()) continue;

		if (CrowdPawnAndAIGridPointLinkData->bCoveredFor != bCoveredFor) continue;

		if (!CrowdPawnAndAIGridPointLinkData->SecondVertex->HolderPawnMutex.IsReadingAllowed()) continue;

		if (CrowdPawnAndAIGridPointLinkData->SecondVertex->HolderPawn) continue;

		CurrentPathLength = CrowdPawnAndAIGridPointLinkData->PathFindingResult.Path.Get()->GetLength();

		if (CurrentPathLength < MinPathLength)
		{
			RelevantAIGridPointData = CrowdPawnAndAIGridPointLinkData->SecondVertex;

			MinPathLength = CurrentPathLength;
		}
	}
	if (RelevantAIGridPointData && RelevantAIGridPointData->VertexMutex.IsReadingAllowed())
	{
		RelevantAIGridPointData->HolderPawn = InContextPawn;

		return RelevantAIGridPointData->Vertex;
	}
	else return InContextPawn->GetActorLocation();
}

void UIDCrowdManager::GetAIGridPointsTakenByPawn(APawn* InPawn, TArray<FVector>& OutAIGridPointArray) const
{
	OutAIGridPointArray.Reset();

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		if (AIGridPointData->HolderPawnMutex.IsReadingAllowed() && AIGridPointData->HolderPawn == InPawn)
		{
			if (!AIGridPointData->VertexMutex.IsReadingAllowed()) continue;

			OutAIGridPointArray.Add(AIGridPointData->Vertex);
		}
	}
}

bool UIDCrowdManager::TryFreeAIGridPoints(const APawn* InQuerierPawn)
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

const TArray<FCrowdPawnAndAIGridPointLinkData*>* UIDCrowdManager::TryGetCrowdPawnAndAIGridPointLinks()
{
	return &CrowdPawnAndAIGridPointLinkDataArray;
}

APawn* UIDCrowdManager::GetNearestToLocationCrowdPawn(FVector InLocation)
{
	float CurrentSquaredDistance = NULL;

	float MinSquaredDistance = MAX_FLT;

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->LocationMutex.IsReadingAllowed()) continue;

		CurrentSquaredDistance = (CrowdPawnData->Location - InLocation).SizeSquared();

		if (CurrentSquaredDistance < MinSquaredDistance)
		{
			MinSquaredDistance = CurrentSquaredDistance;

			return CrowdPawnData->Vertex;
		}
	}
	return nullptr;
}

void UIDCrowdManager::GetPointsBorderingWithCoveredAIGridPoints(const APawn* InContextPawn, TArray<FVector>& OutPointArray)
{
	const FCrowdPawnAndAIGridPointLinkData* LastAcceptableCrowdPawnAndAIGridPointLinkData = nullptr;

	float CheckSquaredRadius = FMath::Square(1.3f * Settings->AIGridParams.SpaceBetween);

	for (const FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != InContextPawn) continue;

		if (LastAcceptableCrowdPawnAndAIGridPointLinkData && CrowdPawnAndAIGridPointLinkData && (LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex - CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared() < CheckSquaredRadius)
		{
			if (!LastAcceptableCrowdPawnAndAIGridPointLinkData->bCoveredFrom && CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
			{
				OutPointArray.Add(LastAcceptableCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex);
			}
			else if (LastAcceptableCrowdPawnAndAIGridPointLinkData->bCoveredFrom && !CrowdPawnAndAIGridPointLinkData->bCoveredFrom)
			{
				OutPointArray.Add(CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex);
			}
		}
		LastAcceptableCrowdPawnAndAIGridPointLinkData = CrowdPawnAndAIGridPointLinkData;
	}
}

void UIDCrowdManager::TryUpdateNewAIGridCenter()
{
	const AIDCrowdManagerSettings* IDCrowdManagerSettings = Settings;

	float WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - LastNewAIGridCenterUpdateTime < IDCrowdManagerSettings->NewAIGridCenterUpdateDeltaSeconds) return;

	LastNewAIGridCenterUpdateTime = WorldTime;

	NewAIGridCenter = GetCrowdPawnsMeetingCenter();

	double ReminderByX = static_cast<int32>(NewAIGridCenter.X - AIGridCenter.X) % static_cast<int32>(IDCrowdManagerSettings->AIGridParams.SpaceBetween);

	double ReminderByY = static_cast<int32>(NewAIGridCenter.Y - AIGridCenter.Y) % static_cast<int32>(IDCrowdManagerSettings->AIGridParams.SpaceBetween);

	NewAIGridCenter.X = ReminderByX > 0 ? NewAIGridCenter.X - ReminderByX : NewAIGridCenter.X + ReminderByX;

	NewAIGridCenter.Y = ReminderByY > 0 ? NewAIGridCenter.Y - ReminderByY : NewAIGridCenter.Y + ReminderByY;
}

bool UIDCrowdManager::RequestAIGridRegeneration()
{
	float WorldTimeSeconds = GetWorld()->GetTimeSeconds();

	if (!SettingsMutex.IsReadingAllowed()) return false;

	const AIDCrowdManagerSettings* IDCrowdManagerSettings = Settings;

	if ((WorldTimeSeconds - LastAIGridRegenerationTime) < IDCrowdManagerSettings->AIGridRegenerationMinDeltaSeconds) return false;

	if ((NewAIGridCenter - AIGridCenter).SizeSquared() < FMath::Square(IDCrowdManagerSettings->MinCenterDisplacementToAIGridRegeneration)) return false;

	const AIDCrowdManagerSettings* IDCrowdManagerPreviousSettings = GetPreviousSettings();

	for (FAIGridPointData* AIGridPointData : AIGridPointDataArray)
	{
		if (!AIGridPointData->VertexMutex.IsReadingAllowed()) continue;

		if (abs(AIGridPointData->Vertex.X - NewAIGridCenter.X) <= (IDCrowdManagerSettings->AIGridParams.SquareSize / 2)) continue;

		if (abs(AIGridPointData->Vertex.Y - NewAIGridCenter.Y) <= (IDCrowdManagerSettings->AIGridParams.SquareSize / 2)) continue;

		if (abs(AIGridPointData->Vertex.Z - NewAIGridCenter.Z) <= (IDCrowdManagerSettings->AIGridParams.PenetratingTraceLength / 2)) continue;

		RequestDeleteAIGridPointData(AIGridPointData);
	}
	FVector OldAIGridCenter = AIGridCenter;

	AIGridCenter = NewAIGridCenter;

	SettingsMutex.LockForReadOnly();

	//UE_LOG(IDCrowdManagerLogCategory, Display, TEXT("AIGrid regeneration started"));

	AsyncTask(ENamedThreads::AnyNormalThreadNormalTask, [this, IDCrowdManagerPreviousSettings, IDCrowdManagerSettings, OldAIGridCenter]()
	{
		UWorld* World = GetWorld();

		FVector FirstTraceStartLocation = AIGridCenter + FVector(IDCrowdManagerSettings->AIGridParams.SquareSize / 2, -IDCrowdManagerSettings->AIGridParams.SquareSize / 2, IDCrowdManagerSettings->AIGridParams.PenetratingTraceLength / 2);

		FVector TraceStartLocation = FirstTraceStartLocation;

		FVector TraceEndLocation = FirstTraceStartLocation;

		TArray<FHitResult> HitResultArray;

		for (int32 x = 0; x < IDCrowdManagerSettings->AIGridParams.GridSize; x++)
		{
			for (int32 y = 0; y < IDCrowdManagerSettings->AIGridParams.GridSize; y++)
			{
				HitResultArray.Reset();

				TraceStartLocation.X = FirstTraceStartLocation.X - x * IDCrowdManagerSettings->AIGridParams.SpaceBetween;

				TraceStartLocation.Y = FirstTraceStartLocation.Y + y * IDCrowdManagerSettings->AIGridParams.SpaceBetween;

				if (LastUsedIDCrowdManagerSettings && (abs(TraceStartLocation.X - OldAIGridCenter.X) <= (LastUsedIDCrowdManagerSettings->AIGridParams.SquareSize / 2) || abs(TraceStartLocation.Y - OldAIGridCenter.Y) <= (LastUsedIDCrowdManagerSettings->AIGridParams.SquareSize / 2))) continue;

				TraceEndLocation = TraceStartLocation + FVector(0.f, 0.f, -IDCrowdManagerSettings->AIGridParams.PenetratingTraceLength);

				World->LineTraceMultiByChannel(HitResultArray, TraceStartLocation, TraceEndLocation, ECC_OverlapAllShapes);

				OnAIGridPenetratingTrace(HitResultArray);
			}
		}
		AsyncTask(ENamedThreads::GameThread, [this, IDCrowdManagerSettings]()
		{
			SettingsMutex.TryUnlock();

			LastUsedIDCrowdManagerSettings = IDCrowdManagerSettings;

			UWorld* World = GetWorld();

			LastAIGridRegenerationTime = GetWorld()->GetTimeSeconds();

			//UE_LOG(IDCrowdManagerLogCategory, Display, TEXT("AIGrid regeneration completed"));
		});
	});

	return true;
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
	PendingToAddAIGridPointArray.Append(ValidHitLocationArray);
}

void UIDCrowdManager::RequestCreateAndAddAIGridPointData(FVector& InAIGridPoint)
{
	PendingToAddAIGridPointArray.Add(InAIGridPoint);
}

void UIDCrowdManager::TryCreateAndAddAIGridPointData()
{
	if (PendingToAddAIGridPointArray.IsEmpty()) return;

	FAIGridPointData* NewAIGridPointData = nullptr;

	FCrowdPawnAndAIGridPointLinkData* NewCrowdPawnAndAIGridPointLinkData = nullptr;

	for (int32 i = 0; i < PendingToAddAIGridPointArray.Num(); i++)
	{
		NewAIGridPointData = new FAIGridPointData(PendingToAddAIGridPointArray[i]);

		PendingToAddAIGridPointArray.RemoveAtSwap(i);

		i--;

		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			NewCrowdPawnAndAIGridPointLinkData = UIDGraphStructureFunctionLibrary::CreateLinkData<FCrowdPawnAndAIGridPointLinkData, FCrowdPawnData, FAIGridPointData>(CrowdPawnData, NewAIGridPointData);

			PendingToAddCrowdPawnAndAIGridPointLinkDataArray.Add(NewCrowdPawnAndAIGridPointLinkData);
		}
	}
}

void UIDCrowdManager::RequestDeleteAIGridPointData(FAIGridPointData* InAIGridPointData)
{
	if (!InAIGridPointData->bPendingToDelete)
	{
		PendingToDeleteAIGridPointDataNum++;

		InAIGridPointData->bPendingToDelete = true;

		TArray<FCrowdPawnAndAIGridPointLinkData*> FoundCrowdPawnAndAIGridPointLinkDataArray;

		UIDGraphStructureFunctionLibrary::FindLinksBySecondVertex<FAIGridPointData, FCrowdPawnAndAIGridPointLinkData*>(InAIGridPointData, CrowdPawnAndAIGridPointLinkDataArray, FoundCrowdPawnAndAIGridPointLinkDataArray);

		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : FoundCrowdPawnAndAIGridPointLinkDataArray)
		{
			RequestDeleteCrowdPawnAndAIGridPointLinkData(CrowdPawnAndAIGridPointLinkData);
		}
	}
}

void UIDCrowdManager::TryDeletePendingAIGridPointData()
{
	if (PendingToDeleteAIGridPointDataNum == 0) return;

	for (int32 i = 0; i < AIGridPointDataArray.Num(); i++)
	{
		if (AIGridPointDataArray[i]->bPendingToDelete && AIGridPointDataArray[i]->LinksNum == 0 && AIGridPointDataArray[i]->MutedFieldsNum == 0)
		{
			delete AIGridPointDataArray[i];

			AIGridPointDataArray.RemoveAtSwap(i);

			i--;

			PendingToDeleteAIGridPointDataNum--;
		}
	}
}

void UIDCrowdManager::TryAddPendingCrowdPawnAndAIGridPointLinkData()
{
	if (PendingToAddCrowdPawnAndAIGridPointLinkDataArray.IsEmpty()) return;

	CrowdPawnAndAIGridPointLinkDataArray.Append(PendingToAddCrowdPawnAndAIGridPointLinkDataArray);
}

void UIDCrowdManager::RequestDeleteCrowdPawnAndAIGridPointLinkData(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData)
{
	if (!InCrowdPawnAndAIGridPointLinkData->bPendingToDelete)
	{
		PendingToDeleteCrowdPawnAndAIGridPointLinkDataNum++;

		InCrowdPawnAndAIGridPointLinkData->bPendingToDelete = true;
	}
}

void UIDCrowdManager::TryDeletePendingCrowdPawnAndAIGridPointLinkData()
{
	if (PendingToDeleteCrowdPawnAndAIGridPointLinkDataNum == 0) return;

	for (int32 i = 0; i < CrowdPawnAndAIGridPointLinkDataArray.Num(); i++)
	{
		if (CrowdPawnAndAIGridPointLinkDataArray[i]->bPendingToDelete && CrowdPawnAndAIGridPointLinkDataArray[i]->MutedFieldsNum == 0)
		{
			UIDGraphStructureFunctionLibrary::DeleteLinkData<FCrowdPawnAndAIGridPointLinkData>(CrowdPawnAndAIGridPointLinkDataArray[i]);

			CrowdPawnAndAIGridPointLinkDataArray.RemoveAtSwap(i);

			i--;

			PendingToDeleteCrowdPawnAndAIGridPointLinkDataNum--;
		}
	}
}

bool UIDCrowdManager::FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_PathFindingResult(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData)
{
	if (InCrowdPawnAndAIGridPointLinkData->bPathFindingResultPendingToUpdate) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->FirstVertex->LocationMutex.IsReadingAllowed()) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) return false;

	double WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->PathFindingResultLastUpdateTime < InCrowdPawnAndAIGridPointLinkData->PathFindingResultLastUpdateDeltaTime * 0.9f) return false;

	InCrowdPawnAndAIGridPointLinkData->PathFindingResultLastUpdateDeltaTime = Settings->CrowdPawnToAIGridPointSquaredDistanceToPathFindingResultUpdateDeltaSecondsFloatCurve->GetFloatValue((InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location - InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared());

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->PathFindingResultLastUpdateTime > InCrowdPawnAndAIGridPointLinkData->PathFindingResultLastUpdateDeltaTime)
	{
		InCrowdPawnAndAIGridPointLinkData->bPathFindingResultPendingToUpdate = true;

		return true;
	}
	return false;
}

bool UIDCrowdManager::RequestUpdateCrowdPawnAndAIGridPointLinkData_PathFindingResult(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData)
{
	if (!InCrowdPawnAndAIGridPointLinkData->FirstVertex->LocationMutex.IsReadingAllowed()) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->FirstVertex->NavAgentPropertiesMutex.IsReadingAllowed()) return false;

	if (InCrowdPawnAndAIGridPointLinkData->PathFindingResultMutex.IsLocked()) return false;


	UWorld* World = GetWorld();

	FPathFindingQuery Query(World, *NavSystem->GetDefaultNavDataInstance(), FVector::ZeroVector, FVector::ZeroVector);

	Query.SetAllowPartialPaths(false);


	Query.StartLocation = InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location;

	Query.EndLocation = InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex;


	InCrowdPawnAndAIGridPointLinkData->FirstVertex->NavAgentPropertiesMutex.LockForReadOnly();

	InCrowdPawnAndAIGridPointLinkData->FirstVertex->NotifyFieldMute();

	InCrowdPawnAndAIGridPointLinkData->PathFindingResultMutex.Lock();

	InCrowdPawnAndAIGridPointLinkData->NotifyFieldMute();


	PathFindingQueryIDToCrowdPawnAndAIGridPointLinkDataMap.Remove(InCrowdPawnAndAIGridPointLinkData->PathFindingQueryID);

	InCrowdPawnAndAIGridPointLinkData->PathFindingQueryID = NavSystem->FindPathAsync(InCrowdPawnAndAIGridPointLinkData->FirstVertex->NavAgentProperties, Query, NavPathQueryDelegate);

	PathFindingQueryIDToCrowdPawnAndAIGridPointLinkDataMap.Add(InCrowdPawnAndAIGridPointLinkData->PathFindingQueryID, InCrowdPawnAndAIGridPointLinkData);

	return true;
}

void UIDCrowdManager::RecordCrowdPawnAndAIGridPointLinkData_PathFindingResult(int32 InQueryID, ENavigationQueryResult::Type InNavigationQueryResult, const FNavPathSharedPtr& InPath)
{
	if (FCrowdPawnAndAIGridPointLinkData** ppCrowdPawnAndAIGridPointLinkData = PathFindingQueryIDToCrowdPawnAndAIGridPointLinkDataMap.Find(InQueryID))
	{
		FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData = *ppCrowdPawnAndAIGridPointLinkData;

		CrowdPawnAndAIGridPointLinkData->PathFindingResult.Result = InNavigationQueryResult;

		CrowdPawnAndAIGridPointLinkData->PathFindingResult.Path = InPath;


		CrowdPawnAndAIGridPointLinkData->FirstVertex->NotifyFieldUnmute();

		CrowdPawnAndAIGridPointLinkData->FirstVertex->NavAgentPropertiesMutex.TryUnlock();

		CrowdPawnAndAIGridPointLinkData->NotifyFieldUnmute();

		CrowdPawnAndAIGridPointLinkData->PathFindingResultMutex.TryUnlock();

		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, FString::Printf(TEXT("PathFindingResult %d"), InQueryID));
	}
}

bool UIDCrowdManager::FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFor(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData)
{
	if (InCrowdPawnAndAIGridPointLinkData->bCoveredForPendingToUpdate) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->FirstVertex->LocationMutex.IsReadingAllowed()) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) return false;

	double WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->CoveredForLastUpdateTime < InCrowdPawnAndAIGridPointLinkData->CoveredForLastUpdateDeltaTime * 0.9f) return false;

	InCrowdPawnAndAIGridPointLinkData->CoveredForLastUpdateDeltaTime = Settings->CrowdPawnToAIGridPointSquaredDistanceToCoveredForUpdateDeltaSecondsFloatCurve->GetFloatValue((InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location - InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared());

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->CoveredForLastUpdateTime > InCrowdPawnAndAIGridPointLinkData->CoveredForLastUpdateDeltaTime)
	{
		InCrowdPawnAndAIGridPointLinkData->bCoveredForPendingToUpdate = true;

		return true;
	}
	return false;
}

bool UIDCrowdManager::RequestUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFor()
{
	double WorldTime = GetWorld()->GetTimeSeconds();

	TArray<FCrowdPawnAndAIGridPointLinkData*> AccessibleCrowdPawnAndAIGridPointLinkDataArray;

	AccessibleCrowdPawnAndAIGridPointLinkDataArray.Reserve(CrowdPawnAndAIGridPointLinkDataArray.Num());

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (!CrowdPawnAndAIGridPointLinkData->bCoveredForPendingToUpdate) continue;

		if (!CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) continue;

		CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.LockForReadOnly();

		CrowdPawnAndAIGridPointLinkData->SecondVertex->NotifyFieldMute();

		AccessibleCrowdPawnAndAIGridPointLinkDataArray.Add(CrowdPawnAndAIGridPointLinkData);

		CrowdPawnAndAIGridPointLinkData->bCoveredForPendingToUpdate = false;

		CrowdPawnAndAIGridPointLinkData->CoveredForLastUpdateTime = WorldTime;
	}
	TArray<FCrowdPawnData*> AccessibleCrowdPawnDataArray;

	AccessibleCrowdPawnDataArray.Reserve(CrowdPawnDataArray.Num());

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->ViewLocationMutex.IsReadingAllowed()) continue;

		CrowdPawnData->ViewLocationMutex.LockForReadOnly();

		CrowdPawnData->NotifyFieldMute();

		AccessibleCrowdPawnDataArray.Add(CrowdPawnData);
	}
	UWorld* World = GetWorld();

	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [AccessibleCrowdPawnAndAIGridPointLinkDataArray, AccessibleCrowdPawnDataArray, World]()
	{
		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : AccessibleCrowdPawnAndAIGridPointLinkDataArray)
		{
			CrowdPawnAndAIGridPointLinkData->bCoveredFor = true;

			for (FCrowdPawnData* CrowdPawnData : AccessibleCrowdPawnDataArray)
			{
				if (CrowdPawnAndAIGridPointLinkData->FirstVertex->TeamName == CrowdPawnData->TeamName) continue;

				if (!World->LineTraceTestByChannel(CrowdPawnData->ViewLocation, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, ECC_OnlyCharacterIgnore))
				{
					CrowdPawnAndAIGridPointLinkData->bCoveredFor = false;

					break;
				}
			}
		}
		AsyncTask(ENamedThreads::GameThread, [AccessibleCrowdPawnAndAIGridPointLinkDataArray, AccessibleCrowdPawnDataArray, World]()
		{
			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : AccessibleCrowdPawnAndAIGridPointLinkDataArray)
			{
				CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.TryUnlock();

				CrowdPawnAndAIGridPointLinkData->SecondVertex->NotifyFieldUnmute();
			}
			for (FCrowdPawnData* CrowdPawnData : AccessibleCrowdPawnDataArray)
			{
				CrowdPawnData->ViewLocationMutex.TryUnlock();

				CrowdPawnData->NotifyFieldUnmute();
			}
		});
	});
	return true;
}

bool UIDCrowdManager::FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFrom(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData)
{
	if (InCrowdPawnAndAIGridPointLinkData->bCoveredFromPendingToUpdate) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->FirstVertex->LocationMutex.IsReadingAllowed()) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) return false;

	double WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->CoveredFromLastUpdateTime < InCrowdPawnAndAIGridPointLinkData->CoveredFromLastUpdateDeltaTime * 0.9f) return false;

	InCrowdPawnAndAIGridPointLinkData->CoveredFromLastUpdateDeltaTime = Settings->CrowdPawnToAIGridPointSquaredDistanceToCoveredFromUpdateDeltaSecondsFloatCurve->GetFloatValue((InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location - InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared());

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->CoveredFromLastUpdateTime > InCrowdPawnAndAIGridPointLinkData->CoveredFromLastUpdateDeltaTime)
	{
		InCrowdPawnAndAIGridPointLinkData->bCoveredFromPendingToUpdate = true;

		return true;
	}
	return false;
}

bool UIDCrowdManager::RequestUpdateCrowdPawnAndAIGridPointLinkData_bCoveredFrom()
{
	double WorldTime = GetWorld()->GetTimeSeconds();

	TArray<FCrowdPawnAndAIGridPointLinkData*> AccessibleCrowdPawnAndAIGridPointLinkDataArray;

	AccessibleCrowdPawnAndAIGridPointLinkDataArray.Reserve(CrowdPawnAndAIGridPointLinkDataArray.Num());

	for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
	{
		if (!CrowdPawnAndAIGridPointLinkData->bCoveredFromPendingToUpdate) continue;

		if (!CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) continue;

		CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.LockForReadOnly();

		CrowdPawnAndAIGridPointLinkData->SecondVertex->NotifyFieldMute();

		AccessibleCrowdPawnAndAIGridPointLinkDataArray.Add(CrowdPawnAndAIGridPointLinkData);

		CrowdPawnAndAIGridPointLinkData->bCoveredFromPendingToUpdate = false;

		CrowdPawnAndAIGridPointLinkData->CoveredFromLastUpdateTime = WorldTime;
	}
	TArray<FCrowdPawnData*> AccessibleCrowdPawnDataArray;

	AccessibleCrowdPawnDataArray.Reserve(CrowdPawnDataArray.Num());

	for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
	{
		if (!CrowdPawnData->ViewLocationMutex.IsReadingAllowed()) continue;

		CrowdPawnData->ViewLocationMutex.LockForReadOnly();

		CrowdPawnData->NotifyFieldMute();

		AccessibleCrowdPawnDataArray.Add(CrowdPawnData);
	}
	UWorld* World = GetWorld();

	AsyncTask(ENamedThreads::AnyBackgroundThreadNormalTask, [AccessibleCrowdPawnAndAIGridPointLinkDataArray, AccessibleCrowdPawnDataArray, World]()
	{
		for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : AccessibleCrowdPawnAndAIGridPointLinkDataArray)
		{
			CrowdPawnAndAIGridPointLinkData->bCoveredFrom = World->LineTraceTestByChannel(CrowdPawnAndAIGridPointLinkData->FirstVertex->ViewLocation, CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, ECC_OnlyCharacterIgnore);
		}
		AsyncTask(ENamedThreads::GameThread, [AccessibleCrowdPawnAndAIGridPointLinkDataArray, AccessibleCrowdPawnDataArray, World]()
		{
			for (FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : AccessibleCrowdPawnAndAIGridPointLinkDataArray)
			{
				CrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.TryUnlock();

				CrowdPawnAndAIGridPointLinkData->SecondVertex->NotifyFieldUnmute();
			}
			for (FCrowdPawnData* CrowdPawnData : AccessibleCrowdPawnDataArray)
			{
				CrowdPawnData->ViewLocationMutex.TryUnlock();

				CrowdPawnData->NotifyFieldUnmute();
			}
		});
	});
	return true;
}

bool UIDCrowdManager::FlagNeedForUpdateCrowdPawnAndAIGridPointLinkData_BattlefieldZoneType(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData)
{
	if (InCrowdPawnAndAIGridPointLinkData->bCoveredForPendingToUpdate) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->FirstVertex->LocationMutex.IsReadingAllowed()) return false;

	if (!InCrowdPawnAndAIGridPointLinkData->SecondVertex->VertexMutex.IsReadingAllowed()) return false;

	double WorldTime = GetWorld()->GetTimeSeconds();

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime < InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime * 0.9f) return false;

	InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime = Settings->CrowdPawnToAIGridPointSquaredDistanceToBattlefieldZoneTypeUpdateDeltaSecondsFloatCurve->GetFloatValue((InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location - InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared());

	if (WorldTime - InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime > InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime)
	{
		InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypePendingToUpdate = true;

		return true;
	}
	return false;
}

bool UIDCrowdManager::RequestUpdateCrowdPawnAndAIGridPointLinkData_BattlefieldZoneType(FCrowdPawnAndAIGridPointLinkData* InCrowdPawnAndAIGridPointLinkData)
{
	UWorld* World = GetWorld();

	FVector CrowdPawnToAIGridPointDirection;

	if ((InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location - InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex).SizeSquared() < FMath::Square(Settings->TeamZoneRadius))
	{
		if (InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType != EBattlefieldZoneType::TeamZone)
		{
			InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime = World->GetTimeSeconds();

			InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType = EBattlefieldZoneType::TeamZone;
		}
		return false;
	}
	FVector CrowdPawnViewDirection = InCrowdPawnAndAIGridPointLinkData->FirstVertex->ViewDirection;

	CrowdPawnViewDirection.Z = 0.0f;

	CrowdPawnToAIGridPointDirection = InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex - InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location;

	CrowdPawnToAIGridPointDirection.Z = 0.0f;

	CrowdPawnToAIGridPointDirection.Normalize();

	if (FMath::PointDistToLine(InCrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex, CrowdPawnViewDirection, InCrowdPawnAndAIGridPointLinkData->FirstVertex->Location) < Settings->MiddleZoneRadius)
	{
		if ((CrowdPawnViewDirection + CrowdPawnToAIGridPointDirection).SizeSquared() > 1.4f) // Is AIGridPoint ahead of CrowdPawn?
		{
			if (InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType != EBattlefieldZoneType::Front)
			{
				InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime = World->GetTimeSeconds();

				InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType = EBattlefieldZoneType::Front;
			}
		}
		else
		{
			if (InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType != EBattlefieldZoneType::Rear)
			{
				InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime = World->GetTimeSeconds();

				InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType = EBattlefieldZoneType::Rear;
			}
		}
	}
	else
	{
		if (InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType != EBattlefieldZoneType::Flank)
		{
			InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneTypeLastUpdateTime = World->GetTimeSeconds();

			InCrowdPawnAndAIGridPointLinkData->BattlefieldZoneType = EBattlefieldZoneType::Flank;
		}
	}
	return true;
}
// ~CrowdPawn + AIGrid

// CrowdTeam + CrowdPawn
void UIDCrowdManager::RequestDeleteCrowdTeamAndCrowdPawnLinkData(FCrowdTeamAndCrowdPawnLinkData* InCrowdTeamAndCrowdPawnLinkData)
{
	if (!InCrowdTeamAndCrowdPawnLinkData->bPendingToDelete)
	{
		PendingToDeleteCrowdTeamAndCrowdPawnLinkDataNum++;

		InCrowdTeamAndCrowdPawnLinkData->bPendingToDelete = true;
	}
}

void UIDCrowdManager::TryDeletePendingCrowdTeamAndCrowdPawnLinkData()
{
	if (PendingToDeleteCrowdTeamAndCrowdPawnLinkDataNum == 0) return;

	for (int32 i = 0; CrowdTeamAndCrowdPawnLinkDataArray.Num(); i++)
	{
		if (CrowdTeamAndCrowdPawnLinkDataArray[i]->bPendingToDelete && CrowdTeamAndCrowdPawnLinkDataArray[i]->MutedFieldsNum == 0)
		{
			UIDGraphStructureFunctionLibrary::DeleteLinkData<FCrowdTeamAndCrowdPawnLinkData>(CrowdTeamAndCrowdPawnLinkDataArray[i]);

			CrowdTeamAndCrowdPawnLinkDataArray.RemoveAtSwap(i);

			i--;

			PendingToDeleteCrowdTeamAndCrowdPawnLinkDataNum--;
		}
	}
}

bool UIDCrowdManager::TryUpdateCrowdTeamContactData(APawn* InContextPawn, APawn* InContactCrowdPawn)
{
	if (TScriptInterface<ITeamInterface> TeamInterface = InContextPawn)
	{
		FName ContextPawnTeamName = TeamInterface->GetTeamIdentity().TeamName;

		for (FCrowdTeamAndCrowdPawnLinkData* CrowdTeamAndCrowdPawnLinkData : CrowdTeamAndCrowdPawnLinkDataArray)
		{
			if (CrowdTeamAndCrowdPawnLinkData->FirstVertex->Vertex == ContextPawnTeamName && CrowdTeamAndCrowdPawnLinkData->SecondVertex->Vertex == InContactCrowdPawn)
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
// ~CrowdTeam + CrowdPawn

// CrowdPawn + Tactics
FVector UIDCrowdManager::GetCrowdPawnsMeetingCenter(FName InTeamName/* = FName(TEXT("All Crowd Teams"))*/, AIDTactic* InTactic/* = nullptr*/, int32 InGroupIndex/* = -1*/)
{
	bool bAllCrowdTeams = InTeamName == FName(TEXT("All Crowd Teams"));

	FVector SumVector = FVector::ZeroVector;

	int32 PawnCount = 0;

	if (InTactic || InGroupIndex != -1)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (!bAllCrowdTeams && TacticProcessAndCrowdPawnLinkData->SecondVertex->TeamName != InTeamName) continue;

			if (InTactic && TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex != InTactic) continue;

			if (InGroupIndex != -1 && TacticProcessAndCrowdPawnLinkData->GroupIndex == InGroupIndex) continue;

			if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->LocationMutex.IsReadingAllowed()) continue;

			SumVector += TacticProcessAndCrowdPawnLinkData->SecondVertex->Location;

			PawnCount++;
		}
	}
	else
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (!bAllCrowdTeams && CrowdPawnData->TeamName != InTeamName) continue;

			if (!CrowdPawnData->LocationMutex.IsReadingAllowed()) continue;

			SumVector += CrowdPawnData->Location;

			PawnCount++;
		}
	}
	return SumVector / PawnCount;
}

void UIDCrowdManager::GetCrowdPawns(UPARAM(ref) TArray<APawn*>& InOutCrowdPawnArray, FName InTeamName, AIDTactic* InTactic, int32 InGroupIndex)
{
	InOutCrowdPawnArray.Reset();

	bool bAllCrowdTeams = InTeamName == FName(TEXT("All Crowd Teams"));

	if (InTactic || InGroupIndex != -1)
	{
		for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
		{
			if (!TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex || TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex->IsPendingKillPending()) continue;

			if (!bAllCrowdTeams && TacticProcessAndCrowdPawnLinkData->SecondVertex->TeamName != InTeamName) continue;

			if (InTactic && TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex != InTactic) continue;

			if (InGroupIndex != -1 && TacticProcessAndCrowdPawnLinkData->GroupIndex == InGroupIndex) continue;

			InOutCrowdPawnArray.Add(TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex);
		}
	}
	else
	{
		for (FCrowdPawnData* CrowdPawnData : CrowdPawnDataArray)
		{
			if (!CrowdPawnData->Vertex || CrowdPawnData->Vertex->IsPendingKillPending()) continue;

			if (!bAllCrowdTeams && CrowdPawnData->TeamName != InTeamName) continue;

			InOutCrowdPawnArray.Add(CrowdPawnData->Vertex);
		}
	}
}

void UIDCrowdManager::RequestCreateAndAddTactic(TSubclassOf<AIDTactic>& InTacticClass)
{
	FActorSpawnParameters ActorSpawnParameters;

	AIDTactic* NewTactic = Cast<AIDTactic>(GetWorld()->SpawnActor(InTacticClass));

	if (!NewTactic) return;

	TacticArray.Add(NewTactic);
}

FTacticTask* UIDCrowdManager::TryTakeTacticTask(APawn* InPawn, bool bStartExecution/* = true*/)
{
	for (FTacticTask* TacticTask : TacticTaskArray)
	{
		if (TacticTask->Executor == InPawn)
		{
			if (TacticTask->bExecutionStarted) return TacticTask;

			if (bStartExecution) TacticTask->StartExecution();
		}
	}
	return nullptr;
}

void UIDCrowdManager::SetupTacticTask(FTacticTask* InTacticTask, const FGroupTacticAction& InGroupTacticAction)
{
	InTacticTask->GroupTacticActionType = InGroupTacticAction.GroupTacticActionType;

	InTacticTask->ActionRequirementLevel = InGroupTacticAction.ActionRequirementLevel;

	InTacticTask->bSuppressiveFire = InGroupTacticAction.bSuppressiveFire;

	InTacticTask->TargetCenterType = InGroupTacticAction.TargetCenterType;

	InTacticTask->MinExecutionTime = InGroupTacticAction.MinExecutionTime;

	InTacticTask->DesiredRadius = InGroupTacticAction.DesiredRadius;

	InTacticTask->RequiredRadius = InGroupTacticAction.RequiredRadius;

	if ((InTacticTask->GroupTacticActionType == EGroupTacticActionType::StayInRadius || InTacticTask->GroupTacticActionType == EGroupTacticActionType::Relocation) && (InGroupTacticAction.TargetCenterType == ETargetCenterType::AIGridPoint || InGroupTacticAction.TargetCenterType == ETargetCenterType::CenterActor))
	{
		const FCrowdPawnData* ExecutorPawnData = GetCrowdPawnData(InTacticTask->Executor);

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

		FVector ExecutorLocation = InTacticTask->Executor->GetActorLocation();

		switch (InGroupTacticAction.DistanceFilter.ContextType)
		{
			case EContextType::CurrentFollower:
			{
				ContextLocation = ExecutorLocation;
			}
			break;

			case EContextType::CurrentGroup:
			{
				ContextLocation = GetCrowdPawnsMeetingCenter(ExecutorPawnData->TeamName, ExecutorTactic, ExecutorGroupIndex);
			}
			break;

			case EContextType::OtherGroup:
			{
				ContextLocation = GetCrowdPawnsMeetingCenter(ExecutorPawnData->TeamName, ExecutorTactic, InGroupTacticAction.DistanceFilter.OtherGroupIndex);
			}
			break;

			case EContextType::CurrentGroupTeam:
			{
				ContextLocation = GetCrowdPawnsMeetingCenter(ExecutorPawnData->TeamName);
			}
			break;

			case EContextType::EnemyTeam:
			{
				ContextLocation = GetCrowdPawnsMeetingCenter(ExecutorTactic->GetRelevantEnemyTeamName(ExecutorPawnData->TeamName));
			}
			break;

			default: break;
		}

		float MinSquaredDistance = MAX_FLT;

		float MaxSquaredDistance = 0.0f;

		switch (InGroupTacticAction.TargetCenterType)
		{
			case ETargetCenterType::AIGridPoint:
			{
				for (const FCrowdPawnAndAIGridPointLinkData* CrowdPawnAndAIGridPointLinkData : CrowdPawnAndAIGridPointLinkDataArray)
				{
					if (CrowdPawnAndAIGridPointLinkData->FirstVertex->Vertex != InTacticTask->Executor) continue;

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

								InTacticTask->TargetCenterLocation = CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex;
							}
						}
						break;

						case EDistanceFilterType::Max:
						{
							if (CurrSquaredDestance > MaxSquaredDistance && CurrSquaredDestance < FMath::Square(InGroupTacticAction.DistanceFilter.MaxDistance))
							{
								MaxSquaredDistance = CurrSquaredDestance;

								InTacticTask->TargetCenterLocation = CrowdPawnAndAIGridPointLinkData->SecondVertex->Vertex;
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

				UGameplayStatics::GetAllActorsWithInterface(InTacticTask->Executor, UCenterActorInterface::StaticClass(), CenterActorArray);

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
									InTacticTask->CenterActor = CurrCenterActor;

									InTacticTask->TargetCenterLocation = InTacticTask->CenterActor->GetActorLocation();
								}
							}
							break;

							case EDistanceFilterType::Max:
							{
								if ((CurrCenterActor->GetActorLocation() - ContextLocation).SizeSquared() < InGroupTacticAction.DistanceFilter.MaxDistance)
								{
									InTacticTask->CenterActor = CurrCenterActor;

									InTacticTask->TargetCenterLocation = InTacticTask->CenterActor->GetActorLocation();
								}
							}
							break;

							default: break;
						}
					}
					if (InTacticTask->CenterActor) break;
				}
				InTacticTask->DesiredRadius = CenterActorInterface->GetDesiredRadius();

				InTacticTask->RequiredRadius = CenterActorInterface->GetRequiredRadius();
			}
		}
	}
	else
	{
		if ((InGroupTacticAction.GroupTacticActionType == EGroupTacticActionType::StayInRadius
		|| InGroupTacticAction.GroupTacticActionType == EGroupTacticActionType::Relocation)
		&& InGroupTacticAction.TargetCenterType == ETargetCenterType::FollowerExecutionStartLocation)
		{
			InTacticTask->TargetCenterLocation = InTacticTask->Executor->GetActorLocation();
		}
	}
}

AIDTactic* UIDCrowdManager::TryGetRelevantTacticForCrowdPawn(FCrowdPawnData* InCrowdPawnData, TArray<AIDTactic*> IgnoringTacticArray)
{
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
				TacticProcessAndCrowdPawnLinkDataArray.Add(UIDGraphStructureFunctionLibrary::CreateLinkData<FTacticProcessAndCrowdPawnLinkData, FTacticProcessData, FCrowdPawnData>(RelevantTacticProcess, CrowdPawnDataArray[i]));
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

void UIDCrowdManager::TryDeletePendingTacticTasks()
{
	bool bCanDeleteOldTacticTasks = true;

	for (FTacticProcessData* TacticProcessData : TacticProcessDataArray)
	{
		bCanDeleteOldTacticTasks = true;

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

	LastTryGenerateTacticTaskTime = WorldTime;

	TryDeletePendingTacticTasks();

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

				if (TacticProcessAndCrowdPawnLinkData->SecondVertex != CrowdPawnData) continue;

				if (const FGroupTacticAction* GroupTacticAction = TacticProcessData->Vertex->GetGroupTacticAction(TacticProcessData->TacticStepIndex, TacticProcessAndCrowdPawnLinkData->GroupIndex))
				{
					for (const FIntPoint& ExecutableLoopIndexRange : GroupTacticAction->ExecutableLoopIndexRangeArray)
					{
						if (ExecutableLoopIndexRange.X <= TacticProcessData->LoopIndex && TacticProcessData->LoopIndex <= ExecutableLoopIndexRange.Y)
						{
							NewTacticTask = new FTacticTask(CrowdPawnData->Vertex);

							SetupTacticTask(NewTacticTask, *GroupTacticAction);

							TacticTaskArray.Add(NewTacticTask);

							break;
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
			delete TacticTaskArray[i];

			TacticTaskArray.RemoveAtSwap(i);

			return true;
		}
	}
	return false;
}

void UIDCrowdManager::RequestDeleteTacticProcessAndCrowdPawnLinkData(FTacticProcessAndCrowdPawnLinkData* InTacticProcessAndCrowdPawnLinkData)
{
	if (!InTacticProcessAndCrowdPawnLinkData->bPendingToDelete)
	{
		PendingToDeleteTacticProcessAndCrowdPawnLinkDataNum++;

		InTacticProcessAndCrowdPawnLinkData->bPendingToDelete = true;
	}
}

void UIDCrowdManager::TryDeletePendingTacticProcessAndCrowdPawnLinkData()
{
	if (PendingToDeleteTacticProcessAndCrowdPawnLinkDataNum == 0) return;

	for (int32 i = 0; i < TacticProcessAndCrowdPawnLinkDataArray.Num(); i++)
	{
		if (TacticProcessAndCrowdPawnLinkDataArray[i]->bPendingToDelete && TacticProcessAndCrowdPawnLinkDataArray[i]->MutedFieldsNum == 0)
		{
			UIDGraphStructureFunctionLibrary::DeleteLinkData<FTacticProcessAndCrowdPawnLinkData>(TacticProcessAndCrowdPawnLinkDataArray[i]);

			TacticProcessAndCrowdPawnLinkDataArray.RemoveAtSwap(i);

			i--;

			PendingToDeleteTacticProcessAndCrowdPawnLinkDataNum--;
		}
	}
}
// ~CrowdPawn + Tactics

// Tactics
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

AIDTactic* UIDCrowdManager::GetPawnTactic(APawn* InPawn)
{
	for (FTacticProcessAndCrowdPawnLinkData* TacticProcessAndCrowdPawnLinkData : TacticProcessAndCrowdPawnLinkDataArray)
	{
		if (TacticProcessAndCrowdPawnLinkData->SecondVertex->Vertex == InPawn)
		{
			return TacticProcessAndCrowdPawnLinkData->FirstVertex->Vertex;
		}
	}
	return nullptr;
}

float UIDCrowdManager::GetGroupPercentage(int32 InGroupIndex, UPARAM(ref) TArray<FGroupedCrowdPawn>& InGroupedCrowdPawnArray) const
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

void UIDCrowdManager::SortGroupedCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<FGroupedCrowdPawn>& OutGroupedCrowdPawnArray)
{
	Algo::Sort(OutGroupedCrowdPawnArray, [&](FGroupedCrowdPawn& InFirstGroupedCrowdPawn, FGroupedCrowdPawn& InSecondGroupedCrowdPawn)
	{
		return (InFirstGroupedCrowdPawn.CrowdPawn->GetActorLocation() - InLocation).SizeSquared() > (InSecondGroupedCrowdPawn.CrowdPawn->GetActorLocation() - InLocation).SizeSquared();
	});
}

void UIDCrowdManager::SortCrowdPawnsByDistanceTo(FVector InLocation, UPARAM(ref) TArray<APawn*>& OutPawnArray)
{
	Algo::Sort(OutPawnArray, [&](APawn* InFirstPawn, APawn* InSecondPawn)
	{
		return (InFirstPawn->GetActorLocation() - InLocation).SizeSquared() > (InSecondPawn->GetActorLocation() - InLocation).SizeSquared();
	});
}
// ~Tactics
