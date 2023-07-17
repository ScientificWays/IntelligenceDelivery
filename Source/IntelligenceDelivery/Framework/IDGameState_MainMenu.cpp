// Scientific Ways

#include "Framework/IDGameState_MainMenu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDGameMode_MainMenu.h"
#include "Framework/IDGameUserSettings.h"
#include "Framework/IDPlayerController_MainMenu.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "Assets/MapDataAsset.h"
#include "Assets/IDAssetManager.h"
#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"
#include "Assets/AssetsFunctionLibrary.h"

#include "Widgets/IDWidgetSubsystem.h"

AIDGameState_MainMenu::AIDGameState_MainMenu()
{

}

//~ Begin Initialize
void AIDGameState_MainMenu::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Lobby
	DOREPLIFETIME(ThisClass, LobbyTeamSlotDataArray);
//~ End Lobby

//~ Begin Session
	DOREPLIFETIME(ThisClass, GameSettings);
//~ End Session
}

void AIDGameState_MainMenu::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);
}

void AIDGameState_MainMenu::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (IDGameInstance->GetShouldReloadAddons()) // Reload addons and set game settings
	{
		ReloadAddons();
		IDGameInstance->SetShouldReloadAddons(false);
	}
	else // Set travel game settings from game instance
	{
		if (HasAuthority())
		{
			SetGameSettingsFromGameInstance();
		}
	}
	for (TActorIterator<AIDPlayerController_MainMenu> SamplePlayerController(GetWorld()); SamplePlayerController; ++SamplePlayerController)
	{
		if (SamplePlayerController->IsLocalController())
		{
			SamplePlayerController->UpdateWidgetSetAsMenuSet();
		}
	}
}
//~ End Initialize

//~ Begin Players
void AIDGameState_MainMenu::AddPlayerState(APlayerState* InPlayerState)
{
	Super::AddPlayerState(InPlayerState);
	UIDWidgetSubsystem::NotifyPlayerStateArrayChanged();
}

void AIDGameState_MainMenu::RemovePlayerState(APlayerState* InPlayerState)
{
	Super::RemovePlayerState(InPlayerState);
	UIDWidgetSubsystem::NotifyPlayerStateArrayChanged();
}
//~ End Players

//~ Begin Lobby
bool AIDGameState_MainMenu::LobbyGameModeHasTeamData(const FName& InTeamName) const
{
	//check(IsInLobby());

	for (const FLobbyTeamData& SampleTeamData : GameSettings.GameModeDataAsset->TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return true;
		}
	}
	return false;
}

const TArray<FLobbyTeamData>& AIDGameState_MainMenu::GetLobbyTeamDataArray() const
{
	if (GameSettings.GameModeDataAsset)
	{
		return GameSettings.GameModeDataAsset->TeamDataArray;
	}
	return FDefaultLobbyTeamData::EmptyArray;
}

const FLobbyTeamData& AIDGameState_MainMenu::GetLobbyTeamData(const FName& InTeamName) const
{
	//check(IsInLobby());

	for (const FLobbyTeamData& SampleTeamData : GameSettings.GameModeDataAsset->TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return SampleTeamData;
		}
	}
	checkNoEntry();
	return FDefaultLobbyTeamData::None;
}

const FLobbyTeamSlotData& AIDGameState_MainMenu::GetLobbyTeamSlotData(const FName& InTeamName) const
{
	//check(IsInLobby());

	for (const FLobbyTeamSlotData& SampleTeamSlotData : LobbyTeamSlotDataArray)
	{
		if (SampleTeamSlotData.TeamName == InTeamName)
		{
			return SampleTeamSlotData;
		}
	}
	checkNoEntry();
	return FDefaultLobbyTeamSlotData::None;
}

FLobbyTeamSlotData& AIDGameState_MainMenu::GetLobbyTeamSlotDataEditable(const FName& InTeamName)
{
	//check(IsInLobby());

	for (FLobbyTeamSlotData& SampleTeamData : LobbyTeamSlotDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return SampleTeamData;
		}
	}
	checkNoEntry();
	return FDefaultLobbyTeamSlotData::NoneEditable;
}

