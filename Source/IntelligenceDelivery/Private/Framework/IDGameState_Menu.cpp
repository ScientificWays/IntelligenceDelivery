// Scientific Ways

#include "Framework/IDGameState_Menu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDGameMode_Menu.h"
#include "Framework/IDGameUserSettings.h"
#include "Framework/IDPlayerController_Menu.h"

#include "Gameplay/Characters/PlayableCharacter.h"

#include "Assets/MapDataAsset.h"
#include "Assets/IDAssetManager.h"
#include "Assets/ConfigDataAsset.h"
#include "Assets/GameModeDataAsset.h"

AIDGameState_Menu::AIDGameState_Menu()
{

}

//~ Begin Initialize
void AIDGameState_Menu::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Lobby
	DOREPLIFETIME(AIDGameState_Menu, CurrentLobbyType);
	DOREPLIFETIME(AIDGameState_Menu, LobbySettings);
	DOREPLIFETIME(AIDGameState_Menu, LobbyTeamSlotDataArray);
//~ End Lobby
}

void AIDGameState_Menu::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	IDGameInstance = GetGameInstance<UIDGameInstance>();

	check(IDGameInstance);

	//IDGameInstance->OnLoadMenu.Broadcast();
}

void AIDGameState_Menu::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (IDGameInstance->GetShouldReloadAddons())
	{
		ReloadAddons();

		IDGameInstance->SetShouldReloadAddons(false);
	}
}
//~ End Initialize

//~ Begin Lobby
bool AIDGameState_Menu::LobbyGameModeHasTeamData(const FName& InTeamName) const
{
	check(IsInLobby());

	for (const FLobbyTeamData& SampleTeamData : LobbySettings.GameModeDataAsset->TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return true;
		}
	}
	return false;
}

const FLobbyTeamData& AIDGameState_Menu::GetLobbyTeamData(const FName& InTeamName) const
{
	check(IsInLobby());

	for (const FLobbyTeamData& SampleTeamData : LobbySettings.GameModeDataAsset->TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return SampleTeamData;
		}
	}
	checkNoEntry();

	return FDefaultLobbyTeamData::None;
}

const FLobbyTeamSlotData& AIDGameState_Menu::GetLobbyTeamSlotData(const FName& InTeamName) const
{
	check(IsInLobby());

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

FLobbyTeamSlotData& AIDGameState_Menu::GetLobbyTeamSlotDataEditable(const FName& InTeamName)
{
	check(IsInLobby());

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

void AIDGameState_Menu::GetLobbyTeamUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayableCharacter>>& OutArray)
{
	check(IsInLobby());

	const FLobbyTeamData& TeamData = GetLobbyTeamData(InTeamName);

	OutArray = TeamData.UniqueSlotAllowedClassArray;
}

void AIDGameState_Menu::GetLobbyTeamFreeUniqueSlotClassArray(const FName& InTeamName, TArray<TSubclassOf<class APlayableCharacter>>& OutArray)
{
	check(IsInLobby());

	GetLobbyTeamUniqueSlotClassArray(InTeamName, OutArray);

	const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamName);

	for (const FLobbyUniqueSlot& SampleUniqueSlot : TeamSlotData.UniqueSlotArray)
	{
		OutArray.RemoveSwap(SampleUniqueSlot.PlayerCharacterClass);
	}
}

int32 AIDGameState_Menu::GetLobbyTeamFreeUniqueSlotIndex(const FName& InTeamName) const
{
	check(IsInLobby());

	const FLobbyTeamSlotData& TeamSlotData = GetLobbyTeamSlotData(InTeamName);

	for (int32 SampleIndex = 0; SampleIndex < TeamSlotData.UniqueSlotArray.Num(); ++SampleIndex)
	{
		const FLobbyUniqueSlot& SampleSlot = TeamSlotData.UniqueSlotArray[SampleIndex];

		if (SampleSlot.IDPlayerState)
		{
			continue;
		}
		return SampleIndex;
	}
	return INDEX_NONE;
}

