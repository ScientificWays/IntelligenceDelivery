// Scientific Ways

#include "Framework/IDGameState.h"

#include "Assets/IDAssetManager.h"
#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDPlayerController.h"
#include "Framework/IDLevelScriptActor.h"
#include "Framework/FrameworkFunctionLibrary.h"
#include "Framework/IDPhysicsCollisionHandler.h"

#include "Gameplay/IDDamageType_Explosion.h"
#include "Gameplay/Characters/PlayerCharacter.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

#include "Widgets/IDWidgetSubsystem.h"
#include "Widgets/IDGameViewportClient.h"

const FTeamBasedVisibilityActorData FTeamBasedVisibilityActorData::Invalid = FTeamBasedVisibilityActorData();

AIDGameState::AIDGameState()
{
	PrimaryActorTick.bCanEverTick = false;

	ServerWorldTimeSecondsUpdateFrequency = 10.0f;

	ShootImpactDecalLifeSpan = 30.0f;

	//PhysicsImpactLightThreshold = 200.0f;
	PhysicsImpactMediumThreshold = 1000.0f;
	PhysicsImpactHeavyThreshold = 2000.0f;

	FriendlyFireDamageMultiplier = 0.5f;
	bAlwaysEvadeDamageFromFriendlyBots = true;
	HighDamageBoneSet = { TEXT("neck_01"), TEXT("head") };
	HighDamageBoneMultiplier = 2.5f;
	LowDamageBoneSet = { TEXT("upperarm_l"), TEXT("lowerarm_l"), TEXT("hand_l"), TEXT("upperarm_r"), TEXT("lowerarm_r"), TEXT("hand_r") };
	LowDamageBoneMultiplier = 0.5f;

	CurrentPhase = FDefaultPhases::None;
}

//~ Begin Initialize
void AIDGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin Game
	DOREPLIFETIME(ThisClass, bGameEnded);
//~ End Game

//~ Begin Teams
	DOREPLIFETIME(ThisClass, TeamDataArray);
//~ End Teams
	
//~ Begin Sequencer
	DOREPLIFETIME(ThisClass, ReplicatedSequenceData);
//~ End Sequencer

//~ Begin Phases
	DOREPLIFETIME(ThisClass, CurrentPhase);
//~ End Phases
	
//~ Begin PopUp
	DOREPLIFETIME(ThisClass, PopUpInfo);
//~ End PopUp
	
//~ Begin GhostMode
	DOREPLIFETIME(ThisClass, bGhostModeLocked);
//~ End GhostMode
	
//~ Begin SessionSettings
	DOREPLIFETIME(ThisClass, GameModeDataAsset);
	DOREPLIFETIME(ThisClass, ConfigDataAsset);
	DOREPLIFETIME(ThisClass, bMarathon);
//~ End SessionSettings
}

void AIDGameState::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	const FIDGameSettings& GameSettings = IDGameInstance->TravelGameSettings;
	if (GameSettings.GameModeDataAsset && GameSettings.ConfigDataAsset)
	{
		ensure(GameModeDataAsset == GameSettings.GameModeDataAsset);
		//GameModeDataAsset = GameSettings.GameModeDataAsset;
		ConfigDataAsset = GameSettings.ConfigDataAsset;
		bMarathon = GameSettings.bMarathon;
	}
	if (UIDPhysicsCollisionHandler* IDPhysicsCollisionHandler = Cast<UIDPhysicsCollisionHandler>(World->PhysicsCollisionHandler))
	{
		IDPhysicsCollisionHandler->SetIDGameState(this);
	}
	RegisterTeams();
}
//~ End Initialize

//~ Begin Game
void AIDGameState::HandleBeginPlay() // AGameStateBase
{
	Super::HandleBeginPlay();

	K2_PostBeginPlay();
	OnGameStartedDelegate.Broadcast();
}

void AIDGameState::BeginPlay() // AActor
{
	Super::BeginPlay();

	for (TActorIterator<AIDPlayerController> SamplePlayerController(GetWorld()); SamplePlayerController; ++SamplePlayerController)
	{
		if (SamplePlayerController->IsLocalController())
		{
			SamplePlayerController->NotifyGameStateReplicated();
		}
	}
}

void AIDGameState::HandleEndGame()
{
	check(HasAuthority());

	bGameEnded = true;

	K2_OnGameEnded();
	OnGameEndedDelegate.Broadcast();
}

bool AIDGameState::HasMatchStarted() const
{
	return Super::HasMatchStarted();
}

bool AIDGameState::HasMatchEnded() const
{
	return bGameEnded;
}

void AIDGameState::OnRep_ReplicatedHasBegunPlay() // AGameStateBase
{
	Super::OnRep_ReplicatedHasBegunPlay();

	if (!HasAuthority())
	{
		if (bReplicatedHasBegunPlay)
		{
			K2_PostBeginPlay();
			OnGameStartedDelegate.Broadcast();
		}
	}
}

void AIDGameState::OnRep_ReplicatedWorldTimeSecondsDouble() // AGameStateBase
{
	if (ServerWorldTimeSecondsUpdateFrequency > 1.0f)
	{
		if (UWorld* World = GetWorld())
		{
			ServerWorldTimeSecondsDelta = ReplicatedWorldTimeSecondsDouble - World->GetTimeSeconds();
		}
	}
	else
	{
		Super::OnRep_ReplicatedWorldTimeSecondsDouble();
	}
}

void AIDGameState::OnRep_GameEnded()
{
	if (!HasAuthority())
	{
		if (bGameEnded)
		{
			HandleEndGame();
		}
	}
}
//~ End Game

//~ Begin Players
void AIDGameState::AddLocalPlayerController(AIDPlayerController* InPlayerController)
{
	LocalPlayerControllerArray.AddUnique(InPlayerController);
	UpdateTeamBasedVisibilityActors();
}

void AIDGameState::AddPlayerState(APlayerState* InPlayerState) // AGameStateBase
{
	Super::AddPlayerState(InPlayerState);

	
}

void AIDGameState::RemovePlayerState(APlayerState* InPlayerState) // AGameStateBase
{
	Super::RemovePlayerState(InPlayerState);

	
}
//~ End Players

//~ Begin Teams
FTeamData& AIDGameState::AddNewTeam(const FName& InTeamName, int32 InUniqueSlotNum, const TArray<TSubclassOf<APlayerCharacter>>& InUniqueSlotAllowedClassArray, int32 InMaxHumanPlayers)
{
	// Try override
	for (int32 SampleIndex = 0; SampleIndex < TeamDataArray.Num(); ++SampleIndex)
	{
		FTeamData& SampleTeamData = TeamDataArray[SampleIndex];

		if (SampleTeamData.TeamName == InTeamName)
		{
			SampleTeamData = FTeamData(InTeamName, InMaxHumanPlayers, InUniqueSlotNum);
			ITeamInterface::RegisterTeamNameToID(InTeamName, SampleIndex);
			return SampleTeamData;
		}
	}
	FTeamData& OutTeamData = TeamDataArray.Add_GetRef(FTeamData(InTeamName, InUniqueSlotNum, InMaxHumanPlayers));
	ITeamInterface::RegisterTeamNameToID(InTeamName, TeamDataArray.Num() - 1);

	if (OutTeamData.UniqueSlotArray.Num() > 0)
	{
		const FLobbyTeamUniqueSlotClassData& RelevantClassData = GetTeamUniqueSlotClassData(InTeamName);

		for (int32 SampleIndex = 0; SampleIndex < OutTeamData.UniqueSlotArray.Num(); ++SampleIndex)
		{
			OutTeamData.UniqueSlotArray[SampleIndex].PlayerCharacterClass = RelevantClassData.PlayerCharacterClassArray[SampleIndex % RelevantClassData.PlayerCharacterClassArray.Num()];
		}
		OnRep_TeamDataArray();
	}
	return OutTeamData;
}

