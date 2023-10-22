// Scientific Ways

#include "Framework/IDPlayerState.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDAbilitySystemGlobals.h"

#include "Widgets/IDWidgetSubsystem.h"

AIDPlayerState::AIDPlayerState()
{
	TeamIdentity = FTeamIdentity::None;
}

//~ Begin Replication
void AIDPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, TeamIdentity);
	DOREPLIFETIME(ThisClass, PlayerStats);
	DOREPLIFETIME(ThisClass, CurrentPopUpInteractState);
}
//~ End Replication

//~ Begin Initialize
void AIDPlayerState::ClientInitialize(AController* InController) // APlayerState
{
	Super::ClientInitialize(InController);
	OnSetTeamIdentity();
}

void AIDPlayerState::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();
	OnPawnSet.AddDynamic(this, &AIDPlayerState::OnPawnSetCallback);
}

void AIDPlayerState::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerBeginPlay.Broadcast(this);
	}
}

void AIDPlayerState::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	Super::EndPlay(InReason);

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerEndPlay.Broadcast(this);
	}
}
//~ End Initialize

//~ Begin General
bool AIDPlayerState::IsLocalPlayerState() const
{
	if (AController* OwnerController = GetOwningController())
	{
		return OwnerController->IsLocalController();
	}
	return false;
}

void AIDPlayerState::CopyProperties(APlayerState* ToPlayerState) // APlayerState
{
	Super::CopyProperties(ToPlayerState);

	AIDPlayerState* ToIDPlayerState = Cast<AIDPlayerState>(ToPlayerState);

	ToIDPlayerState->SetTeamIdentity(GetTeamIdentity());
	ToIDPlayerState->OverridePlayerStats(PlayerStats);
}

void AIDPlayerState::SwapProperties(AIDPlayerState* WithIDPlayerState)
{
	Swap(TeamIdentity, WithIDPlayerState->TeamIdentity);
	OnSetTeamIdentity();
	WithIDPlayerState->OnSetTeamIdentity();

	Swap(PlayerStats, WithIDPlayerState->PlayerStats);

	ForceNetUpdate();
}
//~ End General

//~ Begin Team
void AIDPlayerState::SetTeamIdentity(const FTeamIdentity& InTeamIdentity)
{
	TeamIdentity = InTeamIdentity;
	OnSetTeamIdentity();
}

void AIDPlayerState::OnSetTeamIdentity()
{
	if (AIDPlayerController* IDPlayerController = Cast<AIDPlayerController>(GetOwner()))
	{
		if (HasActorBegunPlay() && IDPlayerController->IsLocalController())
		{
			if (UIDLocalPlayer* IDLocalPlayer = IDPlayerController->GetIDLocalPlayer())
			{
				IDLocalPlayer->CreateHUDWidget();
			}
			for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
			{
				SamplePlayerCharacter->HandleStateFullUpdate();
			}
			AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
			check(IDGameState);

			IDGameState->UpdateTeamBasedVisibilityActors();
			IDGameState->UpdateReplicatedSequenceState();
			IDGameState->OnTeamDataChanged.Broadcast();
		}
	}
	ForceNetUpdate();
}

void AIDPlayerState::OnRep_TeamIdentity()
{
	OnSetTeamIdentity();
}
//~ End Team

//~ Begin Pawn
bool AIDPlayerState::IsAlive() const
{
	if (UIDASC_Base* PawnASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(GetPawn()))
	{
		return PawnASC->IsAlive();
	}
	return GetPawn() != nullptr;
}

bool AIDPlayerState::IsInGhostMode() const
{
	if (UIDASC_Base* PawnASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(GetPawn()))
	{
		return PawnASC->IsInGhostMode();
	}
	return false;
}

APlayerCharacter* AIDPlayerState::GetPlayerCharacter() const
{
	return GetPawn<APlayerCharacter>();
}

TSubclassOf<APlayerCharacter> AIDPlayerState::GetLastRelevantCharacterClass() const
{
	return LastRelevantCharacterClass;
}

