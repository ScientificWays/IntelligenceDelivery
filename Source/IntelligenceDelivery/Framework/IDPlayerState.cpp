// Scientific Ways

#include "Framework/IDPlayerState.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "Widgets/IDWidgetSubsystem.h"

AIDPlayerState::AIDPlayerState()
{
	TeamIdentity = FDefaultTeamIdentity::None;

	ChatMessageLengthLimit = 100;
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

	FScriptDelegate OnPawnSetDelegate;
	OnPawnSetDelegate.BindUFunction(this, TEXT("OnPawnSetCallback"));

	OnPawnSet.Add(OnPawnSetDelegate);
}

void AIDPlayerState::BeginPlay() // AActor
{
	Super::BeginPlay();

	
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

void AIDPlayerState::OnPawnSetCallback(APlayerState* InPlayerState, APawn* InNewPawn, APawn* InOldPawn)
{
	TrySetLastRelevantCharacterClassFromPawn(InNewPawn); // Will not set if InNewPawn is nullptr or not APlayerCharacter

	if (AIDCharacter_Base* NewCharacter = Cast<AIDCharacter_Base>(InNewPawn))
	{
		if (IsABot())
		{
			if (TeamIdentity == FDefaultTeams::None)
			{
				SetTeamIdentity(NewCharacter->GetDefaultTeamIdentity());
			}
			SetPlayerName(NewCharacter->GetPawnBotName());
		}
		NewCharacter->NotifyPlayerStateChanged(this);
	}
	UIDWidgetSubsystem::NotifyPlayerInfoChanged();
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
		if (IDPlayerController->IsLocalController())
		{
			if (UIDLocalPlayer* IDLocalPlayer = IDPlayerController->GetIDLocalPlayer())
			{
				IDLocalPlayer->CreateHUDWidget();
			}
			for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
			{
				SamplePlayerCharacter->UpdateLocalTeamBasedData();
			}
		}
	}
	UIDWidgetSubsystem::NotifyPlayerInfoChanged();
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
	if (AIDCharacter_Base* Character = GetPawn<AIDCharacter_Base>())
	{
		return Character->IsAlive();
	}
	else
	{
		return GetPawn() != nullptr;
	}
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
//~ End Pawn

//~ Begin PopUp
void AIDPlayerState::SetCurrentPopUpInteractState(EPopUpInteract InCurrentPopUpInteractState)
{
	CurrentPopUpInteractState = InCurrentPopUpInteractState;
	OnRep_CurrentPopUpInteractState();

	ForceNetUpdate();
}

void AIDPlayerState::ServerSetCurrentPopUpInteractState_Implementation(EPopUpInteract InCurrentPopUpInteractState)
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

	//OnRep_PlayerStats();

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
	FString ModifiedMessageString = K2_ModifyChatMessage(InMessageString, bTeamOnly);

	// TODO: Send frequency limit
	if (ModifiedMessageString.Len() <= 0)
	{
		return false;
	}
	Server_TrySendChatMessage(ModifiedMessageString, bTeamOnly);
	return true;
}

void AIDPlayerState::Server_TrySendChatMessage_Implementation(const FString& InMessageString, const bool bTeamOnly)
{
	NetMulticast_OnSendChatMessage(K2_ModifyChatMessage(InMessageString, bTeamOnly), bTeamOnly);
}
	
FString AIDPlayerState::K2_ModifyChatMessage_Implementation(const FString& InMessageString, const bool bTeamOnly) const
{
	FString OutString = InMessageString.TrimStartAndEnd();

	if (OutString.Len() > ChatMessageLengthLimit)
	{
		OutString.LeftInline(ChatMessageLengthLimit);
	}
	return OutString;
}
	
void AIDPlayerState::NetMulticast_OnSendChatMessage_Implementation(const FString& InMessageString, const bool bTeamOnly)
{
	UIDWidgetSubsystem::NotifySendChatMessage(this, InMessageString, bTeamOnly);
}
//~ End Chat