void AIDGameState::RegisterTeams()
{
	UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	if (IDGameInstance->TravelTeamUniqueSlotClassDataArray.Num() > 0)
	{
		TeamUniqueSlotClassDataArray = IDGameInstance->TravelTeamUniqueSlotClassDataArray;
		IDGameInstance->TravelTeamUniqueSlotClassDataArray.Empty();
	}
	if (GameModeDataAsset)
	{
		for (const FLobbyTeamData& SampleTeamData : GameModeDataAsset->TeamDataArray)
		{
			int32 UniqueSlotNum = SampleTeamData.UniqueSlotNum;
			int32 MaxHumanPlayers = SampleTeamData.MaxHumanPlayers;

			if (ConfigDataAsset)
			{
				ConfigDataAsset->OverrideTeamData(SampleTeamData.TeamName, UniqueSlotNum, MaxHumanPlayers);
			}
			AddNewTeam(SampleTeamData.TeamName, UniqueSlotNum, SampleTeamData.UniqueSlotAllowedClassArray, MaxHumanPlayers);
		}
	}
}

void AIDGameState::OnRep_TeamDataArray()
{
	OnTeamDataChanged.Broadcast();
}

const FLobbyTeamUniqueSlotClassData& AIDGameState::GetTeamUniqueSlotClassData(const FName& InTeamName) const
{
	for (const FLobbyTeamUniqueSlotClassData& SampleClassData : TeamUniqueSlotClassDataArray)
	{
		if (SampleClassData.TeamName == InTeamName)
		{
			return SampleClassData;
		}
	}
	checkf(false, TEXT("AIDGameState::GetTeamUniqueSlotClassData() TeamUniqueSlotClassDataArray does not have team \"%s\"!"), *InTeamName.ToString());
	return FLobbyTeamUniqueSlotClassData::None;
}

const FLobbyTeamData& AIDGameState::GetLobbyTeamData(const FName& InTeamName) const
{
	return GameModeDataAsset ? GameModeDataAsset->GetLobbyTeamData(InTeamName) : FLobbyTeamData::None;
}

const FTeamData& AIDGameState::GetTeamData(const FName& InTeamName) const
{
	for (const FTeamData& SampleTeamData : TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return SampleTeamData;
		}
	}
	checkf(false, TEXT("AIDGameState::GetTeamData() called for unknown TeamName \"%s\"!"), *InTeamName.ToString());
	return FTeamData::None;
}

FTeamData& AIDGameState::GetTeamDataEditable(const FName& InTeamName)
{
	for (FTeamData& SampleTeamData : TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return SampleTeamData;
		}
	}
	checkf(false, TEXT("AIDGameState::GetTeamDataEditable() called for unknown TeamName \"%s\"!"), *InTeamName.ToString());

	return FTeamData::NoneEditable;
}

const TArray<FUniqueSlot>& AIDGameState::GetTeamUniqueSlotArray(const FName& InTeamName) const
{
	const FTeamData& TeamData = GetTeamData(InTeamName);
	return TeamData.UniqueSlotArray;
}

int32 AIDGameState::GetTeamUniqueSlotNum(const FName& InTeamName) const
{
	return GetTeamUniqueSlotArray(InTeamName).Num();
}

const FUniqueSlot& AIDGameState::GetTeamUniqueSlot(const FTeamIdentity& InTeamIdentity) const
{
	const TArray<FUniqueSlot>& UniqueSlotArray = GetTeamUniqueSlotArray(InTeamIdentity.TeamName);
	check(UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex));

	return UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];
}

FUniqueSlot& AIDGameState::GetTeamUniqueSlotEditable(const FTeamIdentity& InTeamIdentity)
{
	FTeamData& TeamData = GetTeamDataEditable(InTeamIdentity.TeamName);

	TArray<FUniqueSlot>& UniqueSlotArray = TeamData.UniqueSlotArray;
	check(UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex));

	return UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];
}

int32 AIDGameState::GetTeamScore(const FName& InTeamName) const
{
	const FTeamData& TeamData = GetTeamData(InTeamName);
	return TeamData.TeamScore;
}

void AIDGameState::GetTeamCharacterArray(const TSet<FName>& InTeamSet, TArray<AIDCharacter_Base*>& OutCharacterArray) const
{
	OutCharacterArray.Empty();

	for (TActorIterator<AIDCharacter_Base> SampleCharacter(GetWorld()); SampleCharacter; ++SampleCharacter)
	{
		const FTeamIdentity& SampleTeamIdentity = SampleCharacter->GetTeamIdentity();

		if (!InTeamSet.Contains(SampleTeamIdentity.TeamName))
		{
			continue;
		}
		OutCharacterArray.Add(*SampleCharacter);
	}
}

void AIDGameState::GetTeamPlayerCharacterArray(const FName& InTeamName, TArray<APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly, const bool bSkipIncapped, const bool bOnlyIncapped) const
{
	OutPlayerCharacterArray.Empty();

	for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
	{
		const FTeamIdentity& SampleTeamIdentity = SamplePlayerCharacter->GetTeamIdentity();

		if (SampleTeamIdentity.TeamName != InTeamName)
		{
			continue;
		}
		if (bHumansOnly && SamplePlayerCharacter->IsBotControlled())
		{
			continue;
		}
		if (bSkipIncapped && SamplePlayerCharacter->IsIncapped())
		{
			continue;
		}
		if (bOnlyIncapped && !SamplePlayerCharacter->IsIncapped())
		{
			continue;
		}
		OutPlayerCharacterArray.Add(*SamplePlayerCharacter);
	}
}

void AIDGameState::GetTeamUniqueSlotPlayerCharacterArray(const FName& InTeamName, TArray<APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly) const
{
	OutPlayerCharacterArray.Empty();

	const FTeamData& TeamData = GetTeamData(InTeamName);

	for (const FUniqueSlot& SampleUniqueSlot : TeamData.UniqueSlotArray)
	{
		if (!SampleUniqueSlot.PlayerCharacter)
		{
			continue;
		}
		if (bHumansOnly && SampleUniqueSlot.PlayerCharacter->IsBotControlled())
		{
			continue;
		}
		OutPlayerCharacterArray.Add(SampleUniqueSlot.PlayerCharacter);
	}
}