void AIDPlayerState::TrySetLastRelevantCharacterClassFromPawn(APawn* InPawn)
{
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(InPawn))
	{
		LastRelevantCharacterClass = PlayerCharacter->GetClass();
	}
}

void AIDPlayerState::OnPawnSetCallback(APlayerState* InPlayerState, APawn* InNewPawn, APawn* InOldPawn)
{
	TrySetLastRelevantCharacterClassFromPawn(InNewPawn); // Will not set if InNewPawn is nullptr or not APlayerCharacter

	if (AIDCharacter_Base* NewCharacter = Cast<AIDCharacter_Base>(InNewPawn))
	{
		if (IsABot())
		{
			if (TeamIdentity == FTeamIdentity::None)
			{
				SetTeamIdentity(NewCharacter->GetDefaultTeamIdentity());
			}
			SetPlayerName(NewCharacter->GetPawnBotName());
		}
		NewCharacter->NotifyPlayerStateChanged(this);
	}
}
//~ End Pawn

//~ Begin PopUp
void AIDPlayerState::SetCurrentPopUpInteractState(EPopUpInteract InCurrentPopUpInteractState)
{
	CurrentPopUpInteractState = InCurrentPopUpInteractState;
	OnRep_CurrentPopUpInteractState();

	ForceNetUpdate();
}

void AIDPlayerState::Server_SetCurrentPopUpInteractState_Implementation(EPopUpInteract InCurrentPopUpInteractState)
{
	AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	if (IDGameState->IsPopUpActive() && CurrentPopUpInteractState == EPopUpInteract::None)
	{
		SetCurrentPopUpInteractState(InCurrentPopUpInteractState);

		AIDGameMode* IDGameMode = Cast<AIDGameMode>(UGameplayStatics::GetGameMode(this));
		check(IDGameMode);

		IDGameMode->TryClosePopUp(false);
	}
}

void AIDPlayerState::OnRep_CurrentPopUpInteractState()
{
	AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	IDGameState->OnPopUpInfoChanged.Broadcast();
}
//~ End PopUp

//~ Begin Stats
void AIDPlayerState::Local_SetStatsWidgetActive(bool bInActive)
{
	bStatsWidgetActive = bInActive;

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerStatsWidgetActiveStateChanged.Broadcast(this);
	}
}

FStatInfo& AIDPlayerState::GetStatInfoRef(const FName& InStatType)
{
	for (FStatInfo& SampleStatInfo : PlayerStats)
	{
		if (SampleStatInfo.StatType == InStatType)
		{
			return SampleStatInfo;
		}
	}
	return PlayerStats.Add_GetRef({InStatType, 0.0f});
}

void AIDPlayerState::OverridePlayerStats(const TArray<FStatInfo>& InPlayerStats)
{
	PlayerStats = InPlayerStats;
	ForceNetUpdate();
}

void AIDPlayerState::AddStatValue(const FName& InStatType, const float InValue)
{
	FStatInfo& StatInfo = GetStatInfoRef(InStatType);
	StatInfo.StatValue += InValue;
}
//~ End Stats

//~ Begin Chat
bool AIDPlayerState::TrySendChatMessage(const FString& InMessageString, const bool bTeamOnly)
{
	AIDGameState_Base* IDGameState_Base = GetWorld()->GetGameState<AIDGameState_Base>();
	check(IDGameState_Base);

	FString ModifiedMessageString = IDGameState_Base->K2_ModifyChatMessage(this, InMessageString, bTeamOnly);

	// TODO: Send frequency limit
	if (ModifiedMessageString.Len() <= 0)
	{
		return false;
	}
	if (HasAuthority())
	{
		IDGameState_Base->NetMulticast_OnSendChatMessage(this, ModifiedMessageString, bTeamOnly);
	}
	else
	{
		Server_TrySendChatMessage(ModifiedMessageString, bTeamOnly);
	}
	return true;
}

void AIDPlayerState::Server_TrySendChatMessage_Implementation(const FString& InMessageString, const bool bTeamOnly)
{
	TrySendChatMessage(InMessageString, bTeamOnly);
}
//~ End Chat
