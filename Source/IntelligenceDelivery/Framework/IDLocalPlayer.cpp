// Scientific Ways

#include "Framework/IDLocalPlayer.h"

#include "Framework/IDGameState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/Types_Framework.h"
#include "Framework/IDPlayerController.h"

#include "Widgets/IDWidget_HUD.h"
#include "Widgets/IDWidget_Game.h"
#include "Widgets/IDWidget_Menu.h"
#include "Widgets/IDWidget_Lobby.h"

#include "Input/IDSave_PlayerMappedKeys.h"

UIDLocalPlayer::UIDLocalPlayer()
{
//~ Begin Input
	PlayerMappedKeysSaveSlotName = TEXT("PlayerMappedKeys");
//~ End Input
}

//~ Begin Initialize
void UIDLocalPlayer::PlayerAdded(UGameViewportClient* InViewportClient, int32 InControllerID) // Initialize
{
	Super::PlayerAdded(InViewportClient, InControllerID);
	PostPlayerAdded();
}

void UIDLocalPlayer::PlayerAdded(UGameViewportClient* InViewportClient, FPlatformUserId InUserId) // Initialize
{
	Super::PlayerAdded(InViewportClient, InUserId);
	PostPlayerAdded();
}

void UIDLocalPlayer::PostPlayerAdded()
{
	IDGameInstance = Cast<UIDGameInstance>(GetGameInstance());
	check(IDGameInstance);
}

bool UIDLocalPlayer::SpawnPlayActor(const FString& InURL, FString& OutError, UWorld* InWorld) // Initialize
{
	if (!Super::SpawnPlayActor(InURL, OutError, InWorld))
	{
		return false;
	}
	return true;
}
//~ End Initialize

//~ Begin Widgets
void UIDLocalPlayer::UpdateWidgetSet(const bool bGameSet)
{
	if (MenuWidget) // Keep menu widget between maps
	{
		MenuWidget->SetPlayerContext(FLocalPlayerContext(this, GetWorld()));

		// Menu widget gets removed from screen when it's not seamless travel, so always re-add it manually
		MenuWidget->RemoveFromParent();
		MenuWidget->AddToViewport(ZOrder_Menu);
	}
	else
	{
		CreateMenuWidget();
	}
	if (bGameSet)
	{
		RemoveLobbyWidget();

		CreateGameWidget();
		CreateHUDWidget();

		PostCreateGameWidgets.Broadcast();
	}
	else
	{
		RemoveHUDWidget();
		RemoveGameWidget();

		CreateLobbyWidget();

		PostCreateMainMenuWidgets.Broadcast();
	}
}

void UIDLocalPlayer::CreateMenuWidget()
{
	RemoveMenuWidget();

	if (MenuWidgetClass)
	{
		MenuWidget = CreateWidgetObject<UIDWidget_Menu>(MenuWidgetClass);

		check(MenuWidget);

		MenuWidget->AddToViewport(ZOrder_Menu);
	}
}

void UIDLocalPlayer::RemoveMenuWidget()
{
	if (MenuWidget)
	{
		MenuWidget->RemoveFromParent();
	}
}

void UIDLocalPlayer::CreateLobbyWidget()
{
	RemoveLobbyWidget();

	if (LobbyWidgetClass)
	{
		LobbyWidget = CreateWidgetObject<UIDWidget_Lobby>(LobbyWidgetClass);
		check(LobbyWidget);

		LobbyWidget->AddToPlayerScreen(ZOrder_Lobby);
	}
}

void UIDLocalPlayer::RemoveLobbyWidget()
{
	if (LobbyWidget)
	{
		LobbyWidget->RemoveFromParent();
	}
}

void UIDLocalPlayer::CreateGameWidget()
{
	RemoveGameWidget();

	if (GameWidgetClass)
	{
		GameWidget = CreateWidgetObject<UIDWidget_Game>(GameWidgetClass);
		check(GameWidget);

		GameWidget->SetExtraWidget(EExtraWidgetType::None);

		GameWidget->AddToPlayerScreen(ZOrder_Game);
	}
}

void UIDLocalPlayer::RemoveGameWidget()
{
	if (GameWidget)
	{
		GameWidget->RemoveFromParent();
	}
}

void UIDLocalPlayer::CreateHUDWidget()
{
	RemoveHUDWidget();

	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
	if (IDGameState == nullptr)
	{
		return;
	}
	AIDPlayerController* IDPlayerController = Cast<AIDPlayerController>(PlayerController);
	if (IDPlayerController == nullptr)
	{
		return;
	}
	if (TSubclassOf<UIDWidget_HUD> HUDWidgetClass = IDGameState->K2_GetHUDWidgetClassForPlayer(IDPlayerController))
	{
		HUDWidget = CreateWidgetObject<UIDWidget_HUD>(HUDWidgetClass);
		check(HUDWidget);

		IDPlayerController->TryUpdateHUDWidgetVisibility();
		HUDWidget->AddToPlayerScreen(ZOrder_HUD);
	}
}

void UIDLocalPlayer::RemoveHUDWidget()
{
	if (HUDWidget)
	{
		HUDWidget->RemoveFromParent();
		HUDWidget = nullptr;
	}
}

template<class T>
T* UIDLocalPlayer::CreateWidgetObject(const TSubclassOf<T>& InClass)
{
	T* NewWidget = NewObject<T>(GetWorld(), InClass, NAME_None, RF_Transactional);
	NewWidget->SetPlayerContext(FLocalPlayerContext(this, GetWorld()));
	NewWidget->Initialize();
	return NewWidget;
}
//~ End Widgets

//~ Begin Input
void UIDLocalPlayer::AddPlayerMappedInput(const FName& InName, const FKey& InKey)
{
	PlayerMappedKeys.Add(InName, InKey);
}

void UIDLocalPlayer::RemovePlayerMappedInput(const FName& InName)
{
	PlayerMappedKeys.Remove(InName);
}

void UIDLocalPlayer::RemoveAllPlayerMappedKeys()
{
	PlayerMappedKeys.Empty();
}

bool UIDLocalPlayer::LoadPlayerMappedKeys()
{
	USaveGame* SaveGameObject = UGameplayStatics::LoadGameFromSlot(PlayerMappedKeysSaveSlotName, 0);

	if (UIDSave_PlayerMappedKeys* PlayerMappedKeysSaveObject = Cast<UIDSave_PlayerMappedKeys>(SaveGameObject))
	{
		PlayerMappedKeys = PlayerMappedKeysSaveObject->PlayerMappedKeys;
		return true;
	}
	return false;
}

bool UIDLocalPlayer::SavePlayerMappedKeys()
{
	if (UIDSave_PlayerMappedKeys* PlayerMappedKeysSaveObject = NewObject<UIDSave_PlayerMappedKeys>(GetTransientPackage(), UIDSave_PlayerMappedKeys::StaticClass()))
	{
		PlayerMappedKeysSaveObject->PlayerMappedKeys = PlayerMappedKeys;
		return UGameplayStatics::SaveGameToSlot(PlayerMappedKeysSaveObject, PlayerMappedKeysSaveSlotName, 0);
	}
	return false;
}

bool UIDLocalPlayer::ApplyPlayerMappedKeys()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
	{
		Subsystem->RemoveAllPlayerMappedKeys();

		for (const TPair<FName, FKey> SampleMappedInput : PlayerMappedKeys)
		{
			Subsystem->AddPlayerMappedKey(SampleMappedInput.Key, SampleMappedInput.Value);
		}
		return true;
	}
	return false;
}
//~ End Input