int32 AIDGameState_MainMenu::GetLobbyTeamFreeUniqueSlotIndex(const FName& InTeamName) const
{
	//check(IsInLobby());

	const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamName);

	for (int32 SampleIndex = 0; SampleIndex < TeamSlotData.UniqueSlotArray.Num(); ++SampleIndex)
	{
		const FLobbySlot_Unique& SampleSlot = TeamSlotData.UniqueSlotArray[SampleIndex];

		if (SampleSlot.IDPlayerState)
		{
			continue;
		}
		return SampleIndex;
	}
	return INDEX_NONE;
}

int32 AIDGameState_MainMenu::GetLobbyTeamFreeCommonSlotIndex(const FName& InTeamName) const
{
	//check(IsInLobby());

	const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamName);

	for (int32 SampleIndex = 0; SampleIndex < TeamSlotData.CommonSlotArray.Num(); ++SampleIndex)
	{
		const FLobbySlot& SampleSlot = TeamSlotData.CommonSlotArray[SampleIndex];

		if (SampleSlot.IDPlayerState)
		{
			continue;
		}
		return SampleIndex;
	}
	return INDEX_NONE;
}

FLobbySlot& AIDGameState_MainMenu::GetLobbyTeamFreeCommonSlotEditable(const FName& InTeamName)
{
	//check(IsInLobby());

	FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotDataEditable(InTeamName);

	for (FLobbySlot& SampleSlot : TeamSlotData.CommonSlotArray)
	{
		if (SampleSlot.IDPlayerState == nullptr)
		{
			return SampleSlot;
		}
	}
	checkNoEntry();

	return FDefaultLobbySlot::NoneEditable;
}

FLobbySlot& AIDGameState_MainMenu::GetLobbyPlayerCommonSlotEditable(AIDPlayerState* InIDPlayerState)
{
	//check(IsInLobby());

	FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotDataEditable(InIDPlayerState->GetTeamIdentity().TeamName);

	for (FLobbySlot& SampleSlot : TeamSlotData.CommonSlotArray)
	{
		if (SampleSlot.IDPlayerState == InIDPlayerState)
		{
			return SampleSlot;
		}
	}
	checkNoEntry();

	return FDefaultLobbySlot::NoneEditable;
}

/*const FLobbySlot_Unique& AIDGameState_MainMenu::GetLobbyUniqueSlotFromTeamIdentity(const FTeamIdentity& InTeamIdentity) const
{
	const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamIdentity.TeamName);

	if (InTeamIdentity.UniqueSlotIndex == INDEX_NONE)
	{
		for (int32 SampleIndex = 0; SampleIndex < TeamSlotData.UniqueSlotArray.Num(); ++SampleIndex)
		{
			const FLobbySlot_Unique& SampleUniqueSlot = TeamSlotData.UniqueSlotArray[SampleIndex]

			if (SampleIndex == InTeamIdentity.UniqueSlotIndex)
			{
				return SampleUniqueSlot;
			}
		}
	}
	return FDefaultLobbySlot::None;
}*/

void AIDGameState_MainMenu::GetTeamPlayerArray(const FName& InTeamName, TArray<AIDPlayerState*>& OutArray)
{
	//check(IsInLobby());

	OutArray.Empty();

	for (APlayerState* SamplePlayerState : PlayerArray)
	{
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			const FTeamIdentity& SampleTeamIdentity = IDPlayerState->GetTeamIdentity();

			if (SampleTeamIdentity == InTeamName)
			{
				OutArray.Add(IDPlayerState);
			}
		}
	}
}

bool AIDGameState_MainMenu::IsTeamJoinable(const FTeamIdentity& InTeamIdentity) const
{
	check(HasAuthority()/* && IsInLobby()*/);

	if (InTeamIdentity.UniqueSlotIndex == INDEX_NONE)
	{
		int32 FreeCommonSlotIndex = GetLobbyTeamFreeCommonSlotIndex(InTeamIdentity.TeamName);

		return FreeCommonSlotIndex != INDEX_NONE;
	}
	else
	{
		const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamIdentity.TeamName);

		return TeamSlotData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex].IDPlayerState == nullptr;
	}
}

void AIDGameState_MainMenu::CloseLobbyOptionList()
{
	check(HasAuthority()/* && IsInLobby()*/);
	OnCloseLobbyOptionList.Broadcast();
}