void AIDGameState::GetTeamFreeUniqueSlotIndexArray(const FName& InTeamName, TArray<int32>& OutArray) const
{
	OutArray.Empty();

	const TArray<FUniqueSlot>& UniqueSlotArray = GetTeamData(InTeamName).UniqueSlotArray;

	for (int32 SampleIndex = 0; SampleIndex < UniqueSlotArray.Num(); ++SampleIndex)
	{
		const FUniqueSlot& SampleUniqueSlot = UniqueSlotArray[SampleIndex];

		if (!SampleUniqueSlot.PlayerState)
		{
			OutArray.Add(SampleIndex);
		}
	}
}

void AIDGameState::GetTeamPlayerControllerArray(const FName& InTeamName, TArray<AIDPlayerController*>& OutPlayerControllerArray) const
{
	UE_LOG(LogServer, Verbose, TEXT("AIDGameState::GetTeamPlayerControllerArray() %i"), InTeamName);
	OutPlayerControllerArray.Empty();

	for (TActorIterator<AIDPlayerController> SamplePlayerController(GetWorld()); SamplePlayerController; ++SamplePlayerController)
	{
		const FTeamIdentity& SampleTeamIdentity = SamplePlayerController->GetTeamIdentity();

		if (SampleTeamIdentity.TeamName == InTeamName)
		{
			OutPlayerControllerArray.Add(*SamplePlayerController);
		}
	}
}

void AIDGameState::GetTeamPlayerStateArray(const FName& InTeamName, TArray<AIDPlayerState*>& OutArray, const bool bHumansOnly, const bool bSkipBotsWithoutPawn, const bool bSkipUniqueSlots) const
{
	UE_LOG(LogServer, Verbose, TEXT("AIDGameState::GetTeamPlayerStateArray() %i"), InTeamName);
	OutArray.Empty();

	for (APlayerState* SamplePlayerState : PlayerArray)
	{
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			if (bHumansOnly && SamplePlayerState->IsABot())
			{
				continue;
			}
			if (bSkipBotsWithoutPawn && SamplePlayerState->IsABot() && SamplePlayerState->GetPawn() == nullptr)
			{
				continue;
			}
			if (bSkipUniqueSlots && IDPlayerState->GetTeamUniqueSlotIndex() != INDEX_NONE)
			{
				continue;
			}
			const FTeamIdentity& SampleTeamIdentity = IDPlayerState->GetTeamIdentity();

			if (SampleTeamIdentity.TeamName == InTeamName)
			{
				OutArray.Add(IDPlayerState);
			}
		}
	}
	// Sort unique slot index ascending but make non-unique slots last 
	OutArray.Sort([](const AIDPlayerState& InFirst, const AIDPlayerState& InSecond)
	{
		int32 FirstUniqueSlotIndex = InFirst.GetTeamUniqueSlotIndex();
		int32 SecondUniqueSlotIndex = InSecond.GetTeamUniqueSlotIndex();
		
		return FirstUniqueSlotIndex != INDEX_NONE && FirstUniqueSlotIndex < SecondUniqueSlotIndex;
	});
}

void AIDGameState::GetTeamUniqueSlotPlayerStateArray(const FName& InTeamName, TArray<AIDPlayerState*>& OutPlayerStateArray, const bool bHumansOnly) const
{
	OutPlayerStateArray.Empty();
	const FTeamData& TeamData = GetTeamData(InTeamName);

	for (const FUniqueSlot& SampleUniqueSlot : TeamData.UniqueSlotArray)
	{
		AIDPlayerState* SamplePlayerState = SampleUniqueSlot.PlayerState ? SampleUniqueSlot.PlayerState : SampleUniqueSlot.BotPlayerState;

		if (!SamplePlayerState)
		{
			continue;
		}
		if (bHumansOnly && SamplePlayerState->IsABot())
		{
			continue;
		}
		OutPlayerStateArray.Add(SamplePlayerState);
	}
}

int32 AIDGameState::GetTeamHumanPlayerNum(const FName& InTeamName) const
{
	TArray<AIDPlayerController*> PlayerControllerArray;
	GetTeamPlayerControllerArray(InTeamName, PlayerControllerArray);

	return PlayerControllerArray.Num();
}

void AIDGameState::GetTeamWithLeastHumanPlayers(FName& OutTeamName, const bool bNoSpectatorTeam)
{
	int32 LeastNum = INT_MAX;

	for (const FTeamData& TeamData : TeamDataArray)
	{
		if (bNoSpectatorTeam && TeamData.TeamName == FDefaultTeamNames::Spectators)
		{
			continue;
		}
		int32 SampleTeamHumanPlayerNum = GetTeamHumanPlayerNum(TeamData.TeamName);

		if (SampleTeamHumanPlayerNum < LeastNum)
		{
			OutTeamName = TeamData.TeamName;
			LeastNum = SampleTeamHumanPlayerNum;
		}
	}
}

void AIDGameState::FilterTeamsHumanPlayers(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam)
{
	struct FTeamHumanPlayers
	{
		FName TeamName;
		int32 HumanPlayers;
	};
	TArray<FTeamHumanPlayers> SortArray;

	SortArray.Reserve(TeamDataArray.Num());

	for (const FTeamData& SampleTeamData : TeamDataArray)
	{
		if (bNoSpectatorTeam && SampleTeamData.TeamName == FDefaultTeamNames::Spectators)
		{
			continue;
		}
		int32 SampleTeamHumanPlayerNum = GetTeamHumanPlayerNum(SampleTeamData.TeamName);

		SortArray.Add({ SampleTeamData.TeamName, SampleTeamHumanPlayerNum });
	}
	SortArray.Sort([](const FTeamHumanPlayers& InFirst, const FTeamHumanPlayers& InSecond)
	{
		return InFirst.HumanPlayers > InSecond.HumanPlayers;
	});
	OutTeamNameArray.Empty(SortArray.Num());

	for (const FTeamHumanPlayers& SortData : SortArray)
	{
		OutTeamNameArray.Add(SortData.TeamName);
	}
}

void AIDGameState::FilterTeamsFillPercentage(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam)
{
	struct FTeamFillPercentage
	{
		FName TeamName;
		float FillPercentage;
	};
	TArray<FTeamFillPercentage> SortArray;

	SortArray.Reserve(TeamDataArray.Num());

	for (const FTeamData& SampleTeamData : TeamDataArray)
	{
		if (bNoSpectatorTeam && SampleTeamData.TeamName == FDefaultTeamNames::Spectators)
		{
			continue;
		}
		int32 SampleTeamHumanPlayerNum = GetTeamHumanPlayerNum(SampleTeamData.TeamName);

		SortArray.Add({ SampleTeamData.TeamName, (float)SampleTeamHumanPlayerNum / (float)SampleTeamData.MaxHumanPlayers });
	}
	SortArray.Sort([](const FTeamFillPercentage& InFirst, const FTeamFillPercentage& InSecond)
	{
		return InFirst.FillPercentage > InSecond.FillPercentage;
	});
	OutTeamNameArray.Empty(SortArray.Num());

	for (const FTeamFillPercentage& SortData : SortArray)
	{
		OutTeamNameArray.Add(SortData.TeamName);
	}
}

