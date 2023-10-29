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

	bUsePerTeamStats = false;
	PerTeamValidStatTypesDataMap.Add(
		NAME_None,
		{
			{
				TEXT("DamageDealt:Enemy"),
				TEXT("DamageDealt:Friendly"),
				TEXT("DamageTaken:Total"),
				TEXT("DamageTaken:Enemy"),
				TEXT("DamageTaken:Friendly"),
				TEXT("DamageBlocked:Total"),
				TEXT("DamageEvaded:Total"),
				TEXT("Frags:Total"),
				TEXT("Deaths:Total"),
				TEXT("Teamkills:Total"),
				TEXT("Incaps:Self"),
				TEXT("Incaps:ToTeam"),
				TEXT("Incaps:ToEnemy"),
				TEXT("Revives:Total")
			}
		}
	);
}

//~ Begin Replication
void AIDPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, TeamIdentity);
	DOREPLIFETIME(ThisClass, StatsDataArray);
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
	ToIDPlayerState->OverrideStatsDataArray(StatsDataArray);
}

void AIDPlayerState::SwapProperties(AIDPlayerState* WithIDPlayerState)
{
	Swap(TeamIdentity, WithIDPlayerState->TeamIdentity);
	OnSetTeamIdentity();
	WithIDPlayerState->OnSetTeamIdentity();

	Swap(StatsDataArray, WithIDPlayerState->StatsDataArray);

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
	if (GetPawn())
	{
		TrySetLastRelevantCharacterClassFromPawn(GetPawn());
	}
	else
	{
		LastRelevantCharacterClass = nullptr;
	}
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

		if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
		{
			IDWidgetSubsystem->OnPlayerInfoChanged.Broadcast(this);
		}
	} // Don't set to nullptr - intentional bevahior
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
const FPlayerValidStatTypesData& AIDPlayerState::GetValidStatTypesData(const FName& ForOptionalSpecificTeam) const
{
	if (bUsePerTeamStats)
	{
		if (const FPlayerValidStatTypesData* SampleValidStatTypes = PerTeamValidStatTypesDataMap.Find(ForOptionalSpecificTeam.IsNone() ? GetTeamName() : ForOptionalSpecificTeam))
		{
			return *SampleValidStatTypes;
		}
	}
	return const_cast<TMap<FName, FPlayerValidStatTypesData>&>(PerTeamValidStatTypesDataMap).FindOrAdd(NAME_None);
}

/*const FPlayerStatInfo& AIDPlayerState::GetStatInfo(const FName& InStatType, const FName& ForOptionalSpecificTeam) const
{
	return (const_cast<AIDPlayerState*>(this))->GetOrAddStatInfo(InStatType, ForOptionalSpecificTeam);
}*/

const TArray<FPlayerStatInfo>& AIDPlayerState::GetStatInfoArray(const FName& ForOptionalSpecificTeam) const
{
	FPlayerPerTeamStatsData& SampleData = (const_cast<AIDPlayerState*>(this))->GetOrAddStatsData(ForOptionalSpecificTeam);
	return SampleData.StatsArray;
}

FPlayerPerTeamStatsData& AIDPlayerState::GetOrAddStatsData(const FName& ForOptionalSpecificTeam)
{
	if (bUsePerTeamStats)
	{
		FName CheckTeamName = ForOptionalSpecificTeam;

		if (CheckTeamName.IsNone())
		{
			CheckTeamName = GetTeamName();
		}
		for (FPlayerPerTeamStatsData& SampleStatsData : StatsDataArray)
		{
			if (SampleStatsData.TeamName == CheckTeamName)
			{
				return SampleStatsData;
			}
		}
		return StatsDataArray.Add_GetRef({ CheckTeamName, TArray<FPlayerStatInfo>() });
	}
	else
	{
		if (StatsDataArray.IsEmpty())
		{
			return StatsDataArray[0];
		}
		else
		{
			return StatsDataArray.Add_GetRef({ NAME_None, TArray<FPlayerStatInfo>() });
		}
	}
}

FPlayerStatInfo& AIDPlayerState::GetOrAddStatInfo(const FName& InStatType, const FName& ForOptionalSpecificTeam)
{
	FPlayerPerTeamStatsData& RelevantStatsData = GetOrAddStatsData(ForOptionalSpecificTeam);
	for (FPlayerStatInfo& SampleStatInfo : RelevantStatsData.StatsArray)
	{
		if (SampleStatInfo.Type == InStatType)
		{
			return SampleStatInfo;
		}
	}
	return RelevantStatsData.StatsArray.Add_GetRef({InStatType, 0.0f});
}

void AIDPlayerState::OverrideStatsDataArray(const TArray<FPlayerPerTeamStatsData>& InStatsDataArray)
{
	StatsDataArray = InStatsDataArray;
	ForceNetUpdate();
}

void AIDPlayerState::AddStatValue(const FName& InStatType, const float InValue, const FName& ForOptionalSpecificTeam)
{
	FPlayerStatInfo& StatInfo = GetOrAddStatInfo(InStatType, ForOptionalSpecificTeam);
	StatInfo.Value += InValue;

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerStatsChanged.Broadcast(this);
	}
}

AIDPlayerState* AIDPlayerState::GetPlayerWithMostStat(TArray<AIDPlayerState*> InPlayerStateArray, const FName& InStatType, FPlayerStatInfo& OutStatInfo)
{
	AIDPlayerState* OutPlayerState = nullptr;
	OutStatInfo = { NAME_None, -100000.0f };

	for (AIDPlayerState* SamplePlayerState : InPlayerStateArray)
	{
		FPlayerStatInfo& SampleStatInfo = SamplePlayerState->GetOrAddStatInfo(InStatType);

		if (SampleStatInfo.Value > OutStatInfo.Value)
		{
			OutPlayerState = SamplePlayerState;
			OutStatInfo = SampleStatInfo;
		}
	}
	return OutPlayerState;
}

void AIDPlayerState::OnRep_StatsDataArray()
{
	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerStatsChanged.Broadcast(this);
	}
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