void AIDGameState_MainMenu::RebuildTeamSlotDataArray()
{
	check(HasAuthority());

	/*if (IsNetMode(ENetMode::NM_Standalone))
	{
		return;
	}*/
	if (GameSettings.GameModeDataAsset)
	{
		LobbyTeamSlotDataArray.Empty(GameSettings.GameModeDataAsset->TeamDataArray.Num());

		for (const FLobbyTeamData& SampleTeamData : GameSettings.GameModeDataAsset->TeamDataArray)
		{
			int32 CommonSlotNum = FMath::Max(0, SampleTeamData.MaxHumanPlayers - SampleTeamData.UniqueSlotNum);
			LobbyTeamSlotDataArray.Add(FLobbyTeamSlotData(SampleTeamData.TeamName, SampleTeamData.UniqueSlotNum, CommonSlotNum));
		}
	}
	else
	{
		LobbyTeamSlotDataArray.Empty(0);
	}
	OnLobbyTeamSlotDataArrayChanged.Broadcast();
}

void AIDGameState_MainMenu::AssignPlayersToTeamSlotsByTeamIdentity()
{
	check(HasAuthority());

	for (APlayerState* SamplePlayerState : PlayerArray)
	{
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			const FTeamIdentity& SampleTeamIdentity = IDPlayerState->GetTeamIdentity();

			if (SampleTeamIdentity != FDefaultTeams::None && LobbyGameModeHasTeamData(SampleTeamIdentity.TeamName))
			{
				FLobbyTeamSlotData& TeamSlotDataEditable = GetLobbyTeamSlotDataEditable(SampleTeamIdentity.TeamName);

				if (TeamSlotDataEditable.UniqueSlotArray.IsValidIndex(SampleTeamIdentity.UniqueSlotIndex))
				{
					check(TeamSlotDataEditable.UniqueSlotArray[SampleTeamIdentity.UniqueSlotIndex].IsEmpty());
					TeamSlotDataEditable.UniqueSlotArray[SampleTeamIdentity.UniqueSlotIndex] = { IDPlayerState };
					continue;
				}
				else
				{
					int32 NewSlotIndex = GetLobbyTeamFreeUniqueSlotIndex(SampleTeamIdentity.TeamName);

					if (NewSlotIndex != INDEX_NONE)
					{
						check(TeamSlotDataEditable.UniqueSlotArray[NewSlotIndex].IsEmpty());
						TeamSlotDataEditable.UniqueSlotArray[NewSlotIndex] = { IDPlayerState };
						continue;
					}
					NewSlotIndex = GetLobbyTeamFreeCommonSlotIndex(SampleTeamIdentity.TeamName);

					if (NewSlotIndex != INDEX_NONE)
					{
						check(TeamSlotDataEditable.CommonSlotArray[NewSlotIndex].IsEmpty());
						TeamSlotDataEditable.CommonSlotArray[NewSlotIndex] = { IDPlayerState };
						continue;
					}
				}
			}
			AIDGameMode_MainMenu* IDGameMode_MainMenu = Cast<AIDGameMode_MainMenu>(AuthorityGameMode);
			check(IDGameMode_MainMenu);
			IDGameMode_MainMenu->HandlePlayerJoinLobby(Cast<AIDPlayerController_MainMenu>(IDPlayerState->GetOwner()));
		}
	}
	OnLobbyTeamSlotDataArrayChanged.Broadcast();
}

void AIDGameState_MainMenu::OnRep_LobbyTeamSlotDataArray()
{
	/*if (!IsInLobby())
	{
		return;
	}*/
	OnLobbyTeamSlotDataArrayChanged.Broadcast();
}
//~ End Lobby

//~ Begin ClassSelect
bool AIDGameState_MainMenu::CanSelectUniqueSlotClass(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex) const
{
	const FLobbyTeamData& TeamData = GetLobbyTeamData(InTeamIdentity.TeamName);
	if (!TeamData.UniqueSlotAllowedClassArray.IsValidIndex(InClassArrayIndex))
	{
		return false;
	}
	if (!TeamData.bAllowMultiplePlayersPerClass)
	{
		const TSubclassOf<APlayerCharacter>& SampleClass = TeamData.UniqueSlotAllowedClassArray[InClassArrayIndex];
		check(SampleClass);

		const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamIdentity.TeamName);
		for (const FLobbySlot_Unique& SampleUniqueSlot : TeamSlotData.UniqueSlotArray)
		{
			if (SampleUniqueSlot.PlayerCharacterClass == SampleClass)
			{
				return false;
			}
		}
	}
	return true;
}