bool AIDGameState::CanPlayerJoinTeam(const AIDPlayerController* InPlayerController, const FTeamIdentity& InTeamIdentity) const
{
	const FTeamData& TeamData = GetTeamData(InTeamIdentity.TeamName);

	if (TeamData.MaxHumanPlayers == 0)
	{
		UE_LOG(LogServer, Warning, TEXT("CanPlayerJoinTeam() %s can't join team %s: max human players is 0"), *InPlayerController->GetName(), *InTeamIdentity.TeamName.ToString());
		return false;
	}
	if (TeamData.MaxHumanPlayers > 0)
	{
		int32 HumanPlayerNum = GetTeamHumanPlayerNum(InTeamIdentity.TeamName);

		check(HumanPlayerNum <= TeamData.MaxHumanPlayers);

		if (HumanPlayerNum == TeamData.MaxHumanPlayers)
		{
			UE_LOG(LogServer, Verbose, TEXT("CanPlayerJoinTeam() %s can't join team %s: human players limit"), *InPlayerController->GetName(), *InTeamIdentity.TeamName.ToString());
			return false;
		}
	}
	if (InTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		const FUniqueSlot& UniqueSlot = GetTeamUniqueSlot(InTeamIdentity);

		if (UniqueSlot.PlayerState != nullptr)
		{
			UE_LOG(LogServer, Warning, TEXT("CanPlayerJoinTeam() %s can't join team %s: unique slot is already occupied"), *InPlayerController->GetName(), *InTeamIdentity.TeamName.ToString());
			return false;
		}
	}
	if (!K2_CanPlayerJoinTeam(InPlayerController, InTeamIdentity))
	{
		UE_LOG(LogServer, Verbose, TEXT("CanPlayerJoinTeam() %s can't join team %s: blueprint check K2_CanPlayerJoinTeam() cancelled"), *InPlayerController->GetName(), *InTeamIdentity.TeamName.ToString());
		return false;
	}
	return true;
}

bool AIDGameState::K2_CanPlayerJoinTeam_Implementation(const AIDPlayerController* InPlayerController, const FTeamIdentity& InTeamIdentity) const
{
	return true;
}

APlayerCharacter* AIDGameState::GetPlayerCharacterFromRandomTeamUniqueSlot(const FName& InTeamName, const bool bHumansOnly) const
{
	const TArray<FUniqueSlot>& UniqueSlotArray = GetTeamData(InTeamName).UniqueSlotArray;

	TArray<APlayerCharacter*> FilteredCharacters;

	for (const FUniqueSlot& SampleUniqueSlot : UniqueSlotArray)
	{
		if (bHumansOnly && !SampleUniqueSlot.PlayerState)
		{
			continue;
		}
		FilteredCharacters.Add(SampleUniqueSlot.PlayerCharacter);
	}
	return FilteredCharacters.Num() > 0 ? TArray_Random(FilteredCharacters) : nullptr;
}

bool AIDGameState::K2_GetTeamBasedOcclusionOutline_Implementation(const FTeamIdentity& InObserverTeamIdentity, const FTeamIdentity& InTargetTeamIdentity, int32& OutOutlineID) const
{
	if (InObserverTeamIdentity.TeamName == InTargetTeamIdentity.TeamName)
	{
		OutOutlineID = 1;
		return true;
	}
	else if (InObserverTeamIdentity.TeamName == FDefaultTeamNames::Spectators)
	{
		OutOutlineID = 1;
		return true;
	}
	else
	{
		OutOutlineID = 2;
		return false;
	}
}
//~ End Teams

//~ Begin Teams | Visibility
const FTeamBasedVisibilityActorData& AIDGameState::GetTeamBasedVisibilityActorData(AActor* InActor) const
{
	int32 DataIndex = TeamBasedVisibilityActorDataArray.Find(FTeamBasedVisibilityActorData(InActor));

	if (TeamBasedVisibilityActorDataArray.IsValidIndex(DataIndex))
	{
		return TeamBasedVisibilityActorDataArray[DataIndex];
	}
	return FTeamBasedVisibilityActorData::Invalid;
}
	
void AIDGameState::RegisterTeamBasedVisibilityActor(AActor* InActor, const bool bOnlyVisibleFor, const TArray<FName>& InFilterTeams)
{
	TeamBasedVisibilityActorDataArray.AddUnique({ InActor, bOnlyVisibleFor, InFilterTeams });
	UpdateTeamBasedVisibilityActors(InActor);
}
	
void AIDGameState::UnRegisterTeamBasedVisibilityActor(AActor* InActor)
{
	if (TeamBasedVisibilityActorDataArray.RemoveSingleSwap(FTeamBasedVisibilityActorData(InActor)))
	{
		UFrameworkFunctionLibrary::TryUpdateActorHiddenInGameSource(InActor, TEXT("TeamBasedVisibility"), false);
	}
}
	
void AIDGameState::UpdateTeamBasedVisibilityActors(AActor* InSpecificActor)
{
	if (LocalPlayerControllerArray.IsEmpty())
	{
		return;
	}
	if (InSpecificActor)
	{
		int32 DataIndex = TeamBasedVisibilityActorDataArray.Find(FTeamBasedVisibilityActorData(InSpecificActor));

		if (TeamBasedVisibilityActorDataArray.IsValidIndex(DataIndex))
		{
			UpdateTeamBasedVisibilityActor(TeamBasedVisibilityActorDataArray[DataIndex]);
		}
	}
	else
	{
		TeamBasedVisibilityActorDataArray.RemoveSwap(FTeamBasedVisibilityActorData(nullptr));

		for (const FTeamBasedVisibilityActorData& SampleActorData : TeamBasedVisibilityActorDataArray)
		{
			UpdateTeamBasedVisibilityActor(SampleActorData);
		}
	}
}

void AIDGameState::UpdateTeamBasedVisibilityActor(const FTeamBasedVisibilityActorData& InData)
{
	if (LocalPlayerControllerArray.IsEmpty())
	{
		return;
	}
	FName LocalTeamName = LocalPlayerControllerArray[0]->GetTeamName();
	const bool bHideActor = InData.bOnlyVisibleFor != InData.FilterTeams.Contains(LocalTeamName);

	UFrameworkFunctionLibrary::TryUpdateActorHiddenInGameSource(InData.Actor, TEXT("TeamBasedVisibility"), bHideActor);
}
//~ End Teams | Visibility

//~ Begin Damage
float AIDGameState::K2_GetTeamDamageMultiplier_Implementation(const FName& InSourceTeam, const FName& InTargetTeam) const
{
	return InSourceTeam == InTargetTeam ? FriendlyFireDamageMultiplier : 1.0f;
}

float AIDGameState::K2_GetBoneDamageMultiplier_Implementation(const FName& InTargetBoneName) const
{
	if (HighDamageBoneSet.Contains(InTargetBoneName))
	{
		return HighDamageBoneMultiplier;
	}
	else if (LowDamageBoneSet.Contains(InTargetBoneName))
	{
		return LowDamageBoneMultiplier;
	}
	return 1.0f;
}

float AIDGameState::K2_AdjustFallDamage_Implementation(AIDCharacter_Base* InCharacter, float InDamage, float InFallVelocty, const FHitResult& InHitResult) const
{
	return InDamage;
}

