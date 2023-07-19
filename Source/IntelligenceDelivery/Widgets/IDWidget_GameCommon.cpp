// Scientific Ways

#include "Widgets/IDWidget_GameCommon.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDPlayerController.h"

//~ Begin Initialize
void UIDWidget_GameCommon::NativeOnInitialized() // UUserWidget
{
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	OwnerIDLocalPlayer = GetOwningLocalPlayer<UIDLocalPlayer>();
	check(OwnerIDLocalPlayer);

	OwnerIDPlayerController = GetOwningPlayer<AIDPlayerController>();
	check(OwnerIDPlayerController);

	OwnerIDPlayerState = OwnerIDPlayerController->GetPlayerState<AIDPlayerState>();
	check(OwnerIDPlayerState);

	Super::NativeOnInitialized();
}
