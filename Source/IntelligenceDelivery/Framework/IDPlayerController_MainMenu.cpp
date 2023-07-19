// Scientific Ways

#include "Framework/IDPlayerController_MainMenu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameMode_MainMenu.h"
#include "Framework/IDGameState_MainMenu.h"

AIDPlayerController_MainMenu::AIDPlayerController_MainMenu()
{

}

//~ Begin Replication
void AIDPlayerController_MainMenu::NotifyGameStateReplicated()
{
	if (PlayerState) // Game state and player state are valid
	{
		UpdateWidgetSetAsMenuSet();
	}
}

void AIDPlayerController_MainMenu::NotifyPlayerStateReplicated()
{
	if (GetWorld() && GetWorld()->GetGameState()) // Game state and player state are valid
	{
		UpdateWidgetSetAsMenuSet();
	}
}
//~ End Replication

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

//~ Begin Travel
void AIDPlayerController_MainMenu::PreClientTravel(const FString& InPendingURL, ETravelType InTravelType, bool bIsSeamlessTravel) // APlayerController
{
	Super::PreClientTravel(InPendingURL, InTravelType, bIsSeamlessTravel);
	//ToggleTravelWidget(true);
}

void AIDPlayerController_MainMenu::ClientTravelInternal_Implementation(const FString& InURL, ETravelType InTravelType, bool bSeamless, FGuid InMapPackageGuid) // APlayerController
{
	UE_LOG(LogServer, Verbose, TEXT("%s AIDPlayerController_MainMenu::ClientTravelInternal_Implementation(InURL = %s, InTravelType = %i, bSeamless = %b, InMapPackageGuid = %s)"), *GetName(), *InURL, static_cast<int32>(InTravelType), bSeamless, *InMapPackageGuid.ToString());
	Super::ClientTravelInternal_Implementation(InURL, InTravelType, bSeamless, InMapPackageGuid);
}
//~ End Travel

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

void AIDPlayerController_MainMenu::OnRep_PlayerState() // AController
{
	Super::OnRep_PlayerState();
	NotifyPlayerStateReplicated();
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
		Server_TryJoinTeam(InNewTeamIdentity);
	}
	return bCanJoin;
}

void AIDPlayerController_MainMenu::Server_TryJoinTeam_Implementation(const FTeamIdentity& InNewTeamIdentity)
{
	AIDGameState_MainMenu* IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	if (IDGameState_MainMenu->IsTeamJoinable(InNewTeamIdentity))
	{
		AIDGameMode_MainMenu* IDGameMode_MainMenu = GetWorld()->GetAuthGameMode<AIDGameMode_MainMenu>();
		check(IDGameMode_MainMenu);

		AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
		check(IDPlayerState);

		IDGameMode_MainMenu->OnPlayerLeaveTeam(IDPlayerState, GetTeamIdentity());
		IDGameMode_MainMenu->OnPlayerJoinTeam(IDPlayerState, InNewTeamIdentity);
	}
}

bool AIDPlayerController_MainMenu::TrySelectClass(int32 InClassArrayIndex)
{
	AIDGameState_MainMenu* IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	const bool bCanSelect = IDGameState_MainMenu->CanSelectUniqueSlotClass(GetTeamIdentity(), InClassArrayIndex);
	if (bCanSelect)
	{
		ServerTrySelectClass(InClassArrayIndex);
	}
	return bCanSelect;
}

void AIDPlayerController_MainMenu::ServerTrySelectClass_Implementation(int32 InClassArrayIndex)
{
	AIDGameState_MainMenu* IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	check(IDGameState_MainMenu);

	if (IDGameState_MainMenu->CanSelectUniqueSlotClass(GetTeamIdentity(), InClassArrayIndex))
	{
		AIDGameMode_MainMenu* IDGameMode_MainMenu = GetWorld()->GetAuthGameMode<AIDGameMode_MainMenu>();
		check(IDGameMode_MainMenu);

		AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
		check(IDPlayerState);

		IDGameMode_MainMenu->SetUniqueSlotSelectedClass(GetTeamIdentity(), InClassArrayIndex);
	}
}
//~ End Team