void AIDGameState::OnCharacterTookDamage(AIDCharacter_Base* InTargetCharacter, AIDCharacter_Base* InInstigatorCharacter, float InDamage)
{
	check(HasAuthority() && InTargetCharacter);

	AIDPlayerState* TargetPlayerState = InTargetCharacter->GetPlayerState<AIDPlayerState>();

	if (TargetPlayerState)
	{
		TargetPlayerState->AddStatValue(FName(TEXT("DamageTaken:Total")), InDamage);
	}
	if (InInstigatorCharacter)
	{
		if (AIDPlayerState* InstigatorPlayerState = Cast<AIDPlayerState>(InInstigatorCharacter->GetPlayerState()))
		{
			if (InTargetCharacter == InInstigatorCharacter)
			{
				InstigatorPlayerState->AddStatValue(TEXT("DamageTaken:Self"), InDamage);
			}
			else
			{
				if (TargetPlayerState)
				{
					const FName& TakenDamageType = InTargetCharacter->GetTeamName() == InInstigatorCharacter->GetTeamName()
						? TEXT("DamageTaken:Friendly") : TEXT("DamageTaken:Enemy");
					TargetPlayerState->AddStatValue(TakenDamageType, InDamage);
				}
				const FName& CharacterDamageType = FName(TEXT("DamageDealt:") + InTargetCharacter->GetCharacterType().ToString());
				InstigatorPlayerState->AddStatValue(CharacterDamageType, InDamage);

				const FName& DealtDamageType = InTargetCharacter->GetTeamName() == InInstigatorCharacter->GetTeamName()
					? TEXT("DamageDealt:Friendly") : TEXT("DamageDealt:Enemy");
				InstigatorPlayerState->AddStatValue(DealtDamageType, InDamage);
			}
		}
	}
}

void AIDGameState::OnCharacterBlockedDamage(AIDCharacter_Base* InTargetCharacter, AIDCharacter_Base* InInstigatorCharacter, float InDamage)
{
	check(HasAuthority() && InTargetCharacter);

	if (AIDPlayerState* TargetPlayerState = InTargetCharacter->GetPlayerState<AIDPlayerState>())
	{
		TargetPlayerState->AddStatValue(FName(TEXT("DamageBlocked:Total")), InDamage);
	}
}

void AIDGameState::OnCharacterEvadedDamage(AIDCharacter_Base* InTargetCharacter, AIDCharacter_Base* InInstigatorCharacter, float InDamage)
{
	check(HasAuthority() && InTargetCharacter);

	if (AIDPlayerState* TargetPlayerState = InTargetCharacter->GetPlayerState<AIDPlayerState>())
	{
		TargetPlayerState->AddStatValue(FName(TEXT("DamageEvaded:Total")), InDamage);
	}
}
//~ End Damage

//~ Begin Death
void AIDGameState::HandlePawnDied(APawn* InPawn)
{
	check(HasAuthority());

	if (InPawn == nullptr)
	{
		return;
	}
	AController* DiedController = InPawn->GetController();
	AController* InstigatorController = InPawn->LastHitBy;

	TSubclassOf<UDamageType> LastHitByDamageType = nullptr;
	UIDASC_Base* DiedPawnASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(InPawn);

	if (DiedPawnASC)
	{
		LastHitByDamageType = DiedPawnASC->GetLastHitByDamageType();
	}
	AIDPlayerState* DiedPlayerState = DiedController ? Cast<AIDPlayerState>(DiedController->PlayerState) : nullptr;
	AIDPlayerState* InstigatorPlayerState = InstigatorController ? Cast<AIDPlayerState>(InstigatorController->PlayerState) : nullptr;

	if (DiedPlayerState)
	{
		DiedPlayerState->AddStatValue(FName(TEXT("Deaths:Total")), 1.0f);
	}
	if (InstigatorPlayerState)
	{
		//TScriptInterface<IPawnInterface> DiedPawnInterface = InPawn;
		//FText DiedPawnDisplayName = DiedPawnInterface ? DiedPawnInterface->GetPawnDisplayName() : FText::FromString(TEXT("Unknown"));
		TScriptInterface<ITeamInterface> DiedTeamInterface = InPawn;
		//FName DiedPawnTeam = DiedTeamInterface ? DiedTeamInterface->GetTeamName() : FName(TEXT("Other"));

		/*const FText& KillType = DiedTeamInterface && DiedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? FText::FromString(TEXT("Teamkills"))
			: FText::FromString(TEXT("Frags"));*/

		const FString& KillType = DiedTeamInterface && DiedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? TEXT("Teamkills:Total")
			: TEXT("Frags:Total");

		//InstigatorPlayerState->AddStatValue(FName(FString::Printf(TEXT("%s (%s)"), *DiedPawnDisplayName.ToString(), *KillType.ToString())), 1.0f);
		InstigatorPlayerState->AddStatValue(FName(KillType), 1.0f);
	}
	if (K2_ShouldNotifyPawnDied(InPawn))
	{
		NetMulticast_OnPawnDied(InPawn->GetClass(), LastHitByDamageType, DiedPlayerState, InstigatorController ? InstigatorController->GetPawn() : nullptr);
	}
}

bool AIDGameState::K2_ShouldNotifyPawnDied_Implementation(APawn* InPawn) const
{
	return InPawn && InPawn->GetClass()->ImplementsInterface(UPawnInterface::StaticClass());
}

void AIDGameState::NetMulticast_OnPawnDied_Implementation(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn)
{
	K2_OnPawnDied(InDiedPawnClass, InLastHitByDamageType, InDiedPlayerState, InInstigatorPawn);
	OnPawnDiedDelegate.Broadcast(InDiedPawnClass, InLastHitByDamageType, InDiedPlayerState, InInstigatorPawn);
}
//~ End Death

//~ Begin Spectating
AActor* AIDGameState::K2_GetNextSpectatingViewTargetFor_Implementation(AIDPlayerController* InPlayerController, int32 InSwitchDirection)
{
	return InPlayerController->GetNextSpectatingPlayerPawn(InSwitchDirection);
}

void AIDGameState::K2_GetSpectatingViewTargetBlendParams_Implementation(AIDPlayerController* InPlayerController, AActor* InViewTarget, FViewTargetTransitionParams& OutParams)
{
	OutParams = FViewTargetTransitionParams();
	OutParams.BlendTime = 0.2f;
}
//~ End Spectating

