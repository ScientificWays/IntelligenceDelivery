// Scientific Ways

#include "Framework/IDPlayerState.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDLocalPlayer.h"
#include "Framework/FrameworkTypes.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/Characters/InterceptorCharacter.h"

AIDPlayerState::AIDPlayerState()
{
	TeamIdentity = FDefaultTeamIdentity::None;

	
}

//~ Begin Initialize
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

void AIDPlayerState::ClientInitialize(AController* InController)
{
	Super::ClientInitialize(InController);

	OnRep_TeamIdentity();
}

void AIDPlayerState::CopyProperties(APlayerState* ToPlayerState)
{
	Super::CopyProperties(ToPlayerState);

	AIDPlayerState* ToIDPlayerState = Cast<AIDPlayerState>(ToPlayerState);

	ToIDPlayerState->SetTeamIdentity(TeamIdentity);

	//ToIDPlayerState->SetRejoinTeam(bRejoinTeam);

	ToIDPlayerState->OverridePlayerStats(PlayerStats);
}

void AIDPlayerState::SwapProperties(AIDPlayerState* WithIDPlayerState)
{
	Swap(TeamIdentity, WithIDPlayerState->TeamIdentity);

	//Swap(bRejoinTeam, WithIDPlayerState->bRejoinTeam);

	OnRep_TeamIdentity();

	WithIDPlayerState->OnRep_TeamIdentity();

	Swap(PlayerStats, WithIDPlayerState->PlayerStats);

	ForceNetUpdate();
}

void AIDPlayerState::OnPawnSetCallback(APlayerState* InPlayer, APawn* InNewPawn, APawn* InOldPawn)
{
	TrySetLastRelevantCharacterClassFromPawn(InNewPawn); // Will not set if InNewPawn is nullptr or not APlayableCharacter
}
//~ End Initialize

//~ Begin Team
const bool AIDPlayerState::IsEnemy(AController* InController) const // ITeamInterface
{
	if (TScriptInterface<ITeamInterface> CheckedTeamInterface = InController)
	{
		const FTeamIdentity& CheckedTeamIdentity = CheckedTeamInterface->GetTeamIdentity();

		if (CheckedTeamIdentity.TeamName != FDefaultTeams::Spectator && CheckedTeamIdentity.TeamName != FDefaultTeams::None)
		{
			if (GetTeamIdentity().TeamName != CheckedTeamIdentity.TeamName)
			{
				return true;
			}
		}
	}
	return false;
}

void AIDPlayerState::SetTeamIdentity(const FTeamIdentity& InTeamIdentity)
{
	TeamIdentity = InTeamIdentity;

	OnRep_TeamIdentity();

	ForceNetUpdate();
}

/*void AIDPlayerState::SetRejoinTeam(const bool bNewRejoinTeam)
{
	bRejoinTeam = bNewRejoinTeam;
}*/

void AIDPlayerState::OnRep_TeamIdentity()
{
	if (AIDPlayerController* IDPlayerController = Cast<AIDPlayerController>(GetOwner()))
	{
		if (IDPlayerController->IsLocalController())
		{
			for (TActorIterator<APlayableCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
			{
				SamplePlayerCharacter->UpdateLocalTeamBasedData();
			}
			if (UIDLocalPlayer* IDLocalPlayer = IDPlayerController->GetIDLocalPlayer())
			{
				IDLocalPlayer->CreateHUDWidget();
			}
		}
	}
}
//~ End Team

//~ Begin Pawn
bool AIDPlayerState::IsAlive() const
{
	if (TScriptInterface<ICharacterInterface> CharacterInterface = GetPawn())
	{
		return !CharacterInterface->IsZeroHealth();
	}
	return GetPawn() != nullptr;
}

APlayableCharacter* AIDPlayerState::GetPlayerCharacter() const
{
	return GetPawn<APlayableCharacter>();
}

TSubclassOf<APlayableCharacter> AIDPlayerState::GetLastRelevantCharacterClass() const
{
	return LastRelevantCharacterClass;
}

void AIDPlayerState::TrySetLastRelevantCharacterClassFromPawn(APawn* InPawn)
{
	if (APlayableCharacter* PlayerCharacter = Cast<APlayableCharacter>(InPawn))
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
