// Scientific Ways

#include "Framework/IDLocalPlayer.h"

#include "Framework/IDGameState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/Types_Framework.h"
#include "Framework/IDPlayerController.h"

#include "UI/IDHUDWidget.h"
#include "UI/IDGameWidget.h"
#include "UI/IDMenuWidget.h"
#include "UI/IDLobbyWidget.h"

#include "Framework/IDGameState.h"

UIDLocalPlayer::UIDLocalPlayer()
{

}

//~ Begin Initialize
void UIDLocalPlayer::PlayerAdded(UGameViewportClient* InViewportClient, int32 InControllerID) // Initialize
{
	Super::PlayerAdded(InViewportClient, InControllerID);

	IDGameInstance = Cast<UIDGameInstance>(GetGameInstance());

	check(IDGameInstance);
}

void UIDLocalPlayer::PlayerAdded(UGameViewportClient* InViewportClient, FPlatformUserId InUserId) // Initialize
{
	Super::PlayerAdded(InViewportClient, InUserId);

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
	if (MenuWidget)
	{
		MenuWidget->SetPlayerContext(FLocalPlayerContext(this, GetWorld()));

		// Menu widget gets removed when it's not seamless travel, so always re-add it manually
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

		IDGameInstance->OnLoadGame.Broadcast();
	}
	else
	{
		RemoveHUDWidget();

		RemoveGameWidget();

		CreateLobbyWidget();

		IDGameInstance->OnLoadMenu.Broadcast();
	}
}

void UIDLocalPlayer::CreateMenuWidget()
{
	RemoveMenuWidget();

	if (MenuWidgetClass)
	{
		MenuWidget = CreateWidgetObject<UIDMenuWidget>(MenuWidgetClass);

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
		LobbyWidget = CreateWidgetObject<UIDLobbyWidget>(LobbyWidgetClass);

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
		GameWidget = CreateWidgetObject<UIDGameWidget>(GameWidgetClass);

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
	if (TSubclassOf<UIDHUDWidget> HUDWidgetClass = IDGameState->K2_GetHUDWidgetClassForPlayer(IDPlayerController))
	{
		HUDWidget = CreateWidgetObject<UIDHUDWidget>(HUDWidgetClass);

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