//~ Begin Incap
void AIDGameState::HandlePlayerCharacterIncapped(APlayerCharacter* InPlayerCharacter)
{
	check(HasAuthority());

	if (InPlayerCharacter == nullptr)
	{
		return;
	}
	AController* InstigatorController = InPlayerCharacter->LastHitBy;

	TSubclassOf<UDamageType> LastHitByDamageType = nullptr;
	UIDASC_Character* IncappedCharacterASC = InPlayerCharacter->GetCharacterASC();

	if (IncappedCharacterASC)
	{
		LastHitByDamageType = IncappedCharacterASC->GetLastHitByDamageType();
	}
	AIDPlayerState* IncappedPlayerState = InPlayerCharacter->GetPlayerState<AIDPlayerState>();
	AIDPlayerState* InstigatorPlayerState = InstigatorController ? Cast<AIDPlayerState>(InstigatorController->PlayerState) : nullptr;

	if (IncappedPlayerState)
	{
		IncappedPlayerState->AddStatValue(FName(TEXT("Incaps:Self")), 1.0f);
	}
	if (InstigatorPlayerState)
	{
		//FText IncappedPawnDisplayName = InPlayerCharacter->GetPawnDisplayName();

		TScriptInterface<ITeamInterface> IncappedTeamInterface = InPlayerCharacter;

		/*const FText& IncapType = IncappedTeamInterface && IncappedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? FText::FromString(TEXT("Team incaps"))
			: FText::FromString(TEXT("Enemy incaps"));*/

		const FString& IncapType = IncappedTeamInterface && IncappedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? TEXT("Incaps:ToTeam")
			: TEXT("Incaps:ToEnemy");

		//InstigatorPlayerState->AddStatValue(FName(FString::Printf(TEXT("%s (%s)"), *IncappedPawnDisplayName.ToString(), *IncapType.ToString())), 1.0f);
		InstigatorPlayerState->AddStatValue(FName(*IncapType), 1.0f);
	}
	if (K2_ShouldNotifyPlayerCharacterIncapped(InPlayerCharacter))
	{
		NetMulticast_OnPlayerCharacterIncapped(InPlayerCharacter, LastHitByDamageType, InstigatorController ? InstigatorController->GetPawn() : nullptr);
	}
}

bool AIDGameState::K2_ShouldNotifyPlayerCharacterIncapped_Implementation(APlayerCharacter* InPlayerCharacter) const
{
	return InPlayerCharacter != nullptr;
}

void AIDGameState::NetMulticast_OnPlayerCharacterIncapped_Implementation(APlayerCharacter* InPlayerCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn)
{
	K2_OnPlayerCharacterIncapped(InPlayerCharacter, InLastHitByDamageType, InInstigatorPawn);
	OnPlayerCharacterIncappedDelegate.Broadcast(InPlayerCharacter, InLastHitByDamageType, InInstigatorPawn);
}

void AIDGameState::HandlePlayerCharacterRevived(APlayerCharacter* InRevivedPlayerCharacter, APlayerCharacter* InInstigatorPlayerCharacter)
{
	check(HasAuthority());

	if (InRevivedPlayerCharacter == nullptr)
	{
		return;
	}
	if (AIDPlayerState* InstigatorPlayerState = InInstigatorPlayerCharacter ? InInstigatorPlayerCharacter->GetPlayerState<AIDPlayerState>() : nullptr)
	{
		InstigatorPlayerState->AddStatValue(FName(TEXT("Revives:Total")), 1.0f);
	}
	if (K2_ShouldNotifyPlayerCharacterRevived(InRevivedPlayerCharacter))
	{
		NetMulticast_OnPlayerCharacterRevived(InRevivedPlayerCharacter, InInstigatorPlayerCharacter);
	}
}

bool AIDGameState::K2_ShouldNotifyPlayerCharacterRevived_Implementation(APlayerCharacter* InPlayerCharacter) const
{
	return InPlayerCharacter != nullptr;
}

void AIDGameState::NetMulticast_OnPlayerCharacterRevived_Implementation(APlayerCharacter* InRevivedPlayerCharacter, APlayerCharacter* InRevivingPlayerCharacter)
{
	K2_OnPlayerCharacterRevived(InRevivedPlayerCharacter, InRevivingPlayerCharacter);
	OnPlayerCharacterRevivedDelegate.Broadcast(InRevivedPlayerCharacter, InRevivingPlayerCharacter);
}
//~ End Incap

//~ Begin Impact
void AIDGameState::Local_CreateBulletTracerFX(const FFirearmData& InFirearmData, const FVector& InStart, const FVector& InEnd)
{
	check(!IsNetMode(ENetMode::NM_DedicatedServer));

	const FVector& TracerVector = InEnd - InStart;
	const FRotator& TracerRotation = TracerVector.Rotation();

	if (InFirearmData.BulletData.TracerFX)
	{
		UNiagaraComponent* TracerFXComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), InFirearmData.BulletData.TracerFX, InStart, TracerRotation);
		TracerFXComponent->SetFloatParameter(TEXT("Scale"), InFirearmData.BulletData.TracerFXScale);
		TracerFXComponent->SetFloatParameter(TEXT("Length"), TracerVector.Size());
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, TEXT("AIDGameState::Local_CreateBulletTracerFX() Invalid TracerFX!"));
	}
}

void AIDGameState::Local_CreateBulletImpactFX(const FFirearmData& InFirearmData, const FHitResult& InHitResult)
{
	check(!IsNetMode(ENetMode::NM_DedicatedServer));

	FVector DecalSize = FVector::OneVector * InFirearmData.BulletData.ImpactFXScale;
	DecalSize.X = 5.0f;

	UMaterialInterface* DecalMaterial = nullptr;
	UNiagaraSystem* ImpactFX = nullptr;
	K2_GetShootTracerImpactDecalMaterialAndFX(InHitResult, InFirearmData, DecalMaterial, ImpactFX);

	UPrimitiveComponent* AttachComponent = InHitResult.GetComponent();

	FVector ImpactLocation = InHitResult.ImpactPoint;
	FRotator ImpactRotation = (ImpactLocation - InHitResult.TraceStart).Rotation();
	//FRotator ImpactRotation = FRotator(FQuat::Slerp(InHitResult.Normal.ToOrientationQuat(), FQuat(InTracerRotation).Inverse(), 0.9f));

	if (DecalMaterial)
	{
		UDecalComponent* ImpactDecalComponent = NewObject<UDecalComponent>(AttachComponent ? AttachComponent->GetOwner() : GetWorld()->GetWorldSettings());
		ImpactDecalComponent->bAllowAnyoneToDestroyMe = true;
		ImpactDecalComponent->SetDecalMaterial(DecalMaterial);
		ImpactDecalComponent->DecalSize = DecalSize;
		ImpactDecalComponent->SetUsingAbsoluteScale(true);
		ImpactDecalComponent->SetFadeScreenSize(0.005f);
		ImpactDecalComponent->SetFadeOut(ShootImpactDecalLifeSpan * 0.5f, ShootImpactDecalLifeSpan * 0.5f, false);
		ImpactDecalComponent->SetSortOrder(5);
		ImpactDecalComponent->RegisterComponent();

		if (AttachComponent)
		{
			ImpactDecalComponent->AttachToComponent(AttachComponent, FAttachmentTransformRules(EAttachmentRule::KeepRelative, true));
		}
		ImpactDecalComponent->SetWorldLocationAndRotation(ImpactLocation, ImpactRotation);
		//DrawDebugBox(GetWorld(), InLocation, InDecalSize, InRotation.Quaternion(), FColor::Red, false, ShootImpactDecalLifeSpan, SDPG_World, 1.0f);
	}
	if (ImpactFX)
	{
		UNiagaraComponent* ImpactFXComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactFX, ImpactLocation, ImpactRotation);
	}
}

