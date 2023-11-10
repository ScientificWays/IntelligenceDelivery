// Scientific Ways

#include "Framework/IDPlayerController_MainMenu.h"

#include "Framework/IDGameMode_MainMenu.h"
#include "Framework/IDGameState_MainMenu.h"

AIDPlayerController_MainMenu::AIDPlayerController_MainMenu()
{
	bUseMainMenuWidgetSet = true;
}

//~ Begin Initialize
void AIDPlayerController_MainMenu::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		FInputModeUIOnly InputMode;
		SetInputMode(InputMode);

		SetShowMouseCursor(true);
	}
}
//~ End Initialize

//~ Begin Team
bool AIDPlayerController_MainMenu::TrySelectUniqueSlotClass_Request(int32 InClassArrayIndex)
{
	AIDGameState_MainMenu* IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	const bool bCanSelect = IDGameState_MainMenu->CanSetTeamUniqueSlotClassTo(GetTeamIdentity(), InClassArrayIndex);
	if (bCanSelect)
	{
		Server_TrySelectUniqueSlotClass(InClassArrayIndex);
	}
	return bCanSelect;
}

void AIDPlayerController_MainMenu::Server_TrySelectUniqueSlotClass_Implementation(int32 InIndex)
{
	AIDGameState_MainMenu* IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	IDGameState_MainMenu->TrySetTeamUniqueSlotClassTo(GetTeamIdentity(), InIndex);
}
//~ End Team
