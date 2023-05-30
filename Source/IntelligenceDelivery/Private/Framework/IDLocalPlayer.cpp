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

#include "Input/IDSave_PlayerMappedInputs.h"

UIDLocalPlayer::UIDLocalPlayer()
{
//~ Begin Input
	PlayerMappedInputsSlotName = TEXT("PlayerMappedInputs");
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

//~ Begin UI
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

		PostCreateGameUI.Broadcast();
	}
	else
	{
		RemoveHUDWidget();

		RemoveGameWidget();

		CreateLobbyWidget();

		PostCreateMainMenuUI.Broadcast();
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
	T* NewWidget = NewObject<T>(this, InClass, NAME_None, RF_Transactional);

	NewWidget->SetPlayerContext(FLocalPlayerContext(this, GetWorld()));
	
	NewWidget->Initialize();

	return NewWidget;
}
//~ End UI

//~ Begin Input
void UIDLocalPlayer::AddPlayerMappedInput(const FName& InName, const FKey& InKey)
{
	PlayerMappedInputs.Add(InName, InKey);
}

void UIDLocalPlayer::RemovePlayerMappedInput(const FName& InName)
{
	PlayerMappedInputs.Remove(InName);
}

void UIDLocalPlayer::RemoveAllPlayerMappedInputs()
{
	PlayerMappedInputs.Empty();
}

bool UIDLocalPlayer::LoadPlayerMappedInputs()
{
	USaveGame* SaveGameObject = UGameplayStatics::LoadGameFromSlot(PlayerMappedInputsSlotName, 0);

	if (UIDSave_PlayerMappedInputs* PlayerMappedInputsSaveObject = Cast<UIDSave_PlayerMappedInputs>(SaveGameObject))
	{
		PlayerMappedInputs = PlayerMappedInputsSaveObject->PlayerMappedInputs;

		return true;
	}
	return false;
}

bool UIDLocalPlayer::SavePlayerMappedInputs()
{
	if (UIDSave_PlayerMappedInputs* PlayerMappedInputsSaveObject = NewObject<UIDSave_PlayerMappedInputs>(GetTransientPackage(), UIDSave_PlayerMappedInputs::StaticClass()))
	{
		PlayerMappedInputsSaveObject->PlayerMappedInputs = PlayerMappedInputs;

		return UGameplayStatics::SaveGameToSlot(PlayerMappedInputsSaveObject, PlayerMappedInputsSlotName, 0);
	}
	return false;
}

bool UIDLocalPlayer::ApplyPlayerMappedInputs()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
	{
		Subsystem->RemoveAllPlayerMappedKeys();

		for (const TPair<FName, FKey> SampleMappedInput : PlayerMappedInputs)
		{
			Subsystem->AddPlayerMappedKey(SampleMappedInput.Key, SampleMappedInput.Value);
		}
		return true;
	}
	return false;
}
//~ End Input