void AIDGameState::Local_CreatePhysicsImpactFX(const FVector& InImpactLocation, const FRotator& InImpactRotation, EPhysicalSurface InSurface, float InImpactVelocity)
{
	UWorld* World = GetWorld();
	check(World);

	int32 ImpactStrength = INDEX_NONE;
	float ImpactVolumeMultiplier = 1.0f;

	if (InImpactVelocity > PhysicsImpactHeavyThreshold)
	{
		ImpactStrength = 2;
	}
	else if (InImpactVelocity > PhysicsImpactMediumThreshold)
	{
		ImpactStrength = 1;
	}
	else
	{
		ImpactStrength = 0;
		ImpactVolumeMultiplier = InImpactVelocity / PhysicsImpactMediumThreshold;
	}
	UNiagaraSystem* ImpactParticles = nullptr;
	USoundBase* ImpactSound = nullptr;
	K2_GetPhysicsImpactFX(InSurface, ImpactStrength, ImpactParticles, ImpactSound);

	if (ImpactParticles)
	{
		UNiagaraComponent* ParticlesComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactParticles, InImpactLocation, InImpactRotation);
	}
	if (ImpactSound)
	{
		if (FAudioDeviceHandle AudioDevice = World->GetAudioDevice())
		{
			TArray<FAudioParameter> ParameterArray = {{"Strength", ImpactStrength}};
			AudioDevice->PlaySoundAtLocation(ImpactSound, World, ImpactVolumeMultiplier, 1.0f, 0.0f, InImpactLocation, InImpactRotation, nullptr, nullptr, &ParameterArray, nullptr);
		}
	}
}
//~ End Impact

//~ Begin Flashlight
bool AIDGameState::K2_CanCharacterActivateFlashlight_Implementation(const AIDCharacter_Base* InCharacter) const
{
	return true;
}

bool AIDGameState::K2_CanCharacterDeactivateFlashlight_Implementation(const AIDCharacter_Base* InCharacter) const
{
	return true;
}
//~ End Flashlight

//~ Begin FX
void AIDGameState::NetMulticast_CreateWorldFX_Implementation(const FVector& InLocation, UNiagaraSystem* InNiagaraFX)
{
	if (!IsNetMode(ENetMode::NM_DedicatedServer))
	{
		UNiagaraComponent* NiagaraFXComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, InNiagaraFX, InLocation, FRotator::ZeroRotator);
	}
}
//~ End FX

//~ Begin Explosion
//~ End Explosion

//~ Begin Flash
void AIDGameState::CreateFlashImpactOnly(const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration)
{
	check(HasAuthority());

	const float RadiusSquared = InRadius * InRadius;

	TArray<AActor*> AffectedActorArray;
	UKismetSystemLibrary::SphereOverlapActors(this, InLocation, InRadius, TArray<TEnumAsByte<EObjectTypeQuery>>(), ACharacter::StaticClass(), {}, AffectedActorArray);

	for (AActor* SampleAffectedActor : AffectedActorArray)
	{
		if (AIDCharacter_Base* SampleAffectedCharacter = Cast<AIDCharacter_Base>(SampleAffectedActor))
		{
			const float DistanceSquared = (SampleAffectedActor->GetActorLocation() - InLocation).SizeSquared();
			const float DurationFalloff = 1.0f - DistanceSquared / RadiusSquared;

			const float FinalDuration = InFlashMaxDuration * DurationFalloff;
			SampleAffectedCharacter->ApplyFlash(FinalDuration);
		}
	}
}
//~ End Flash

//~ Begin Sequencer
void AIDGameState::SetupAndPlayReplicatedSequence(ULevelSequencePlayer* InSequencePlayer, const TArray<FName>& InTeamFilterArray)
{
	check(HasAuthority() && InSequencePlayer);

	ClearReplicatedSequenceData();

	ReplicatedSequenceData = { InSequencePlayer, InTeamFilterArray, GetServerWorldTimeSeconds() };

	ReplicatedSequenceData.SequencePlayer->OnStop.AddDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
	ReplicatedSequenceData.SequencePlayer->OnFinished.AddDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
	
	UpdateReplicatedSequenceState();
}

void AIDGameState::UpdateReplicatedSequenceState()
{
	if (ReplicatedSequenceData.SequencePlayer == nullptr)
	{
		return;
	}
	if (!ReplicatedSequenceData.TeamFilterArray.IsEmpty())
	{
		for (AIDPlayerController* LocalPlayerContoller : LocalPlayerControllerArray)
		{
			if (!ReplicatedSequenceData.TeamFilterArray.Contains(LocalPlayerContoller->GetTeamName()))
			{
				ReplicatedSequenceData.SequencePlayer->Stop();
				return;
			}
		}
	}
	float StartTime = GetServerWorldTimeSeconds() - ReplicatedSequenceData.StartWorldTime; // Delay of local state update
	if (StartTime < 0.5f)
	{
		StartTime = 0.0f;
	}
	StartTime *= ReplicatedSequenceData.SequencePlayer->GetPlayRate(); // Sequence time already passed
	StartTime += (float)ReplicatedSequenceData.SequencePlayer->GetCurrentTime().AsSeconds(); // Consider start offset

	ReplicatedSequenceData.SequencePlayer->Play();
	ReplicatedSequenceData.SequencePlayer->SetPlaybackPosition(FMovieSceneSequencePlaybackParams(StartTime, EUpdatePositionMethod::Jump));
}

void AIDGameState::ClearReplicatedSequenceData()
{
	check(HasAuthority());

	if (ReplicatedSequenceData.SequencePlayer)
	{
		ReplicatedSequenceData.SequencePlayer->OnStop.RemoveDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
		ReplicatedSequenceData.SequencePlayer->OnFinished.RemoveDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
	}
	ReplicatedSequenceData = FReplicatedSequenceData();
}

void AIDGameState::OnRep_ReplicatedSequenceData(const FReplicatedSequenceData& InOldReplicatedSequenceData)
{
	if (InOldReplicatedSequenceData.SequencePlayer)
	{
		InOldReplicatedSequenceData.SequencePlayer->Stop();
	}
	UpdateReplicatedSequenceState();
}
//~ End Sequencer

//~ Begin Footsteps
void AIDGameState::OnCharacterStep(AIDCharacter_Base* InCharacter, const FName& InSocketName)
{
	bool bTryPlayDefaultStepSound = false;
	K2_OnCharacterStep(InCharacter, InSocketName, bTryPlayDefaultStepSound);

	if (bTryPlayDefaultStepSound)
	{
		UCharacterMovementComponent* CharacterMovementComponent = InCharacter->GetCharacterMovement();
		TryPlayDefaultCharacterStepSound(InCharacter, InSocketName, FMath::Min(CharacterMovementComponent->Velocity.Size() / 800.0f, 1.0f));
	}
}

void AIDGameState::K2_OnCharacterStep_Implementation(AIDCharacter_Base* InCharacter, const FName& InSocketName, bool& bTryPlayDefaultStepSound)
{
	bTryPlayDefaultStepSound = true;
}

