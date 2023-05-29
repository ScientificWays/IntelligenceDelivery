// Scientific Ways

#include "Widgets/IDWidget_GameCommon.h"

#include "Framework/IDGameState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDPlayerController.h"

//~ Begin Initialize
void UIDWidget_GameCommon::NativeOnInitialized() // UUserWidget
{
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	IDLocalPlayer = GetOwningLocalPlayer<UIDLocalPlayer>();
	check(IDLocalPlayer);

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	IDPlayerController = GetOwningPlayer<AIDPlayerController>();
	check(IDPlayerController);

	Super::NativeOnInitialized();
}