TSubclassOf<APlayerCharacter> AIDGameState_MainMenu::GetTeamUniqueSlotClassByArrayIndex(const FName& InTeamName, int32 InClassArrayIndex) const
{
	const FLobbyTeamData& TeamData = GetLobbyTeamData(InTeamName);
	if (!TeamData.UniqueSlotAllowedClassArray.IsValidIndex(InClassArrayIndex))
	{
		return nullptr;
	}
	return TeamData.UniqueSlotAllowedClassArray[InClassArrayIndex];
}

const TArray<TSubclassOf<class APlayerCharacter>>& AIDGameState_MainMenu::GetTeamUniqueSlotAllowedClassArray(const FName& InTeamName) const
{
	const FLobbyTeamData& TeamData = GetLobbyTeamData(InTeamName);
	return TeamData.UniqueSlotAllowedClassArray;
}
	
TSubclassOf<APlayerCharacter> AIDGameState_MainMenu::GetUniqueSlotSelectedClass(const FTeamIdentity& InTeamIdentity) const
{
	const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamIdentity.TeamName);
	if (!TeamSlotData.UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex))
	{
		return nullptr;
	}
	return TeamSlotData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex].PlayerCharacterClass;
}

void AIDGameState_MainMenu::GetLobbyTeamUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayerCharacter>>& OutArray)
{
	const FLobbyTeamData& TeamData = GetLobbyTeamData(InTeamName);
	OutArray = TeamData.UniqueSlotAllowedClassArray;
}

void AIDGameState_MainMenu::GetLobbyTeamFreeUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayerCharacter>>& OutArray)
{
	const FLobbyTeamData& TeamData = GetLobbyTeamData(InTeamName);
	OutArray = TeamData.UniqueSlotAllowedClassArray;

	if (!TeamData.bAllowMultiplePlayersPerClass)
	{
		const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamName);
		for (const FLobbySlot_Unique& SampleUniqueSlot : TeamSlotData.UniqueSlotArray)
		{
			OutArray.RemoveSwap(SampleUniqueSlot.PlayerCharacterClass);
		}
	}
}

void AIDGameState_MainMenu::AutoFillLobbyTeamUniqueSlotClassData()
{
	check(HasAuthority()/* && IsInLobby()*/);

	for (FLobbyTeamSlotData& SampleSlotData : LobbyTeamSlotDataArray)
	{
		TArray<TSubclassOf<APlayerCharacter>> SampleClassArray;
		GetLobbyTeamFreeUniqueSlotClassArray(SampleSlotData.TeamName, SampleClassArray);

		for (FLobbySlot_Unique& SampleUniqueSlot : SampleSlotData.UniqueSlotArray)
		{
			if (SampleUniqueSlot.PlayerCharacterClass == nullptr)
			{
				if (SampleClassArray.Num() <= 0)
				{
					GetLobbyTeamUniqueSlotClassArray(SampleSlotData.TeamName, SampleClassArray);
				}
				SampleUniqueSlot.PlayerCharacterClass = TArray_Random(SampleClassArray);
				SampleClassArray.RemoveSwap(SampleUniqueSlot.PlayerCharacterClass);
			}
		}
	}
	OnLobbyTeamSlotDataArrayChanged.Broadcast();
}
//~ End ClassSelect