void AIDGameState::TryPlayDefaultCharacterStepSound(AIDCharacter_Base* InCharacter, const FName& InSocketName, float InStepStrength)
{
	UWorld* World = GetWorld();
	check(World);

	USkeletalMeshComponent* CharacterMesh = InCharacter->GetThirdPersonMesh();
	FVector StepLocation = CharacterMesh->GetSocketLocation(InSocketName);
	FRotator StepRotation = CharacterMesh->GetSocketRotation(InSocketName);

	UCapsuleComponent* CharacterCapsuleComponent = InCharacter->GetCapsuleComponent();
	StepLocation.Z = CharacterCapsuleComponent->GetComponentLocation().Z - InCharacter->GetDefaultHalfHeight();

	const FName& CharacterCollisionProfileName = CharacterCapsuleComponent->GetCollisionProfileName();

	FHitResult TraceHitResult;
	if (UKismetSystemLibrary::LineTraceSingleByProfile(this, StepLocation + FVector(0.0f, 0.0f, 16.0f), StepLocation - FVector(0.0f, 0.0f, 16.0f), CharacterCollisionProfileName, false, TArray<AActor*>(), EDrawDebugTrace::None, TraceHitResult, true))
	{
		EPhysicalSurface StepSurface = UGameplayStatics::GetSurfaceType(TraceHitResult);

		if (USoundBase* StepSound = K2_GetSurfaceStepSound(StepSurface))
		{
			//UGameplayStatics::PlaySoundAtLocation(this, StepSound, StepLocation, InCharacter->GetActorRotation(), InVolumeMultiplier);

			if (FAudioDeviceHandle AudioDevice = World->GetAudioDevice())
			{
				//float StepVolume = FMath::Max(InStepStrength * 0.5f, 0.1f);

				//UE_LOG(LogServer, Log, TEXT("StepVolume %f"), StepVolume);

				TArray<FAudioParameter> ParameterArray = { {"Strength", InStepStrength} };
				AudioDevice->PlaySoundAtLocation(StepSound, World, 1.0f, 1.0f, 0.0f, StepLocation, StepRotation, nullptr, nullptr, &ParameterArray, nullptr);
			}
			float AIMaxHearingRange = 2000.0f;
			UAISense_Hearing::ReportNoiseEvent(this, StepLocation, InStepStrength, InCharacter, AIMaxHearingRange);
		}
	}
}
//~ End Footsteps

//~ Begin Interact
bool AIDGameState::K2_CanCharacterPickUpItem_Implementation(const AIDCharacter_Base* InCharacter, const AIDItem* InItem) const
{
	return true;
}

bool AIDGameState::K2_CanCharacterUseSupplyBag_Implementation(const AIDCharacter_Base* InCharacter, const AIDSupplyBag* InSupplyBag) const
{
	return true;
}

float AIDGameState::K2_GetInteractMaxDistance_Implementation(const TScriptInterface<IInteractInterface>& InSourceInteractInterface) const
{
	return 250.0f;
}
//~ End Interact

//~ Begin Items
float AIDGameState::K2_GetItemQualityOverrideFor_Implementation(const APawn* InPawn, const FName& InItemName, float InDefaultQuality) const
{
	return InDefaultQuality;
}
//~ End Items

//~ Begin Vehicles
bool AIDGameState::K2_CanCharacterEnterVehicle_Implementation(const AIDCharacter_Base* InCharacter, const AIDVehicle* InVehicle) const
{
	return true;
}

bool AIDGameState::K2_CanCharacterLeaveVehicle_Implementation(const AIDCharacter_Base* InCharacter, const AIDVehicle* InVehicle) const
{
	return true;
}
//~ End Vehicles

//~ Begin Phases
void AIDGameState::SetCurrentPhase(const FName& InNewPhase)
{
	check(HasAuthority());

	if (!GetWorld() || GetWorld()->bIsTearingDown)
	{
		return;
	}
	FName OldPhase = CurrentPhase;
	CurrentPhase = InNewPhase;

	if (HasAuthority())
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
		check(IDGameMode);

		IDGameMode->K2_OnPhaseEnded(OldPhase);
		IDGameMode->K2_OnPhaseStarted(CurrentPhase);

		if (AIDLevelScriptActor* IDLevelScriptActor = IDGameMode->GetIDLevelScriptActor())
		{
			IDLevelScriptActor->K2_OnPhaseEnded(OldPhase);
			IDLevelScriptActor->K2_OnPhaseStarted(CurrentPhase);
		}
	}
	OnRep_CurrentPhase(OldPhase);
}

void AIDGameState::OnRep_CurrentPhase(const FName& InOldPhase)
{
	K2_OnPhaseEnded(InOldPhase);
	K2_OnPhaseStarted(CurrentPhase);
	OnPhaseChangedDelegate.Broadcast(InOldPhase, CurrentPhase);
}
//~ End Phases

//~ Begin Widgets
//~ End Widgets

//~ Begin PopUp
void AIDGameState::OnRep_PopUpInfo()
{
	OnPopUpInfoChanged.Broadcast();
}
//~ End PopUp

//~ Begin GhostMode
void AIDGameState::SetGhostModeLocked(bool bInLocked)
{
	bGhostModeLocked = bInLocked;
}
//~ End GhostMode

//~ Begin Freeze
void AIDGameState::SetAllCharactersFreeze(const bool bInFreeze)
{
	check(ClassData.FreezeEffectClass);

	for (TActorIterator<AIDCharacter_Base> SampleCharacter(GetWorld()); SampleCharacter; ++SampleCharacter)
	{
		if (bInFreeze)
		{
			SampleCharacter->GetCharacterASC()->TryApplyGameplayEffectByClass(ClassData.FreezeEffectClass);
		}
		else
		{
			SampleCharacter->GetCharacterASC()->TryRemoveGameplayEffectByClass(ClassData.FreezeEffectClass, 1);
		}
	}
}
//~ End Freeze

//~ Begin Mapping
bool AIDGameState::K2_CanCharacterPressButton_Implementation(const AIDCharacter_Base* InCharacter, const AMeshButton* InButton) const
{
	return true;
}

bool AIDGameState::K2_CanCharacterUseMovableMesh_Implementation(const AIDCharacter_Base* InCharacter, const AMeshMovable_Base* InMovableMesh) const
{
	return true;
}

bool AIDGameState::K2_CanCharacterEnterLadder_Implementation(const AIDCharacter_Base* InCharacter, const ALadder_Spline* InLadder) const
{
	return true;
}

bool AIDGameState::K2_CanCharacterLeaveLadder_Implementation(const AIDCharacter_Base* InCharacter, const ALadder_Spline* InLadder) const
{
	return true;
}
//~ End Mapping

//~ Begin Settings
bool AIDGameState::HasConfigValue(const FName& InKey) const
{
	return ConfigDataAsset ? ConfigDataAsset->HasValue(InKey) : false;
}

const FString& AIDGameState::GetConfigStringValue(const FName& InKey) const
{
	return ConfigDataAsset ? ConfigDataAsset->GetStringValue(InKey) : FDefaultContainers::EmptyString;
}
	
int32 AIDGameState::GetConfigIntValue(const FName& InKey) const
{
	return ConfigDataAsset ? ConfigDataAsset->GetIntValue(InKey) : 0;
}

float AIDGameState::GetConfigFloatValue(const FName& InKey) const
{
	return ConfigDataAsset ? ConfigDataAsset->GetFloatValue(InKey) : 0.0f;
}

bool AIDGameState::GetConfigBoolValue(const FName& InKey) const
{
	return ConfigDataAsset ? ConfigDataAsset->GetBoolValue(InKey) : false;
}
//~ End Settings
	