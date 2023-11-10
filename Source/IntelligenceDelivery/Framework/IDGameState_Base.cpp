// Scientific Ways

#include "Framework/IDGameState_Base.h"

#include "Assets/MapDataAsset.h"
#include "Assets/GameModeDataAsset.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDGameMode_Base.h"
#include "Framework/IDWorldSettings.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "Widgets/IDWidgetSubsystem.h"

AIDGameState_Base::AIDGameState_Base()
{
	ChatMessageLengthLimit = 100;
	GameSettings.SaveGameSlot = TEXT("PIE");
}

//~ Begin Editor
#if WITH_EDITOR
void AIDGameState_Base::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, GameSettings))
		{

		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Replication
void AIDGameState_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin Teams
	DOREPLIFETIME(ThisClass, TeamDataArray);
//~ End Teams
	
//~ Begin Settings
	DOREPLIFETIME(ThisClass, GameSettings);
//~ End Settings
}
//~ End Replication

//~ Begin Initialize
void AIDGameState_Base::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);
}

void AIDGameState_Base::InitGameSettings()
{
	check(HasAuthority());

	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	IDGameInstance->MoveTravelGameSettingsTo(GameSettings);
	IDGameInstance->MoveTravelTeamUniqueSlotClassOverrideDataTo(TeamUniqueSlotClassOverrideDataMap);

	HandleGameModeDataAssetChanged();
	OnGameSettingsChanged.Broadcast();
}

void AIDGameState_Base::BeginPlay() // AActor
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Travel
void AIDGameState_Base::UpdateGameInstanceTravelData() const
{
	check(HasAuthority() && IDGameInstance);

	// Save game settings
	IDGameInstance->UpdateTravelGameSettings(GameSettings);

	// Remember players to wait to join
	IDGameInstance->UpdateTravelJoiningPlayerArray();

	// Remember unique slot classes
	IDGameInstance->UpdateTravelTeamUniqueSlotClassOverrideData(TeamDataArray);
}

bool AIDGameState_Base::K2_ShouldRememberTravelTeamUniqueSlotClassOverrideData_Implementation(const FName& InTeamName, const FUniqueSlot& InUniqueSlot, int32 InSlotIndex) const
{
	return true;
}
//~ End Travel

//~ Begin Players
void AIDGameState_Base::AddPlayerState(APlayerState* InPlayerState)
{
	Super::AddPlayerState(InPlayerState);

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerStateArrayChanged.Broadcast();
	}
	UpdateServerTimeSeconds();
}

void AIDGameState_Base::RemovePlayerState(APlayerState* InPlayerState)
{
	Super::RemovePlayerState(InPlayerState);

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerStateArrayChanged.Broadcast();
	}
}
//~ End Players

//~ Begin Teams | Classes
TSubclassOf<APlayerCharacter> AIDGameState_Base::GetTeamUniqueSlotClassByArrayIndex(const FName& InTeamName, int32 InClassArrayIndex) const
{
	const FTeamDefinition& TeamDefinition = GetTeamDefinition(InTeamName);
	if (!TeamDefinition.UniqueSlotAllowedClassArray.IsValidIndex(InClassArrayIndex))
	{
		return nullptr;
	}
	return TeamDefinition.UniqueSlotAllowedClassArray[InClassArrayIndex];
}

bool AIDGameState_Base::CanSetTeamUniqueSlotClassTo(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex) const
{
	const FTeamDefinition& TeamDefinition = GetTeamDefinition(InTeamIdentity.TeamName);
	const FTeamData& TeamData = GetTeamData(InTeamIdentity.TeamName);

	if (!TeamData.UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex))
	{
		return false;
	}
	if (!TeamDefinition.UniqueSlotAllowedClassArray.IsValidIndex(InClassArrayIndex))
	{
		const FUniqueSlot& TargetUniqueSlot = TeamData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];
		return TargetUniqueSlot.PlayerCharacterClass != nullptr;
	}
	if (!TeamDefinition.bAllowMultiplePlayersPerUniqueSlotClass)
	{
		const TSubclassOf<APlayerCharacter>& SampleClass = TeamDefinition.UniqueSlotAllowedClassArray[InClassArrayIndex];
		check(SampleClass);

		for (const FUniqueSlot& SampleUniqueSlot : TeamData.UniqueSlotArray)
		{
			if (SampleUniqueSlot.PlayerCharacterClass == SampleClass)
			{
				return false;
			}
		}
	}
	return true;
}

