// Scientific Ways

#include "Framework/IDPlayerController_MainMenu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameMode_MainMenu.h"
#include "Framework/IDGameState_MainMenu.h"

//~ Begin Initialize
void AIDPlayerController_MainMenu::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}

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

//~ Begin Player
void AIDPlayerController_MainMenu::ReceivedPlayer() // APlayerController
{
	Super::ReceivedPlayer();

	check(Player);
	IDLocalPlayer = Cast<UIDLocalPlayer>(Player);

	ensureMsgf(IDLocalPlayer, TEXT("Bad cast to IDLocalPlayer from class %s"), *(Player->GetClass()->GetName()));

	if (IDLocalPlayer)
	{
		IDLocalPlayer->UpdateWidgetSet(false);

		IDLocalPlayer->LoadPlayerMappedKeys();
		IDLocalPlayer->ApplyPlayerMappedKeys();
	}
}
//~ End Player

//~ Begin Widgets
void AIDPlayerController_MainMenu::UpdateWidgetSetAsMenuSet()
{
	check(IDLocalPlayer);
	IDLocalPlayer->UpdateWidgetSet(false);
}
//~ End Widgets

//~ Begin Team
const FTeamIdentity& AIDPlayerController_MainMenu::GetTeamIdentity() const
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();

	return IDPlayerState ? IDPlayerState->GetTeamIdentity() : FDefaultTeamIdentity::None;
}

bool AIDPlayerController_MainMenu::TryJoinTeam(const FTeamIdentity& InNewTeamIdentity)
{
	AIDGameState_MainMenu* IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	const bool bCanJoin = IDGameState_MainMenu->IsTeamJoinable(InNewTeamIdentity);

	if (bCanJoin)
	{
		ServerTryJoinTeam(InNewTeamIdentity);
	}
	return bCanJoin;
}

void AIDPlayerController_MainMenu::ServerTryJoinTeam_Implementation(const FTeamIdentity& InNewTeamIdentity)
{
	AIDGameState_MainMenu* IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	if (IDGameState_MainMenu->IsTeamJoinable(InNewTeamIdentity))
	{
		AIDGameMode_MainMenu* IDGameMode_MainMenu = GetWorld()->GetAuthGameMode<AIDGameMode_MainMenu>();

		check(IDGameMode_MainMenu);

		AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();

		check(IDPlayerState);

		IDGameMode_MainMenu->OnPlayerLeaveTeam(IDPlayerState, IDPlayerState->GetTeamIdentity());

		IDGameMode_MainMenu->OnPlayerJoinTeam(IDPlayerState, InNewTeamIdentity);
	}
}
//~ End Team
