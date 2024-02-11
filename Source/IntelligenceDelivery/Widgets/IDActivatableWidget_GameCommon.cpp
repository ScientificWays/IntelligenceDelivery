// Scientific Ways

#include "Widgets/IDActivatableWidget_GameCommon.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDPlayerController.h"

//~ Begin Initialize
void UIDActivatableWidget_GameCommon::NativeOnInitialized() // UUserWidget
{
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	ensure(IDGameInstance);

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	ensure(IDGameState);

	OwnerIDLocalPlayer = GetOwningLocalPlayer<UIDLocalPlayer>();
	ensure(OwnerIDLocalPlayer);

	OwnerIDPlayerController = GetOwningPlayer<AIDPlayerController>();
	ensure(OwnerIDPlayerController);

	if (OwnerIDPlayerController)
	{
		OwnerIDPlayerState = OwnerIDPlayerController->GetPlayerState<AIDPlayerState>();
		ensure(OwnerIDPlayerState);
	}
	Super::NativeOnInitialized();
}