//~ Begin Session
int32 AIDGameState_MainMenu::GetConnectionsNumForCurrentSettings() const
{
	if (GameSettings.GameModeDataAsset == nullptr)
	{
		return INDEX_NONE;
	}
	int32 MaxPlayerNum = GameSettings.GameModeDataAsset->MaxPlayerNum;
	int32 MaxSpectatorNum = 0;

	if (GameSettings.GameModeDataAsset->bAllowSpectators)
	{
		MaxSpectatorNum = 10;
	}
	if (GameSettings.ConfigDataAsset)
	{
		if (const FString* ConfigMaxPlayerNumString = GameSettings.ConfigDataAsset->KeyValuesMap.Find(FName("MaxPlayerNum")))
		{
			int32 ConfigMaxPlayerNum = FCString::Atoi(*(*ConfigMaxPlayerNumString));

			if (ConfigMaxPlayerNum >= 1 && ConfigMaxPlayerNum <= 128)
			{
				MaxPlayerNum = ConfigMaxPlayerNum;
			}
		}
		if (const FString* ConfigAllowSpectatorsString = GameSettings.ConfigDataAsset->KeyValuesMap.Find(FName("bAllowSpectators")))
		{
			int32 ConfigAllowSpectators = FCString::Atoi(*(*ConfigAllowSpectatorsString));

			if (ConfigAllowSpectators == 1)
			{
				if (const FString* ConfigMaxSpectatorNumString = GameSettings.ConfigDataAsset->KeyValuesMap.Find(FName("MaxSpectatorNum")))
				{
					int32 ConfigMaxSpectatorNum = FCString::Atoi(*(*ConfigMaxSpectatorNumString));

					if (ConfigMaxSpectatorNum >= 0 && ConfigMaxSpectatorNum <= 128)
					{
						MaxSpectatorNum = ConfigMaxSpectatorNum;
					}
				}
				else
				{
					MaxSpectatorNum = 10;
				}
			}
			else if (ConfigAllowSpectators == 0)
			{
				MaxSpectatorNum = 0;
			}
		}
	}
	return MaxPlayerNum + MaxSpectatorNum;
}

void AIDGameState_MainMenu::ResetGameSettings()
{
	check(HasAuthority());

	GameSettings = FIDGameSettings();

	RebuildTeamSlotDataArray();
	AssignPlayersToTeamSlotsByTeamIdentity();

	OnGameSettingsChanged.Broadcast();
}

void AIDGameState_MainMenu::ResetSessionSettings()
{
	SessionSettings = FIDSessionSettings();
}

bool AIDGameState_MainMenu::TrySetGameSettingsAsset(UIDDataAsset_Base* InDataAsset)
{
	if (UGameModeDataAsset* GameModeDataAsset = Cast<UGameModeDataAsset>(InDataAsset))
	{
		GameSettings.GameModeDataAsset = GameModeDataAsset;
	}
	else if (UConfigDataAsset* ConfigDataAsset = Cast<UConfigDataAsset>(InDataAsset))
	{
		GameSettings.ConfigDataAsset = ConfigDataAsset;
	}
	else if (UMapDataAsset* MapDataAsset = Cast<UMapDataAsset>(InDataAsset))
	{
		GameSettings.MapDataAsset = MapDataAsset;
	}
	else
	{
		return false;
	}
	RebuildTeamSlotDataArray();
	AssignPlayersToTeamSlotsByTeamIdentity();

	OnGameSettingsChanged.Broadcast();

	return true;
}

void AIDGameState_MainMenu::SetSessionSettings(const FIDSessionSettings& InSessionSettings)
{
	SessionSettings = InSessionSettings;
}

void AIDGameState_MainMenu::AutoSetGameSettings()
{
	if (GameSettings.GameModeDataAsset == nullptr)
	{
		TArray<UGameModeDataAsset*> DataAssetArray;
		UAssetsFunctionLibrary::GetGameModeDataAssets(DataAssetArray);

		check(DataAssetArray.Num() > 0);
		TrySetGameSettingsAsset(DataAssetArray[0]);
	}
	if (GameSettings.ConfigDataAsset == nullptr)
	{
		TArray<UConfigDataAsset*> DataAssetArray;
		UAssetsFunctionLibrary::GetConfigDataAssets(DataAssetArray, true, EConfigType::GameMode, GameSettings.GameModeDataAsset);

		check(DataAssetArray.Num() > 0);
		TrySetGameSettingsAsset(DataAssetArray[0]);
	}
	if (GameSettings.MapDataAsset == nullptr)
	{
		TArray<UMapDataAsset*> DataAssetArray;
		UAssetsFunctionLibrary::GetMapDataAssets(DataAssetArray, GameSettings.GameModeDataAsset);

		check(DataAssetArray.Num() > 0);
		TrySetGameSettingsAsset(DataAssetArray[0]);
	}
}

void AIDGameState_MainMenu::LoadSessionSettings()
{
	UIDGameUserSettings* IDGameUserSettings = UIDGameUserSettings::GetIDGameUserSettings();
	check(IDGameUserSettings);

	SessionSettings = IDGameUserSettings->GetDefaultSessionSettings();
}

