// Scientific Ways

#include "Widgets/IDWidget_MenuCommon.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDGameState_MainMenu.h"
#include "Framework/IDPlayerController.h"
#include "Framework/IDPlayerController_MainMenu.h"

//~ Begin Initialize
void UIDWidget_MenuCommon::NativeOnInitialized() // UUserWidget
{
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	ensure(IDGameInstance);

	OwnerIDLocalPlayer = GetOwningLocalPlayer<UIDLocalPlayer>();
	ensure(OwnerIDLocalPlayer);

	if (OwnerIDLocalPlayer)
	{
		UpdateAsGameWidgetDelegate.BindUFunction(this, TEXT("UpdateAsGameWidget"));
		OwnerIDLocalPlayer->PostCreateGameWidgets.Add(UpdateAsGameWidgetDelegate);

		UpdateAsMainMenuWidgetDelegate.BindUFunction(this, TEXT("UpdateAsMainMenuWidget"));
		OwnerIDLocalPlayer->PostCreateMainMenuWidgets.Add(UpdateAsMainMenuWidgetDelegate);

		OwnerIDLocalPlayer->IsMainMenuWidgetSetActive() ? UpdateAsMainMenuWidget() : UpdateAsGameWidget();
	}
	Super::NativeOnInitialized();
}

void UIDWidget_MenuCommon::UpdateAsGameWidget()
{
	IDGameState_MainMenu = nullptr;
	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	ensure(IDGameState);

	OwnerIDPlayerController_MainMenu = nullptr;
	OwnerIDPlayerController = GetOwningPlayer<AIDPlayerController>();
	ensure(OwnerIDPlayerController);

	OwnerIDPlayerState = OwnerIDPlayerController->GetPlayerState<AIDPlayerState>();
	ensure(OwnerIDPlayerState);

	bInMainMenu = false;

	K2_UpdateAsGameWidget();
}

void UIDWidget_MenuCommon::UpdateAsMainMenuWidget()
{
	IDGameState = nullptr;
	IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	ensure(IDGameState_MainMenu);

	OwnerIDPlayerController = nullptr;
	OwnerIDPlayerController_MainMenu = GetOwningPlayer<AIDPlayerController_MainMenu>();
	ensure(OwnerIDPlayerController_MainMenu);

	OwnerIDPlayerState = OwnerIDPlayerController_MainMenu->GetPlayerState<AIDPlayerState>();
	ensure(OwnerIDPlayerState);

	bInMainMenu = true;

	K2_UpdateAsMainMenuWidget();
}
//~ End Initialize
