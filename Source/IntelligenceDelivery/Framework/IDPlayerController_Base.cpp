// Scientific Ways

#include "Framework/IDPlayerController_Base.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDGameMode_Base.h"
#include "Framework/IDGameState_Base.h"

AIDPlayerController_Base::AIDPlayerController_Base()
{
	bUseMainMenuWidgetSet = false;
}

//~ Begin Replication
//~ End Replication

//~ Begin Initialize
void AIDPlayerController_Base::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		check(!HasAuthority() || PlayerState);
		TryUpdateWidgetSet();
	}
}

void AIDPlayerController_Base::NotifyLoadedWorld(FName InWorldPackageName, bool bInFinalDest) // APlayerController
{
	Super::NotifyLoadedWorld(InWorldPackageName, bInFinalDest);


}
//~ End Initialize

//~ Begin Travel
void AIDPlayerController_Base::PreClientTravel(const FString& InPendingURL, ETravelType InTravelType, bool bIsSeamlessTravel) // APlayerController
{
	Super::PreClientTravel(InPendingURL, InTravelType, bIsSeamlessTravel);
	//ToggleTravelWidget(true);
}

void AIDPlayerController_Base::ClientTravelInternal_Implementation(const FString& InURL, ETravelType InTravelType, bool bSeamless, FGuid InMapPackageGuid) // APlayerController
{
	UE_LOG(LogServer, Verbose, TEXT("%s AIDPlayerController_Base::ClientTravelInternal_Implementation(InURL = %s, InTravelType = %i, bSeamless = %b, InMapPackageGuid = %s)"), *GetName(), *InURL, static_cast<int32>(InTravelType), bSeamless, *InMapPackageGuid.ToString());
	Super::ClientTravelInternal_Implementation(InURL, InTravelType, bSeamless, InMapPackageGuid);
}
//~ End Travel

//~ Begin Player
bool AIDPlayerController_Base::CanRestartPlayer()
{
	return Super::CanRestartPlayer();
}

void AIDPlayerController_Base::ReceivedPlayer() // APlayerController
{
	Super::ReceivedPlayer();

	// Initialization only for local players
	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		IDLocalPlayer = Cast<UIDLocalPlayer>(LocalPlayer);
		check(IDLocalPlayer);

		IDLocalPlayer->LoadInputSettings();
		//IDLocalPlayer->ApplyInputSettings();
		TryUpdateWidgetSet();
	}
}
//~ End Player

//~ Begin Team
const FTeamIdentity& AIDPlayerController_Base::GetTeamIdentity() const // ITeamInterface
{
	AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>();
	return IDPlayerState ? IDPlayerState->GetTeamIdentity() : FTeamIdentity::None;
}

void AIDPlayerController_Base::SetTeamIdentity(const FTeamIdentity& InTeamIdentity) // ITeamInderface
{
	if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
	{
		IDPlayerState->SetTeamIdentity(InTeamIdentity);
	}
}

bool AIDPlayerController_Base::TryJoinTeam_Request(const FTeamIdentity& InNewTeamIdentity)
{
	const FTeamIdentity& CurrentTeamIdentity = GetTeamIdentity();

	if (InNewTeamIdentity.TeamName == CurrentTeamIdentity.TeamName
		&& (InNewTeamIdentity.UniqueSlotIndex == INDEX_NONE || InNewTeamIdentity.UniqueSlotIndex == CurrentTeamIdentity.UniqueSlotIndex))
	{
		return false;
	}
	AIDGameState_Base* IDGameState_Base = GetWorld()->GetGameState<AIDGameState_Base>();
	check(IDGameState_Base);

	bool bCanJoin = false;	
	if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
	{
		bCanJoin = IDGameState_Base->CanPlayerJoinTeam(IDPlayerState, InNewTeamIdentity);
		if (bCanJoin)
		{
			Server_TryJoinTeam(InNewTeamIdentity);
		}
		OnTryJoinTeam.Broadcast(bCanJoin);
	}
	return bCanJoin;
}

void AIDPlayerController_Base::Server_TryJoinTeam_Implementation(const FTeamIdentity& InNewTeamIdentity)
{
	if (AIDGameState_Base* IDGameState_Base = GetWorld()->GetGameState<AIDGameState_Base>())
	{
		if (AIDPlayerState* IDPlayerState = GetPlayerState<AIDPlayerState>())
		{
			if (IDGameState_Base->CanPlayerJoinTeam(IDPlayerState, InNewTeamIdentity))
			{
				if (AIDGameMode_Base* IDGameMode_Base = GetWorld()->GetAuthGameMode<AIDGameMode_Base>())
				{
					const FTeamIdentity& OldTeamIdentity = IDPlayerState->GetTeamIdentity();

					IDGameMode_Base->OnPlayerLeaveTeam(IDPlayerState, OldTeamIdentity);
					IDGameMode_Base->OnPlayerJoinTeam(IDPlayerState, InNewTeamIdentity);
					return;
				}
			}
		}
	}
}
//~ End Team

//~ Begin Widgets
void AIDPlayerController_Base::TryUpdateWidgetSet()
{
	if (IDLocalPlayer && PlayerState && HasActorBegunPlay())
	{
		IDLocalPlayer->UpdateWidgetSet(bUseMainMenuWidgetSet);
		BP_OnWidgetSetUpdated(bUseMainMenuWidgetSet);
	}
}
//~ End Widgets
