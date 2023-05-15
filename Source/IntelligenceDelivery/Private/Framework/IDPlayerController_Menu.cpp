// Scientific Ways

#include "Framework/IDPlayerController_Menu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameMode_Menu.h"
#include "Framework/IDGameState_Menu.h"

//~ Begin Initialize
void AIDPlayerController_Menu::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	if (IsLocalController())
	{
		FInputModeUIOnly InputMode;

		SetInputMode(InputMode);

		SetShowMouseCursor(true);
	}
}

void AIDPlayerController_Menu::BeginPlay() // AActor
{
	Super::BeginPlay();

	
}
//~ End Initialize

//~ Begin Player
void AIDPlayerController_Menu::SetPlayer(UPlayer* InPlayer) // APlayerController
{
	Super::SetPlayer(InPlayer);

	IDLocalPlayer = Cast<UIDLocalPlayer>(Player);

	check(IDLocalPlayer);

	IDLocalPlayer->UpdateWidgetSet(false);

	IDLocalPlayer->LoadPlayerMappedInputs();

	IDLocalPlayer->ApplyPlayerMappedInputs();
}
//~ End Player

//~ Begin Team
const FTeamIdentity& AIDPlayerController_Menu::GetTeamIdentity() const
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();

	return IDPlayerState ? IDPlayerState->GetTeamIdentity() : FDefaultTeamIdentity::None;
}

bool AIDPlayerController_Menu::TryJoinTeam(const FTeamIdentity& InNewTeamIdentity)
{
	AIDGameState_Menu* IDGameState_Menu = GetWorld()->GetGameState<AIDGameState_Menu>();

	check(IDGameState_Menu);

	const bool bCanJoin = IDGameState_Menu->IsTeamJoinable(InNewTeamIdentity);

	if (bCanJoin)
	{
		ServerTryJoinTeam(InNewTeamIdentity);
	}
	return bCanJoin;
}

void AIDPlayerController_Menu::ServerTryJoinTeam_Implementation(const FTeamIdentity& InNewTeamIdentity)
{
	AIDGameState_Menu* IDGameState_Menu = GetWorld()->GetGameState<AIDGameState_Menu>();

	check(IDGameState_Menu);

	if (IDGameState_Menu->IsTeamJoinable(InNewTeamIdentity))
	{
		AIDGameMode_Menu* IDGameMode_Menu = GetWorld()->GetAuthGameMode<AIDGameMode_Menu>();

		check(IDGameMode_Menu);

		AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();

		check(IDPlayerState);

		IDGameMode_Menu->OnPlayerLeaveTeam(IDPlayerState, IDPlayerState->GetTeamIdentity());

		IDGameMode_Menu->OnPlayerJoinTeam(IDPlayerState, InNewTeamIdentity);
	}
}
//~ End Team