bool AIDGameState_MainMenu::RequestCreateLobbyFromCurrentSettings(APlayerController* InPlayerController, bool bCheckAssets)
{
	if (bCheckAssets && !GameSettings.HasAllAssets())
	{
		return false;
	}
	AutoSetGameSettings();
	LoadSessionSettings();

	int32 PublicConnectionsNum = GetConnectionsNumForCurrentSettings();

	if (PublicConnectionsNum <= 0)
	{
		return false;
	}
	// Save game settings
	check(IDGameInstance);
	IDGameInstance->TravelGameSettings = GameSettings;

	IDGameInstance->CreateSession(InPlayerController, PublicConnectionsNum, 0, SessionSettings);

	return true;
}

bool AIDGameState_MainMenu::RequestStartGameFromLobby(bool bCheckAssets)
{
	check(HasAuthority()/* && IsInLobby()*/);

	if (bCheckAssets && !GameSettings.HasAllAssets())
	{
		return false;
	}
	AutoSetGameSettings();

	// Save game settings
	check(IDGameInstance);
	IDGameInstance->TravelGameSettings = GameSettings;

	// Remember players to join
	IDGameInstance->UpdateTravelJoiningPlayerArray();

	// Force players join teams and save unique slot classes
	AutoFillLobbyTeamUniqueSlotClassData();
	IDGameInstance->UpdateTravelTeamUniqueSlotClassDataArray(LobbyTeamSlotDataArray);

	AIDGameMode_MainMenu* IDGameMode_MainMenu = Cast<AIDGameMode_MainMenu>(AuthorityGameMode);
	check(IDGameMode_MainMenu);

	const TSoftObjectPtr<UWorld>& MapAsset = GameSettings.MapDataAsset->MapAsset;
	const TSoftClassPtr<AIDGameMode>& GameModeAsset = GameSettings.GameModeDataAsset->GameModeAsset;

	IDGameMode_MainMenu->ProcessServerTravel(MapAsset.GetLongPackageName() + TEXT("?Game=") + GameModeAsset.ToString());
	return true;
}

void AIDGameState_MainMenu::SetGameSettingsFromGameInstance()
{
	check(HasAuthority());

	GameSettings = IDGameInstance->TravelGameSettings;

	RebuildTeamSlotDataArray();
	AssignPlayersToTeamSlotsByTeamIdentity();

	OnGameSettingsChanged.Broadcast();
}

void AIDGameState_MainMenu::OnRep_GameSettings()
{
	/*if (!IsInLobby())
	{
		return;
	}*/
	OnGameSettingsChanged.Broadcast();
}
//~ Begin Session

//~ Begin Addons
void AIDGameState_MainMenu::ReloadAddons()
{
	OnAddonsLoadStartDelegate.Broadcast();

	K2_ReloadAddons();
}

void AIDGameState_MainMenu::ReloadAddonsFinish(const bool bSuccess)
{
	OnAddonsLoadFinishDelegate.Broadcast(bSuccess);

	if (bSuccess)
	{
		if (HasAuthority())
		{
			AutoSetGameSettings();
		}
	}
}

void AIDGameState_MainMenu::StartPrimaryAssetTypeLoad(const FPrimaryAssetType& InPrimaryAssetType)
{
	FStreamableDelegate LoadCallback = FStreamableDelegate::CreateUObject<ThisClass, const FPrimaryAssetType&>(this, &ThisClass::OnPrimaryAssetTypeLoadFinish, InPrimaryAssetType);

	UIDAssetManager::Get().LoadPrimaryAssetsWithType(InPrimaryAssetType, TArray<FName>(), LoadCallback, FStreamableManager::AsyncLoadHighPriority);

	K2_OnAssetTypeLoadStart(InPrimaryAssetType);
	OnAssetTypeLoadStartDelegate.Broadcast(InPrimaryAssetType);
}

void AIDGameState_MainMenu::OnPrimaryAssetTypeLoadFinish(const FPrimaryAssetType& InPrimaryAssetType)
{
	K2_OnAssetTypeLoadFinish(InPrimaryAssetType);
	OnAssetTypeLoadFinishDelegate.Broadcast(InPrimaryAssetType);
}
//~ End Addons
