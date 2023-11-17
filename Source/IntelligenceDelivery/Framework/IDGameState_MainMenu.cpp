// Scientific Ways

#include "Framework/IDGameState_MainMenu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDGameUserSettings.h"
#include "Framework/IDGameMode_MainMenu.h"
#include "Framework/IDGameModeLobbyProxy.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "Assets/Addons/MapDataAsset.h"
#include "Assets/IDAssetManager.h"
#include "Assets/Addons/GameModeDataAsset.h"
#include "Assets/AssetsFunctionLibrary.h"

#include "Widgets/IDWidgetSubsystem.h"

AIDGameState_MainMenu::AIDGameState_MainMenu()
{
	ChatMessageLengthLimit = 100;
}

//~ Begin Replication
void AIDGameState_MainMenu::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);


}
//~ End Replication

//~ Begin Initialize
void AIDGameState_MainMenu::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (IDGameInstance->GetShouldReloadAddons()) // Reload addons and set game settings
	{
		ReloadAddons();
		IDGameInstance->SetShouldReloadAddons(false);
	}
	if (HasAuthority())
	{
		SpawnLobbyProxyActor();
	}
}
//~ End Initialize

//~ Begin Teams
//~ End Teams

//~ Begin Players
void AIDGameState_MainMenu::AddPlayerState(APlayerState* InPlayerState)
{
	Super::AddPlayerState(InPlayerState);


}

void AIDGameState_MainMenu::RemovePlayerState(APlayerState* InPlayerState)
{
	Super::RemovePlayerState(InPlayerState);


}
//~ End Players

//~ Begin Teams
//~ End Teams

//~ Begin Lobby
void AIDGameState_MainMenu::SpawnLobbyProxyActor()
{
	check(HasAuthority());

	DestroyLobbyProxyActor();

	if (GameSettings.GameModeDataAsset != nullptr)
	{
		if (TSoftClassPtr<AActor> ProxyClass = GameSettings.GameModeDataAsset->LobbyProxyActorClass)
		{
			FActorSpawnParameters SpawnParameters;
			SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			GetWorld()->SpawnActor<AIDGameModeLobbyProxy>(ProxyClass.LoadSynchronous(), FTransform(), SpawnParameters);
			check(LobbyProxyActor);

			AIDGameMode_MainMenu* IDGameMode_MainMenu = Cast<AIDGameMode_MainMenu>(AuthorityGameMode);
			check(IDGameMode_MainMenu);

			IDGameMode_MainMenu->UpdateLobbyProxyActorSaveGameData(LobbyProxyActor);
		}
	}
}

void AIDGameState_MainMenu::DestroyLobbyProxyActor()
{
	check(HasAuthority());

	if (LobbyProxyActor)
	{
		LobbyProxyActor->Destroy();
		check(LobbyProxyActor == nullptr);
	}
}
//~ End Lobby

//~ Begin Settings
void AIDGameState_MainMenu::ResetSessionSettings()
{
	check(HasAuthority());
	SessionSettings = FIDSessionSettings();
}

void AIDGameState_MainMenu::SetSessionSettings(const FIDSessionSettings& InSessionSettings)
{
	SessionSettings = InSessionSettings;
}