bool AIDGameState_Base::TrySetTeamUniqueSlotClassTo(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex)
{
	check(HasAuthority());

	if (CanSetTeamUniqueSlotClassTo(InTeamIdentity, InClassArrayIndex))
	{
		FTeamData& TeamDataEditable = GetTeamDataEditable(InTeamIdentity.TeamName);

		check(TeamDataEditable.UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex));
		FUniqueSlot& SampleUniqueSlot = TeamDataEditable.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];

		TSubclassOf<APlayerCharacter> NewSelectedClass = GetTeamUniqueSlotClassByArrayIndex(InTeamIdentity.TeamName, InClassArrayIndex);
		SampleUniqueSlot.PlayerCharacterClass = NewSelectedClass;

		AIDGameMode_Base* IDGameMode_Base = GetWorld()->GetAuthGameMode<AIDGameMode_Base>();
		check(IDGameMode_Base);

		IDGameMode_Base->HandleTeamUniqueSlotClassChanged(InTeamIdentity);
		OnTeamDataChanged.Broadcast();
		return true;
	}
	return false;
}

TSubclassOf<APlayerCharacter> AIDGameState_Base::GetTeamUniqueSlotSelectedClass(const FTeamIdentity& InTeamIdentity) const
{
	const FTeamData& TeamData = GetTeamData(InTeamIdentity.TeamName);
	if (!TeamData.UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex))
	{
		return nullptr;
	}
	return TeamData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex].PlayerCharacterClass;
}

void AIDGameState_Base::GetTeamFreeUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<APlayerCharacter>>& OutArray)
{
	const FTeamDefinition& TeamDefinition = GetTeamDefinition(InTeamName);
	OutArray = TeamDefinition.UniqueSlotAllowedClassArray;

	if (!TeamDefinition.bAllowMultiplePlayersPerUniqueSlotClass)
	{
		const FTeamData& TeamData = GetTeamData(InTeamName);
		for (const FUniqueSlot& SampleUniqueSlot : TeamData.UniqueSlotArray)
		{
			OutArray.RemoveSwap(SampleUniqueSlot.PlayerCharacterClass);
		}
	}
}

void AIDGameState_Base::AutoFillTeamUniqueSlotClassData()
{
	check(HasAuthority());

	AIDGameMode_Base* IDGameMode_Base = GetWorld()->GetAuthGameMode<AIDGameMode_Base>();
	check(IDGameMode_Base);

	for (FTeamData& SampleTeamData : TeamDataArray)
	{
		TArray<TSubclassOf<APlayerCharacter>> SampleClassArray;
		GetTeamFreeUniqueSlotClassArray(SampleTeamData.TeamName, SampleClassArray);

		const FTeamDefinition& TeamDefinition = GetTeamDefinition(SampleTeamData.TeamName);

		for (int32 SampleIndex = 0; SampleIndex < SampleTeamData.UniqueSlotArray.Num(); ++SampleIndex)
		{
			FUniqueSlot& SampleUniqueSlot = SampleTeamData.UniqueSlotArray[SampleIndex];
			if (SampleUniqueSlot.PlayerCharacterClass == nullptr)
			{
				if (SampleClassArray.Num() <= 0)
				{
					SampleClassArray = TeamDefinition.UniqueSlotAllowedClassArray;
				}
				SampleUniqueSlot.PlayerCharacterClass = TArray_Random(SampleClassArray);
				SampleClassArray.RemoveSwap(SampleUniqueSlot.PlayerCharacterClass);
				IDGameMode_Base->HandleTeamUniqueSlotClassChanged({ SampleTeamData.TeamName, SampleIndex });
			}
		}
	}
	OnTeamDataChanged.Broadcast();
}
//~ End Teams | Classes

