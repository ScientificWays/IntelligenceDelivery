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

	
}

//~ Begin General
bool AIDPlayerState::IsLocalPlayerState() const
{
	if (AController* OwnerController = GetOwningController())
	{
		return OwnerController->IsLocalController();
	}
	return false;
}

void AIDPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AIDPlayerState, TeamIdentity);
	DOREPLIFETIME(AIDPlayerState, PlayerStats);
	DOREPLIFETIME(AIDPlayerState, CurrentPopUpInteractState);
}

void AIDPlayerState::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	FScriptDelegate OnPawnSetDelegate;
	OnPawnSetDelegate.BindUFunction(this, TEXT("OnPawnSetCallback"));
	
	OnPawnSet.Add(OnPawnSetDelegate);
}

void AIDPlayerState::ClientInitialize(AController* InController) // APlayerState
{
	Super::ClientInitialize(InController);

	OnSetTeamIdentity();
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
		if (IsABot() && TeamIdentity == FDefaultTeams::None)
		{
			SetTeamIdentity({ NewCharacter->GetDefaultTeamName(), INDEX_NONE });
			SetPlayerName(NewCharacter->GetCharacterBotName());
		}
		NewCharacter->NotifyPlayerStateChanged(this);
	}
	UIDWidgetSubsystem::NotifyPlayerInfoChanged(this);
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
			for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
			{
				SamplePlayerCharacter->UpdateLocalTeamBasedData();
			}
			if (UIDLocalPlayer* IDLocalPlayer = IDPlayerController->GetIDLocalPlayer())
			{
				IDLocalPlayer->CreateHUDWidget();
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
bool AIDPlayerState::IsAliveCharacter() const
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
	AIDGameState* IDGameState = Cast<AIDGameState>(UGameplayStatics::GetGameState(this));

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
	AIDGameState* IDGameState = Cast<AIDGameState>(UGameplayStatics::GetGameState(this));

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