void AIDGameState_MainMenu::AutoSetGameSettings(const bool bInSetGameModeData, const bool bInSetMapData, const bool bInSetSaveGameSlot)
{
	if (bInSetGameModeData && GameSettings.GameModeDataAsset == nullptr)
	{
		TArray<UGameModeDataAsset*> DataAssetArray;
		UAssetsFunctionLibrary::GetGameModeDataAssets(DataAssetArray);

		check(DataAssetArray.Num() > 0);
		TrySetGameModeDataAsset(DataAssetArray[0]);
	}
	if (bInSetMapData && GameSettings.MapDataAsset == nullptr)
	{
		TArray<UMapDataAsset*> DataAssetArray;
		UAssetsFunctionLibrary::GetMapDataAssets(DataAssetArray, GameSettings.GameModeDataAsset);

		check(DataAssetArray.Num() > 0);
		TrySetMapDataAsset(DataAssetArray[0]);
	}
	if (bInSetSaveGameSlot && GameSettings.SaveGameSlot.IsEmpty())
	{
		AIDGameMode_MainMenu* IDGameMode_MainMenu = Cast<AIDGameMode_MainMenu>(AuthorityGameMode);
		check(IDGameMode_MainMenu);

		TArray<FString> SlotArray;
		IDGameMode_MainMenu->GetAllSaveGameSlotsArray(SlotArray);

		if (!SlotArray.IsEmpty())
		{
			IDGameMode_MainMenu->SetCurrentSaveGameSlotAndLoad(SlotArray[0]);
		}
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
	AutoSetGameSettings(true, true, false);
	LoadSessionSettings();

	int32 PublicConnectionsNum = GetConnectionsNumForCurrentSettings();

	if (PublicConnectionsNum <= 0)
	{
		return false;
	}
	// Save game settings
	check(IDGameInstance);
	IDGameInstance->UpdateTravelGameSettings(GameSettings);

	IDGameInstance->CreateSession(InPlayerController, PublicConnectionsNum, 0, SessionSettings);
	return true;
}

bool AIDGameState_MainMenu::RequestStartGameFromLobby(bool bCheckAssets)
{
	check(HasAuthority());

	if (bCheckAssets && !GameSettings.HasAllAssets())
	{
		return false;
	}
	AutoSetGameSettings(true, true, false);

	// Force unique slots have classes and update game instance travel data
	AutoFillTeamUniqueSlotClassData();
	UpdateGameInstanceTravelData();

	AIDGameMode_MainMenu* IDGameMode_MainMenu = Cast<AIDGameMode_MainMenu>(AuthorityGameMode);
	check(IDGameMode_MainMenu);

	const TSoftObjectPtr<UWorld>& MapAsset = GameSettings.MapDataAsset->MapAsset;
	const TSoftClassPtr<AIDGameMode>& GameModeClassAsset = GameSettings.GameModeDataAsset->GameModeClassAsset;

	IDGameMode_MainMenu->ProcessServerTravel(MapAsset.GetLongPackageName() + TEXT("?Game=") + GameModeClassAsset.ToString());
	return true;
}

void AIDGameState_MainMenu::HandleGameModeDataAssetChanged() // AIDGameState_Base
{
	Super::HandleGameModeDataAssetChanged();

	if (HasActorBegunPlay())
	{
		SpawnLobbyProxyActor();
	}
}
//~ Begin Settings

//~ Begin Addons
void AIDGameState_MainMenu::ReloadAddons()
{
	AddonsReloadState = EAddonsReloadState::Reloading;
	OnAddonsReloadStateChanged.Broadcast(AddonsReloadState);
	K2_ReloadAddons();
}

void AIDGameState_MainMenu::HandleReloadAddonsFinish(const bool bInSuccess)
{
	if (bInSuccess)
	{
		AddonsReloadState = EAddonsReloadState::Success;

		if (HasAuthority())
		{
			AutoSetGameSettings(true, true, true);
		}
	}
	else
	{
		AddonsReloadState = EAddonsReloadState::Failed;
	}
	OnAddonsReloadStateChanged.Broadcast(AddonsReloadState);
}

void AIDGameState_MainMenu::StartPrimaryAssetTypeLoad(const FPrimaryAssetType& InPrimaryAssetType)
{
	FStreamableDelegate LoadCallback = FStreamableDelegate::CreateUObject(this, &ThisClass::OnPrimaryAssetTypeLoadFinish, InPrimaryAssetType);

	UIDAssetManager::Get().LoadPrimaryAssetsWithType(InPrimaryAssetType, TArray<FName>(), LoadCallback, FStreamableManager::AsyncLoadHighPriority);

	K2_OnAssetTypeLoadStart(InPrimaryAssetType);
	OnAssetTypeLoadStartDelegate.Broadcast(InPrimaryAssetType);
}

void AIDGameState_MainMenu::OnPrimaryAssetTypeLoadFinish(FPrimaryAssetType InPrimaryAssetType)
{
	K2_OnAssetTypeLoadFinish(InPrimaryAssetType);
	OnAssetTypeLoadFinishDelegate.Broadcast(InPrimaryAssetType);
}
//~ End Addons