int32 AIDGameState_Menu::GetLobbyTeamFreeCommonSlotIndex(const FName& InTeamName) const
{
	check(IsInLobby());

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

FLobbySlot& AIDGameState_Menu::GetLobbyTeamFreeCommonSlotEditable(const FName& InTeamName)
{
	check(IsInLobby());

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

FLobbySlot& AIDGameState_Menu::GetLobbyPlayerCommonSlotEditable(AIDPlayerState* InIDPlayerState)
{
	check(IsInLobby());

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

void AIDGameState_Menu::GetTeamNonePlayerArray(TArray<AIDPlayerState*>& OutArray)
{
	check(IsInLobby());

	OutArray.Empty();

	for (APlayerState* SamplePlayerState : PlayerArray)
	{
		if (AIDPlayerState* IDPlayerState = Cast<AIDPlayerState>(SamplePlayerState))
		{
			const FTeamIdentity& SampleTeamIdentity = IDPlayerState->GetTeamIdentity();

			if (SampleTeamIdentity == FDefaultTeams::None)
			{
				OutArray.Add(IDPlayerState);
			}
		}
	}
}

bool AIDGameState_Menu::IsTeamJoinable(const FTeamIdentity& InTeamIdentity) const
{
	check(IsInLobby());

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

void AIDGameState_Menu::SetSelectedGameMode(UGameModeDataAsset* InGameModeDataAsset)
{
	check(IsInLobby());

	check(HasAuthority());

	LobbySettings.GameModeDataAsset = InGameModeDataAsset;

	if (LobbySettings.GameModeDataAsset)
	{
		UpdateTeamData();
	}
	OnLobbySettingsChanged.Broadcast();
}

void AIDGameState_Menu::SetSelectedMap(UMapDataAsset* InMapDataAsset)
{
	check(IsInLobby());

	check(HasAuthority());

	LobbySettings.MapDataAsset = InMapDataAsset;

	OnLobbySettingsChanged.Broadcast();
}

void AIDGameState_Menu::SetSelectedConfig(UConfigDataAsset* InConfigDataAsset)
{
	check(IsInLobby());

	check(HasAuthority());

	LobbySettings.ConfigDataAsset = InConfigDataAsset;

	OnLobbySettingsChanged.Broadcast();
}

void AIDGameState_Menu::OpenLobby(ELobbyType InType)
{
	check(HasAuthority());

	//check(!IsInLobby());

	CurrentLobbyType = InType;

	IDGameInstance->OnCurrentLobbyTypeChanged.Broadcast(CurrentLobbyType);

	LoadLobbySettings();
}

void AIDGameState_Menu::CloseLobby()
{
	check(HasAuthority());

	//check(IsInLobby());

	SaveLobbySettings();

	CurrentLobbyType = ELobbyType::None;

	IDGameInstance->OnCurrentLobbyTypeChanged.Broadcast(CurrentLobbyType);
}

void AIDGameState_Menu::SaveLobbySettings()
{
	check(IsInLobby());

	UIDGameUserSettings* IDGameUserSettings = UIDGameUserSettings::GetIDGameUserSettings();

	IDGameUserSettings->SetLobbyCreateSettings(LobbySettings);

	IDGameUserSettings->SaveSettings();
}

void AIDGameState_Menu::LoadLobbySettings()
{
	check(HasAuthority());

	if (!IsInLobby())
	{
		return;
	}
	UIDGameUserSettings* IDGameUserSettings = UIDGameUserSettings::GetIDGameUserSettings();

	LobbySettings = IDGameUserSettings->GetLobbyCreateSettings();

	if (LobbySettings.GameModeDataAsset)
	{
		UpdateTeamData();
	}
	OnLobbySettingsChanged.Broadcast();
}

void AIDGameState_Menu::AutoFillLobbyTeamUniqueSlotClassData()
{
	check(HasAuthority());

	check(IsInLobby());

	for (FLobbyTeamSlotData& SampleSlotData : LobbyTeamSlotDataArray)
	{
		TArray<TSubclassOf<APlayableCharacter>> SampleClassArray;

		GetLobbyTeamFreeUniqueSlotClassArray(SampleSlotData.TeamName, SampleClassArray);

		for (FLobbyUniqueSlot& SampleUniqueSlot : SampleSlotData.UniqueSlotArray)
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

void AIDGameState_Menu::StartGameFromLobby()
{
	check(HasAuthority());

	check(IsInLobby());

	SaveLobbySettings();

	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	IDAssetManager.RelevantLobbySettings = LobbySettings;

	AutoFillLobbyTeamUniqueSlotClassData();

	IDGameInstance->UpdateRelevantTeamUniqueSlotClassDataArray(LobbyTeamSlotDataArray);

	AIDGameMode_Menu* IDGameMode_Menu = Cast<AIDGameMode_Menu>(AuthorityGameMode);

	check(IDGameMode_Menu);

	const TSoftObjectPtr<UWorld>& MapAsset = LobbySettings.MapDataAsset->MapAsset;

	const TSoftClassPtr<AIDGameMode>& GameModeAsset = LobbySettings.GameModeDataAsset->GameModeAsset;

	IDGameMode_Menu->ProcessServerTravel(MapAsset.GetLongPackageName() + TEXT("?Game=") + GameModeAsset.ToString());
}

void AIDGameState_Menu::CloseLobbyOptionList()
{
	check(IsInLobby());

	OnCloseLobbyOptionList.Broadcast();
}

void AIDGameState_Menu::UpdateTeamData()
{
	check(HasAuthority());

	check(IsInLobby());

	LobbyTeamSlotDataArray.Empty(LobbySettings.GameModeDataAsset->TeamDataArray.Num());

	for (const FLobbyTeamData& SampleTeamData : LobbySettings.GameModeDataAsset->TeamDataArray)
	{
		int32 CommonSlotNum = FMath::Max(0, SampleTeamData.MaxHumanPlayers - SampleTeamData.UniqueSlotNum);

		LobbyTeamSlotDataArray.Add(FLobbyTeamSlotData(SampleTeamData.TeamName, SampleTeamData.UniqueSlotNum, CommonSlotNum));
	}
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
			AIDGameMode_Menu* IDGameMode_Menu = Cast<AIDGameMode_Menu>(AuthorityGameMode);

			check(IDGameMode_Menu);

			IDGameMode_Menu->HandlePlayerJoinLobby(Cast<AIDPlayerController_Menu>(IDPlayerState->GetOwner()));
		}
	}
	OnLobbyTeamSlotDataArrayChanged.Broadcast();
}

void AIDGameState_Menu::OnRep_CurrentLobbyType()
{
	IDGameInstance->OnCurrentLobbyTypeChanged.Broadcast(CurrentLobbyType);

	if (IsInLobby())
	{
		OnLobbySettingsChanged.Broadcast();

		OnLobbyTeamSlotDataArrayChanged.Broadcast();
	}
}

void AIDGameState_Menu::OnRep_LobbySettings()
{
	if (!IsInLobby())
	{
		return;
	}
	OnLobbySettingsChanged.Broadcast();
}

void AIDGameState_Menu::OnRep_LobbyTeamSlotDataArray()
{
	if (!IsInLobby())
	{
		return;
	}
	OnLobbyTeamSlotDataArrayChanged.Broadcast();
}
//~ End Lobby

//~ Begin Addons
void AIDGameState_Menu::ReloadAddons()
{
	K2_ReloadAddons();
}

void AIDGameState_Menu::ReloadAddonsFinish(const bool bSuccess)
{
	OnAddonsLoadFinishDelegate.Broadcast(bSuccess);
}

void AIDGameState_Menu::StartPrimaryAssetLoad(const FPrimaryAssetType& InPrimaryAssetType)
{
	FStreamableDelegate LoadCallback = FStreamableDelegate::CreateUObject<AIDGameState_Menu, const FPrimaryAssetType&>(this, &AIDGameState_Menu::OnPrimaryAssetLoadFinish, InPrimaryAssetType);

	UIDAssetManager::Get().LoadPrimaryAssetsWithType(InPrimaryAssetType, TArray<FName>(), LoadCallback, FStreamableManager::AsyncLoadHighPriority);

	K2_OnAssetTypeLoadStart(InPrimaryAssetType);

	OnAssetTypeLoadStartDelegate.Broadcast(InPrimaryAssetType);
}

void AIDGameState_Menu::OnPrimaryAssetLoadFinish(const FPrimaryAssetType& InPrimaryAssetType)
{
	K2_OnAssetTypeLoadFinish(InPrimaryAssetType);

	OnAssetTypeLoadFinishDelegate.Broadcast(InPrimaryAssetType);
}
//~ End Addons
