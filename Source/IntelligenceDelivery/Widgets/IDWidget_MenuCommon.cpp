// Scientific Ways

#include "Widgets/IDWidget_MenuCommon.h"

#include "Framework/IDGameState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDGameState_MainMenu.h"
#include "Framework/IDPlayerController.h"
#include "Framework/IDPlayerController_MainMenu.h"

//~ Begin Initialize
void UIDWidget_MenuCommon::NativeOnInitialized() // UUserWidget
{
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState || IDGameState_MainMenu);

	IDLocalPlayer = GetOwningLocalPlayer<UIDLocalPlayer>();
	check(IDLocalPlayer);

	UpdateAsGameWidgetDelegate.BindUFunction(this, TEXT("UpdateAsGameWidget"));
	IDLocalPlayer->PostCreateGameWidgets.Add(UpdateAsGameWidgetDelegate);

	UpdateAsMainMenuWidgetDelegate.BindUFunction(this, TEXT("UpdateAsMainMenuWidget"));
	IDLocalPlayer->PostCreateMainMenuWidgets.Add(UpdateAsMainMenuWidgetDelegate);

	IDPlayerController = GetOwningPlayer<AIDPlayerController>();
	IDPlayerController_MainMenu = GetOwningPlayer<AIDPlayerController_MainMenu>();
	check(IDPlayerController || IDPlayerController_MainMenu);

	Super::NativeOnInitialized();
}

void UIDWidget_MenuCommon::UpdateAsGameWidget()
{
	IDPlayerController_MainMenu = nullptr;
	IDPlayerController = GetOwningPlayer<AIDPlayerController>();
	check(IDPlayerController);

	IDGameState_MainMenu = nullptr;
	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	bInMainMenu = false;

	K2_UpdateAsGameWidget();
}

void UIDWidget_MenuCommon::UpdateAsMainMenuWidget()
{
	IDPlayerController = nullptr;
	IDPlayerController_MainMenu = GetOwningPlayer<AIDPlayerController_MainMenu>();
	check(IDPlayerController_MainMenu);

	IDGameState = nullptr;
	IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	bInMainMenu = true;

	K2_UpdateAsMainMenuWidget();
}
//~ End Initialize