//~ Begin Teams
const TArray<FTeamDefinition>& AIDGameState_Base::GetTeamDefinitionArray() const
{
	return GameSettings.GameModeDataAsset ? GameSettings.GameModeDataAsset->TeamDefinitionArray : FTeamDefinition::EmptyArray;
}

const FTeamDefinition& AIDGameState_Base::GetTeamDefinition(const FName& InTeamName) const
{
	return GameSettings.GameModeDataAsset ? GameSettings.GameModeDataAsset->GetTeamDefinition(InTeamName) : FTeamDefinition::None;
}

bool AIDGameState_Base::HasTeamData(const FName& InTeamName) const
{
	for (const FTeamData& SampleTeamData : TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return true;
		}
	}
	return false;
}

const FTeamData& AIDGameState_Base::GetTeamData(const FName& InTeamName) const
{
	for (const FTeamData& SampleTeamData : TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return SampleTeamData;
		}
	}
	return FTeamData::None;
}

FTeamData& AIDGameState_Base::GetTeamDataEditable(const FName& InTeamName)
{
	return const_cast<FTeamData&>(GetTeamData(InTeamName));
}

const TArray<FUniqueSlot>& AIDGameState_Base::GetTeamUniqueSlotArray(const FName& InTeamName) const
{
	const FTeamData& TeamData = GetTeamData(InTeamName);
	return TeamData.UniqueSlotArray;
}

void AIDGameState_Base::GetTeamFreeUniqueSlotIndexArray(const FName& InTeamName, TArray<int32>& OutArray) const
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

int32 AIDGameState_Base::GetTeamUniqueSlotNum(const FName& InTeamName) const
{
	return GetTeamUniqueSlotArray(InTeamName).Num();
}

const FUniqueSlot& AIDGameState_Base::GetTeamUniqueSlot(const FTeamIdentity& InTeamIdentity) const
{
	const TArray<FUniqueSlot>& UniqueSlotArray = GetTeamUniqueSlotArray(InTeamIdentity.TeamName);
	check(UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex));

	return UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];
}

FUniqueSlot& AIDGameState_Base::GetTeamUniqueSlotEditable(const FTeamIdentity& InTeamIdentity)
{
	FTeamData& TeamData = GetTeamDataEditable(InTeamIdentity.TeamName);

	TArray<FUniqueSlot>& UniqueSlotArray = TeamData.UniqueSlotArray;
	check(UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex));

	return UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];
}

int32 AIDGameState_Base::GetTeamScore(const FName& InTeamName) const
{
	const FTeamData& TeamData = GetTeamData(InTeamName);
	return TeamData.TeamScore;
}
void AIDGameState_Base::GetTeamPlayerStateArray(const FName& InTeamName, TArray<AIDPlayerState*>& OutArray, const bool bHumansOnly, const bool bSkipBotsWithoutPawn, const bool bSkipUniqueSlots) const
{
	UE_LOG(LogServer, Verbose, TEXT("AIDGameState_Base::GetTeamPlayerStateArray() %i"), InTeamName);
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

void AIDGameState_Base::GetTeamUniqueSlotPlayerStateArray(const FName& InTeamName, TArray<AIDPlayerState*>& OutPlayerStateArray, const bool bHumansOnly) const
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

int32 AIDGameState_Base::GetTeamHumanPlayerNum(const FName& InTeamName) const
{
	int32 OutNum = 0;

	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		if (ITeamInterface* SampleTeamInterface = Cast<ITeamInterface>(Iterator->Get()))
		{
			if (SampleTeamInterface->GetTeamName() == InTeamName)
			{
				++OutNum;
			}
		}
	}
	return OutNum;
}

void AIDGameState_Base::GetTeamWithLeastHumanPlayers(FName& OutTeamName, const bool bNoSpectatorTeam)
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

void AIDGameState_Base::FilterTeamsHumanPlayers(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam)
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

void AIDGameState_Base::FilterTeamsFillPercentage(TArray<FName>& OutTeamNameArray, const bool bNoSpectatorTeam)
{
	if (GameSettings.GameModeDataAsset == nullptr)
	{
		UE_LOG(LogServer, Warning, TEXT("AIDGameState_Base::FilterTeamsFillPercentage() GameModeDataAsset is nullptr! Cancelled."));
		return;
	}
	struct FTeamFillPercentage
	{
		FName TeamName;
		float FillPercentage;
	};
	TArray<FTeamFillPercentage> SortArray;
	SortArray.Reserve(TeamDataArray.Num());

	for (const FTeamDefinition& SampleTeamDefinition : GameSettings.GameModeDataAsset->TeamDefinitionArray)
	{
		if (bNoSpectatorTeam && SampleTeamDefinition.TeamName == FDefaultTeamNames::Spectators)
		{
			continue;
		}
		int32 SampleTeamHumanPlayerNum = GetTeamHumanPlayerNum(SampleTeamDefinition.TeamName);
		SortArray.Add({ SampleTeamDefinition.TeamName, (float)SampleTeamHumanPlayerNum / (float)SampleTeamDefinition.MaxHumanPlayers });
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

const FUniqueSlot& AIDGameState_Base::TryFindTeamUniqueSlotWithCharacterClass(const FName& InTeamName, const TSubclassOf<class APlayerCharacter>& InPlayerCharacterClass, int32& OutUniqueSlotIndex) const // AIDGameState_Base
{
	const FTeamData& TeamData = GetTeamData(InTeamName);

	for (int32 SampleIndex = 0; SampleIndex < TeamData.UniqueSlotArray.Num(); ++SampleIndex)
	{
		if (TeamData.UniqueSlotArray[SampleIndex].PlayerCharacterClass == InPlayerCharacterClass)
		{
			OutUniqueSlotIndex = SampleIndex;
			return TeamData.UniqueSlotArray[SampleIndex];
		}
	}
	OutUniqueSlotIndex = INDEX_NONE;
	return FUniqueSlot::Invalid;
}

bool AIDGameState_Base::CanPlayerJoinTeam(const AIDPlayerState* InPlayerState, const FTeamIdentity& InTeamIdentity) const
{
	if (!HasTeamData(InTeamIdentity.TeamName))
	{
		UE_LOG(LogServer, Verbose, TEXT("AIDGameState_Base::CanPlayerJoinTeam() %s can't join team %s: team is not registered."), *InPlayerState->GetName(), *InTeamIdentity.TeamName.ToString());
		return false;
	}
	const FTeamDefinition& TeamDefinition = GetTeamDefinition(InTeamIdentity.TeamName);
	const FTeamData& TeamData = GetTeamData(InTeamIdentity.TeamName);

	if (TeamDefinition.MaxHumanPlayers == 0)
	{
		UE_LOG(LogServer, Verbose, TEXT("AIDGameState_Base::CanPlayerJoinTeam() %s can't join team %s: max human players is 0."), *InPlayerState->GetName(), *InTeamIdentity.TeamName.ToString());
		return false;
	}
	if (TeamDefinition.MaxHumanPlayers > 0)
	{
		int32 HumanPlayerNum = GetTeamHumanPlayerNum(InTeamIdentity.TeamName);
		check(HumanPlayerNum <= TeamDefinition.MaxHumanPlayers);
		if (HumanPlayerNum == TeamDefinition.MaxHumanPlayers)
		{
			UE_LOG(LogServer, Verbose, TEXT("AIDGameState_Base::CanPlayerJoinTeam() %s can't join team %s: human players limit."), *InPlayerState->GetName(), *InTeamIdentity.TeamName.ToString());
			return false;
		}
	}
	if (InTeamIdentity.UniqueSlotIndex != INDEX_NONE)
	{
		if (!GetTeamUniqueSlotArray(InTeamIdentity.TeamName).IsValidIndex(InTeamIdentity.UniqueSlotIndex))
		{
			UE_LOG(LogServer, Verbose, TEXT("AIDGameState_Base::CanPlayerJoinTeam() %s can't join team %s: unique slot \"%i\" is not valid."), *InPlayerState->GetName(), *InTeamIdentity.TeamName.ToString(), InTeamIdentity.UniqueSlotIndex);
			return false;
		}
		const FUniqueSlot& UniqueSlot = GetTeamUniqueSlot(InTeamIdentity);
		if (UniqueSlot.PlayerState != nullptr)
		{
			UE_LOG(LogServer, Verbose, TEXT("AIDGameState_Base::CanPlayerJoinTeam() %s can't join team %s: unique slot is already occupied."), *InPlayerState->GetName(), *InTeamIdentity.TeamName.ToString());
			return false;
		}
	}
	if (!K2_CanPlayerJoinTeam(InPlayerState, InTeamIdentity))
	{
		UE_LOG(LogServer, Verbose, TEXT("AIDGameState_Base::CanPlayerJoinTeam() %s can't join team %s: blueprint check K2_CanPlayerJoinTeam() cancelled."), *InPlayerState->GetName(), *InTeamIdentity.TeamName.ToString());
		return false;
	}
	return true;
}

bool AIDGameState_Base::K2_CanPlayerJoinTeam_Implementation(const AIDPlayerState* InPlayerState, const FTeamIdentity& InTeamIdentity) const
{
	return true;
}

void AIDGameState_Base::OnRep_TeamDataArray()
{
	OnTeamDataChanged.Broadcast();
}

const FTeamUniqueSlotClassOverrideData& AIDGameState_Base::GetTeamUniqueSlotClassOverrideData(const FName& InTeamName) const
{
	if (const FTeamUniqueSlotClassOverrideData* DataPtr = TeamUniqueSlotClassOverrideDataMap.Find(InTeamName))
	{
		return *DataPtr;
	}
	return FTeamUniqueSlotClassOverrideData::None;
}

TSubclassOf<APlayerCharacter> AIDGameState_Base::K2_GetNewTeamUniqueSlotFallbackClass_Implementation(const FName& InTeamName, int32 InUniqueSlotIndex) const
{
	return nullptr;
}

FTeamData& AIDGameState_Base::AddNewTeam(const FName& InTeamName, int32 InUniqueSlotNum, const TArray<TSubclassOf<APlayerCharacter>>& InUniqueSlotAllowedClassArray, int32 InMaxHumanPlayers)
{
	check(HasAuthority());

	// Try override
	for (int32 SampleIndex = 0; SampleIndex < TeamDataArray.Num(); ++SampleIndex)
	{
		FTeamData& SampleTeamData = TeamDataArray[SampleIndex];

		if (SampleTeamData.TeamName == InTeamName)
		{
			SampleTeamData = FTeamData(InTeamName, InUniqueSlotNum);
			return SampleTeamData;
		}
	}
	FTeamData& OutTeamData = TeamDataArray.Add_GetRef(FTeamData(InTeamName, InUniqueSlotNum));
	ITeamInterface::RegisterTeamName(InTeamName);

	if (OutTeamData.UniqueSlotArray.Num() > 0)
	{
		if (const FTeamUniqueSlotClassOverrideData* ClassOverrideDataPtr = TeamUniqueSlotClassOverrideDataMap.Find(InTeamName))
		{
			TArray<TSubclassOf<APlayerCharacter>> ClassArray;
			ClassOverrideDataPtr->IndexClassMap.GenerateValueArray(ClassArray);

			for (int32 SampleIndex = 0; SampleIndex < OutTeamData.UniqueSlotArray.Num(); ++SampleIndex)
			{
				if (const TSubclassOf<APlayerCharacter>* ClassPtr = ClassOverrideDataPtr->IndexClassMap.Find(SampleIndex))
				{
					OutTeamData.UniqueSlotArray[SampleIndex].PlayerCharacterClass = *ClassPtr;
				}
				else if (TSubclassOf<APlayerCharacter> FallbackClass = K2_GetNewTeamUniqueSlotFallbackClass(InTeamName, SampleIndex))
				{
					OutTeamData.UniqueSlotArray[SampleIndex].PlayerCharacterClass = FallbackClass;
				}
			}
		}
	}
	OnTeamDataChanged.Broadcast();
	return OutTeamData;
}

void AIDGameState_Base::RemoveTeam(const FName& InTeamName)
{
	check(HasAuthority());

	AIDGameMode_Base* IDGameMode_Base = GetWorld()->GetAuthGameMode<AIDGameMode_Base>();
	check(IDGameMode_Base);

	int32 TeamArrayIndex = INDEX_NONE;

	for (int32 SampleIndex = 0; SampleIndex < TeamDataArray.Num(); ++SampleIndex)
	{
		if (TeamDataArray[SampleIndex].TeamName == InTeamName)
		{
			TeamArrayIndex = SampleIndex;
			break;
		}
	}
	if (TeamDataArray.IsValidIndex(TeamArrayIndex))
	{
		TeamDataArray.RemoveAt(TeamArrayIndex);

		for (APlayerState* SamplePlayerState : PlayerArray)
		{
			if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
			{
				if (IDPlayerState->GetTeamName() == InTeamName)
				{
					IDGameMode_Base->OnPlayerLeaveTeam(IDPlayerState, IDPlayerState->GetTeamIdentity());
				}
			}
		}
		ITeamInterface::UnRegisterTeamName(InTeamName);
	}
}

void AIDGameState_Base::UpdateTeamDataFromGameModeDataAsset()
{
	check(HasAuthority());

	if (GameSettings.GameModeDataAsset != nullptr)
	{
		AIDGameMode_Base* IDGameMode_Base = GetWorld()->GetAuthGameMode<AIDGameMode_Base>();
		check(IDGameMode_Base);

		struct FPlayerPreviousGameModeTeamData
		{
			AIDPlayerState* PlayerState;
			FTeamIdentity TeamIdentity;
		};
		TArray<FPlayerPreviousGameModeTeamData> PreviousGameModeTeamData;

		for (APlayerState* SamplePlayerState : PlayerArray)
		{
			if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
			{
				if (!IDPlayerState->IsABot() && HasTeamData(IDPlayerState->GetTeamName()))
				{
					PreviousGameModeTeamData.Add({ IDPlayerState, IDPlayerState->GetTeamIdentity() });
					IDGameMode_Base->OnPlayerLeaveTeam(IDPlayerState, IDPlayerState->GetTeamIdentity());
				}
			}
		}
		while (TeamDataArray.Num() > 0)
		{
			int32 TeamNum = TeamDataArray.Num();
			RemoveTeam(TeamDataArray[0].TeamName);
			check(TeamDataArray.Num() != TeamNum);
		}
		TeamDataArray.Reserve(GameSettings.GameModeDataAsset->TeamDefinitionArray.Num());
		for (const FTeamDefinition& SampleTeamDefinition : GameSettings.GameModeDataAsset->TeamDefinitionArray)
		{
			int32 UniqueSlotNum = SampleTeamDefinition.UniqueSlotNum;
			int32 MaxHumanPlayers = SampleTeamDefinition.MaxHumanPlayers;
			AddNewTeam(SampleTeamDefinition.TeamName, UniqueSlotNum, SampleTeamDefinition.UniqueSlotAllowedClassArray, MaxHumanPlayers);
		}
		for (const FPlayerPreviousGameModeTeamData& SampleData : PreviousGameModeTeamData)
		{
			if (CanPlayerJoinTeam(SampleData.PlayerState, SampleData.TeamIdentity))
			{
				IDGameMode_Base->OnPlayerJoinTeam(SampleData.PlayerState, SampleData.TeamIdentity);
			}
			else if (CanPlayerJoinTeam(SampleData.PlayerState, { SampleData.TeamIdentity.TeamName, INDEX_NONE }))
			{
				IDGameMode_Base->OnPlayerJoinTeam(SampleData.PlayerState, { SampleData.TeamIdentity.TeamName, INDEX_NONE });
			}
		}
		IDGameMode_Base->RestartAllPlayerControllers();
	}
}
//~ End Teams

//~ Begin Chat
FString AIDGameState_Base::K2_ModifyChatMessage_Implementation(AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly) const
{
	FString OutString = InMessageString.TrimStartAndEnd();
	if (OutString.Len() > ChatMessageLengthLimit)
	{
		OutString.LeftInline(ChatMessageLengthLimit);
	}
	return OutString;
}

void AIDGameState_Base::NetMulticast_OnSendChatMessage_Implementation(AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly)
{
	OnSendChatMessageDelegate.Broadcast(InSenderPlayerState, InMessageString, bTeamOnly);
}
//~ End Chat

//~ Begin Settings
bool AIDGameState_Base::TrySetDataAssetByClass(UIDDataAsset_Base* InAsset)
{
	check(HasAuthority());

	if (UGameModeDataAsset* GameModeDataAsset = Cast<UGameModeDataAsset>(InAsset))
	{
		return TrySetGameModeDataAsset(GameModeDataAsset);
	}
	else if (UMapDataAsset* MapDataAsset = Cast<UMapDataAsset>(InAsset))
	{
		return TrySetMapDataAsset(MapDataAsset);
	}
	return false;
}

bool AIDGameState_Base::TrySetGameModeDataAsset(UGameModeDataAsset* InAsset)
{
	check(HasAuthority());

	if (InAsset && InAsset != GameSettings.GameModeDataAsset)
	{
		GameSettings.GameModeDataAsset = InAsset;
		HandleGameModeDataAssetChanged();
		OnGameSettingsChanged.Broadcast();
		return true;
	}
	return false;
}

bool AIDGameState_Base::TrySetMapDataAsset(UMapDataAsset* InAsset)
{
	check(HasAuthority());

	if (InAsset && InAsset != GameSettings.MapDataAsset)
	{
		GameSettings.MapDataAsset = InAsset;

		if (AIDWorldSettings* IDWorldSettings = Cast<AIDWorldSettings>(GetWorldSettings()))
		{
			IDWorldSettings->MapDataAsset = GameSettings.MapDataAsset;
		}
		OnGameSettingsChanged.Broadcast();
		return true;
	}
	return false;
}

int32 AIDGameState_Base::GetConnectionsNumForCurrentSettings() const
{
	return GameSettings.GameModeDataAsset ? GameSettings.GameModeDataAsset->MaxPlayers : 0;
}

TSubclassOf<UIDSaveGame_Base> AIDGameState_Base::GetSaveGameClass() const
{
	return GameSettings.GameModeDataAsset ? GameSettings.GameModeDataAsset->SaveGameClass : nullptr;
}

void AIDGameState_Base::SetGameSettingsSaveGameData(const FString& InSlot, int32 InUserIndex)
{
	check(HasAuthority());

	GameSettings.SaveGameSlot = InSlot;
	GameSettings.SaveGameUserIndex = InUserIndex;
	OnGameSettingsChanged.Broadcast();
}

void AIDGameState_Base::HandleGameModeDataAssetChanged()
{
	UpdateTeamDataFromGameModeDataAsset();

	if (HasActorBegunPlay() && !GameSettings.SaveGameSlot.IsEmpty())
	{
		AIDGameMode_Base* IDGameMode_Base = GetWorld()->GetAuthGameMode<AIDGameMode_Base>();
		check(IDGameMode_Base);

		IDGameMode_Base->SetCurrentSaveGameSlotAndLoad(GameSettings.SaveGameSlot, GameSettings.SaveGameUserIndex);
	}
}

void AIDGameState_Base::OnRep_GameSettings()
{
	OnGameSettingsChanged.Broadcast();
}
//~ End Settings

//~ Begin DataTables
const UDataTable* AIDGameState_Base::GetItemDataTable() const
{
	return GameSettings.GameModeDataAsset->ItemDataTable;
}
//~ End DataTables
