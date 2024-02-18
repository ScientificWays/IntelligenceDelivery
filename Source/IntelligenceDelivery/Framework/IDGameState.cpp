// Scientific Ways

#include "Framework/IDGameState.h"

#include "Assets/Inventory/ItemDataAsset.h"
#include "Assets/Inventory/FirearmDataAsset.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDPlayerController.h"
#include "Framework/IDLevelScriptActor.h"
#include "Framework/FrameworkFunctionLibrary.h"
#include "Framework/IDPhysicsCollisionHandler.h"

#include "Gameplay/IDDamageType_Explosion.h"
#include "Gameplay/Characters/PlayerCharacter.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

#include "Widgets/IDWidgetSubsystem.h"
#include "Widgets/IDGameViewportClient.h"

const FTeamBasedVisibilityActorData FTeamBasedVisibilityActorData::Invalid = FTeamBasedVisibilityActorData();

AIDGameState::AIDGameState()
{
	PrimaryActorTick.bCanEverTick = false;

	ServerWorldTimeSecondsUpdateFrequency = 10.0f;

	ShootImpactDecalLifeSpan = 30.0f;

	//PhysicsImpactLightThreshold = 200.0f;
	PhysicsImpactMediumThreshold = 1000.0f;
	PhysicsImpactHeavyThreshold = 2000.0f;

	FriendlyFireDamageMultiplier = 0.5f;
	bIgnoreDamageFromFriendlyBots = true;
	HighDamageBoneSet = { TEXT("neck_01"), TEXT("head") };
	HighDamageBoneMultiplier = 2.5f;
	LowDamageBoneSet = { TEXT("upperarm_l"), TEXT("lowerarm_l"), TEXT("hand_l"), TEXT("upperarm_r"), TEXT("lowerarm_r"), TEXT("hand_r") };
	LowDamageBoneMultiplier = 0.5f;

	CurrentPhase = FDefaultPhases::None;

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
				TEXT("DamageBlocked:Enemy"),
				TEXT("DamageEvaded:Enemy"),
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

//~ Begin Initialize
void AIDGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin Game
	DOREPLIFETIME(ThisClass, bGameEnded);
//~ End Game

//~ Begin Sequencer
	DOREPLIFETIME(ThisClass, ReplicatedSequenceData);
//~ End Sequencer

//~ Begin Phases
	DOREPLIFETIME(ThisClass, CurrentPhase);
//~ End Phases
	
//~ Begin PopUp
	DOREPLIFETIME(ThisClass, PopUpInfo);
//~ End PopUp
	
//~ Begin GhostMode
	DOREPLIFETIME(ThisClass, bGhostModeLocked);
//~ End GhostMode
}

void AIDGameState::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	if (UIDPhysicsCollisionHandler* IDPhysicsCollisionHandler = Cast<UIDPhysicsCollisionHandler>(World->PhysicsCollisionHandler))
	{
		IDPhysicsCollisionHandler->SetIDGameState(this);
	}
}
//~ End Initialize

//~ Begin Travel
bool AIDGameState::BP_ShouldRememberTravelTeamUniqueSlotClassOverrideData_Implementation(const FName& InTeamName, const FUniqueSlot& InUniqueSlot, int32 InSlotIndex) const // AIDGameState_Base
{
	check(!InUniqueSlot.PlayerState || !InUniqueSlot.PlayerState->IsABot());
	return InUniqueSlot.PlayerState != nullptr;
}
//~ End Travel

//~ Begin Game
void AIDGameState::HandleBeginPlay() // AGameStateBase
{
	Super::HandleBeginPlay(); // World notify BeginPlay and MatchStarted

	BP_PostBeginPlay();
	OnGameStartedDelegate.Broadcast();
}

void AIDGameState::BeginPlay() // AActor
{
	Super::BeginPlay();

	
}

void AIDGameState::HandleEndGame()
{
	//check(HasAuthority());

	bGameEnded = true;

	BP_OnGameEnded();
	OnGameEndedDelegate.Broadcast();
}

bool AIDGameState::HasMatchStarted() const
{
	return Super::HasMatchStarted();
}

bool AIDGameState::HasMatchEnded() const
{
	return bGameEnded;
}

void AIDGameState::OnRep_ReplicatedHasBegunPlay() // AGameStateBase
{
	Super::OnRep_ReplicatedHasBegunPlay();

	if (!HasAuthority())
	{
		if (bReplicatedHasBegunPlay)
		{
			BP_PostBeginPlay();
			OnGameStartedDelegate.Broadcast();
		}
	}
}

void AIDGameState::OnRep_ReplicatedWorldTimeSecondsDouble() // AGameStateBase
{
	if (ServerWorldTimeSecondsUpdateFrequency > 1.0f)
	{
		if (UWorld* World = GetWorld())
		{
			ServerWorldTimeSecondsDelta = ReplicatedWorldTimeSecondsDouble - World->GetTimeSeconds();
		}
	}
	else
	{
		Super::OnRep_ReplicatedWorldTimeSecondsDouble();
	}
}

void AIDGameState::OnRep_GameEnded()
{
	if (!HasAuthority())
	{
		if (bGameEnded)
		{
			HandleEndGame();
		}
	}
}
//~ End Game

//~ Begin Players
void AIDGameState::AddLocalPlayerController(AIDPlayerController* InPlayerController)
{
	LocalPlayerControllerArray.AddUnique(InPlayerController);
	UpdateTeamBasedVisibilityActors();
}

void AIDGameState::AddPlayerState(APlayerState* InPlayerState) // AGameStateBase
{
	Super::AddPlayerState(InPlayerState);

	
}

void AIDGameState::RemovePlayerState(APlayerState* InPlayerState) // AGameStateBase
{
	Super::RemovePlayerState(InPlayerState);

	
}
//~ End Players

//~ Begin Teams
void AIDGameState::GetTeamCharacterArray(const TSet<FName>& InTeamSet, TArray<AIDCharacter_Base*>& OutCharacterArray) const
{
	OutCharacterArray.Empty();

	for (TActorIterator<AIDCharacter_Base> SampleCharacter(GetWorld()); SampleCharacter; ++SampleCharacter)
	{
		const FTeamIdentity& SampleTeamIdentity = SampleCharacter->GetTeamIdentity();

		if (!InTeamSet.Contains(SampleTeamIdentity.TeamName))
		{
			continue;
		}
		OutCharacterArray.Add(*SampleCharacter);
	}
}

void AIDGameState::GetTeamPlayerCharacterArray(const FName& InTeamName, TArray<APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly, const bool bSkipIncapped, const bool bOnlyIncapped) const
{
	OutPlayerCharacterArray.Empty();

	for (TActorIterator<APlayerCharacter> SamplePlayerCharacter(GetWorld()); SamplePlayerCharacter; ++SamplePlayerCharacter)
	{
		const FTeamIdentity& SampleTeamIdentity = SamplePlayerCharacter->GetTeamIdentity();

		if (SampleTeamIdentity.TeamName != InTeamName)
		{
			continue;
		}
		if (bHumansOnly && SamplePlayerCharacter->IsBotControlled())
		{
			continue;
		}
		if (bSkipIncapped && SamplePlayerCharacter->IsIncapped())
		{
			continue;
		}
		if (bOnlyIncapped && !SamplePlayerCharacter->IsIncapped())
		{
			continue;
		}
		OutPlayerCharacterArray.Add(*SamplePlayerCharacter);
	}
}

void AIDGameState::GetTeamUniqueSlotPlayerCharacterArray(const FName& InTeamName, TArray<APlayerCharacter*>& OutPlayerCharacterArray, const bool bHumansOnly) const
{
	OutPlayerCharacterArray.Empty();

	const FTeamData& TeamData = GetTeamData(InTeamName);

	for (const FUniqueSlot& SampleUniqueSlot : TeamData.UniqueSlotArray)
	{
		if (!SampleUniqueSlot.PlayerCharacter)
		{
			continue;
		}
		if (bHumansOnly && SampleUniqueSlot.PlayerCharacter->IsBotControlled())
		{
			continue;
		}
		OutPlayerCharacterArray.Add(SampleUniqueSlot.PlayerCharacter);
	}
}

void AIDGameState::GetTeamPlayerControllerArray(const FName& InTeamName, TArray<AIDPlayerController*>& OutPlayerControllerArray) const
{
	UE_LOG(LogServer, Verbose, TEXT("AIDGameState::GetTeamPlayerControllerArray() %i"), InTeamName);
	OutPlayerControllerArray.Empty();

	for (TActorIterator<AIDPlayerController> SamplePlayerController(GetWorld()); SamplePlayerController; ++SamplePlayerController)
	{
		const FTeamIdentity& SampleTeamIdentity = SamplePlayerController->GetTeamIdentity();

		if (SampleTeamIdentity.TeamName == InTeamName)
		{
			OutPlayerControllerArray.Add(*SamplePlayerController);
		}
	}
}

APlayerCharacter* AIDGameState::GetPlayerCharacterFromRandomTeamUniqueSlot(const FName& InTeamName, const bool bHumansOnly) const
{
	const TArray<FUniqueSlot>& UniqueSlotArray = GetTeamData(InTeamName).UniqueSlotArray;

	TArray<APlayerCharacter*> FilteredCharacters;

	for (const FUniqueSlot& SampleUniqueSlot : UniqueSlotArray)
	{
		if (bHumansOnly && !SampleUniqueSlot.PlayerState)
		{
			continue;
		}
		FilteredCharacters.Add(SampleUniqueSlot.PlayerCharacter);
	}
	return FilteredCharacters.Num() > 0 ? TArray_Random(FilteredCharacters) : nullptr;
}

bool AIDGameState::BP_GetTeamBasedOcclusionOutline_Implementation(const FTeamIdentity& InObserverTeamIdentity, const FTeamIdentity& InTargetTeamIdentity, int32& OutOutlineID) const
{
	if (InObserverTeamIdentity.TeamName == InTargetTeamIdentity.TeamName)
	{
		OutOutlineID = 1;
		return true;
	}
	else if (InObserverTeamIdentity.TeamName == FDefaultTeamNames::Spectators)
	{
		OutOutlineID = 1;
		return true;
	}
	else
	{
		OutOutlineID = 2;
		return false;
	}
}

TSubclassOf<APlayerCharacter> AIDGameState::BP_GetNewTeamUniqueSlotFallbackClass_Implementation(const FName& InTeamName, int32 InUniqueSlotIndex) const
{
	if (const FTeamUniqueSlotClassOverrideData* ClassOverrideDataPtr = TeamUniqueSlotClassOverrideDataMap.Find(InTeamName))
	{
		TArray<TSubclassOf<APlayerCharacter>> ClassArray;
		ClassOverrideDataPtr->IndexClassMap.GenerateValueArray(ClassArray);

		if (!ClassArray.IsEmpty())
		{
			return ClassArray[InUniqueSlotIndex % ClassArray.Num()];
		}
	}
	return nullptr;
}
//~ End Teams

//~ Begin Teams | Visibility
const FTeamBasedVisibilityActorData& AIDGameState::GetTeamBasedVisibilityActorData(AActor* InActor) const
{
	int32 DataIndex = TeamBasedVisibilityActorDataArray.Find(FTeamBasedVisibilityActorData(InActor));

	if (TeamBasedVisibilityActorDataArray.IsValidIndex(DataIndex))
	{
		return TeamBasedVisibilityActorDataArray[DataIndex];
	}
	return FTeamBasedVisibilityActorData::Invalid;
}
	
void AIDGameState::RegisterTeamBasedVisibilityActor(AActor* InActor, const bool bOnlyVisibleFor, const TArray<FName>& InFilterTeams)
{
	TeamBasedVisibilityActorDataArray.AddUnique({ InActor, bOnlyVisibleFor, InFilterTeams });
	UpdateTeamBasedVisibilityActors(InActor);
}
	
void AIDGameState::UnRegisterTeamBasedVisibilityActor(AActor* InActor)
{
	if (TeamBasedVisibilityActorDataArray.RemoveSingleSwap(FTeamBasedVisibilityActorData(InActor)))
	{
		UFrameworkFunctionLibrary::TryUpdateActorHiddenInGameSource(InActor, TEXT("TeamBasedVisibility"), false);
	}
}
	
void AIDGameState::UpdateTeamBasedVisibilityActors(AActor* InSpecificActor)
{
	if (LocalPlayerControllerArray.IsEmpty())
	{
		return;
	}
	if (InSpecificActor)
	{
		int32 DataIndex = TeamBasedVisibilityActorDataArray.Find(FTeamBasedVisibilityActorData(InSpecificActor));

		if (TeamBasedVisibilityActorDataArray.IsValidIndex(DataIndex))
		{
			UpdateTeamBasedVisibilityActor(TeamBasedVisibilityActorDataArray[DataIndex]);
		}
	}
	else
	{
		TeamBasedVisibilityActorDataArray.RemoveSwap(FTeamBasedVisibilityActorData(nullptr));

		for (const FTeamBasedVisibilityActorData& SampleActorData : TeamBasedVisibilityActorDataArray)
		{
			UpdateTeamBasedVisibilityActor(SampleActorData);
		}
	}
}

void AIDGameState::UpdateTeamBasedVisibilityActor(const FTeamBasedVisibilityActorData& InData)
{
	if (LocalPlayerControllerArray.IsEmpty())
	{
		return;
	}
	FName LocalTeamName = LocalPlayerControllerArray[0]->GetTeamName();
	const bool bHideActor = InData.bOnlyVisibleFor != InData.FilterTeams.Contains(LocalTeamName);

	UFrameworkFunctionLibrary::TryUpdateActorHiddenInGameSource(InData.Actor, TEXT("TeamBasedVisibility"), bHideActor);
}
//~ End Teams | Visibility

//~ Begin Damage
float AIDGameState::BP_GetTeamDamageMul_Implementation(const FName& InSourceTeam, const FName& InTargetTeam) const
{
	return InSourceTeam == InTargetTeam ? FriendlyFireDamageMultiplier : 1.0f;
}

float AIDGameState::BP_GetBoneDamageMul_Implementation(const FName& InTargetBoneName) const
{
	if (HighDamageBoneSet.Contains(InTargetBoneName))
	{
		return HighDamageBoneMultiplier;
	}
	else if (LowDamageBoneSet.Contains(InTargetBoneName))
	{
		return LowDamageBoneMultiplier;
	}
	return 1.0f;
}

float AIDGameState::BP_AdjustIncomingDamage_Implementation(APawn* InPawn, float InDamage, const FReceiveDamageData& InReceiveShoveData) const
{
	return InDamage;
}

float AIDGameState::BP_PreAdjustFallDamage_Implementation(AIDCharacter_Base* InCharacter, float InDamage, float InFallVelocty, const FHitResult& InHitResult) const
{
	return InDamage;
}

void AIDGameState::OnCharacterBlockedDamage(AIDCharacter_Base* InTargetCharacter, AIDCharacter_Base* InInstigatorCharacter, float InDamage)
{
	check(HasAuthority() && InTargetCharacter);

	if (AIDPlayerState* TargetPlayerState = InTargetCharacter->GetPlayerState<AIDPlayerState>())
	{
		TargetPlayerState->AddStatValue(FName(TEXT("DamageBlocked:Total")), InDamage);

		if (TargetPlayerState->IsHostile(InInstigatorCharacter))
		{
			TargetPlayerState->AddStatValue(FName(TEXT("DamageBlocked:Enemy")), InDamage);
		}
	}
}

void AIDGameState::OnCharacterEvadedDamage(AIDCharacter_Base* InTargetCharacter, AIDCharacter_Base* InInstigatorCharacter, float InDamage)
{
	check(HasAuthority() && InTargetCharacter);

	if (AIDPlayerState* TargetPlayerState = InTargetCharacter->GetPlayerState<AIDPlayerState>())
	{
		TargetPlayerState->AddStatValue(FName(TEXT("DamageEvaded:Total")), InDamage);

		if (TargetPlayerState->IsHostile(InInstigatorCharacter))
		{
			TargetPlayerState->AddStatValue(FName(TEXT("DamageEvaded:Enemy")), InDamage);
		}
	}
}

void AIDGameState::OnCharacterTookDamage(AIDCharacter_Base* InTargetCharacter, AIDCharacter_Base* InInstigatorCharacter, float InDamage)
{
	check(HasAuthority() && InTargetCharacter);

	AIDPlayerState* TargetPlayerState = InTargetCharacter->GetPlayerState<AIDPlayerState>();

	if (TargetPlayerState)
	{
		TargetPlayerState->AddStatValue(FName(TEXT("DamageTaken:Total")), InDamage);
	}
	if (InInstigatorCharacter)
	{
		if (AIDPlayerState* InstigatorPlayerState = Cast<AIDPlayerState>(InInstigatorCharacter->GetPlayerState()))
		{
			if (InTargetCharacter == InInstigatorCharacter)
			{
				InstigatorPlayerState->AddStatValue(TEXT("DamageTaken:Self"), InDamage);
			}
			else
			{
				if (TargetPlayerState)
				{
					const FName& TakenDamageType = InTargetCharacter->GetTeamName() == InInstigatorCharacter->GetTeamName()
						? TEXT("DamageTaken:Friendly") : TEXT("DamageTaken:Enemy");
					TargetPlayerState->AddStatValue(TakenDamageType, InDamage);
				}
				const FName& CharacterDamageType = FName(TEXT("DamageDealt:") + InTargetCharacter->GetCharacterType().ToString());
				InstigatorPlayerState->AddStatValue(CharacterDamageType, InDamage);

				const FName& DealtDamageType = InTargetCharacter->GetTeamName() == InInstigatorCharacter->GetTeamName()
					? TEXT("DamageDealt:Friendly") : TEXT("DamageDealt:Enemy");
				InstigatorPlayerState->AddStatValue(DealtDamageType, InDamage);
			}
		}
	}
}
//~ End Damage

//~ Begin Shove
float AIDGameState::BP_AdjustIncomingStumbleDuration_Implementation(APawn* InPawn, float InDuration, const FReceiveShoveData& InData) const
{
	return InDuration;
}
//~ End Shove

//~ Begin Death
void AIDGameState::HandlePawnDied(APawn* InPawn)
{
	check(HasAuthority());

	if (InPawn == nullptr)
	{
		return;
	}
	AController* DiedController = InPawn->GetController();
	AController* InstigatorController = InPawn->LastHitBy;

	TSubclassOf<UDamageType> LastHitByDamageType = nullptr;
	UIDASC_Base* DiedPawnASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(InPawn);

	if (DiedPawnASC)
	{
		LastHitByDamageType = DiedPawnASC->GetLastHitByDamageType();
	}
	AIDPlayerState* DiedPlayerState = DiedController ? Cast<AIDPlayerState>(DiedController->PlayerState) : nullptr;
	AIDPlayerState* InstigatorPlayerState = InstigatorController ? Cast<AIDPlayerState>(InstigatorController->PlayerState) : nullptr;

	if (DiedPlayerState)
	{
		DiedPlayerState->AddStatValue(FName(TEXT("Deaths:Total")), 1.0f);
	}
	if (InstigatorPlayerState)
	{
		//TScriptInterface<IPawnInterface> DiedPawnInterface = InPawn;
		//FText DiedPawnDisplayName = DiedPawnInterface ? DiedPawnInterface->GetPawnDisplayName() : FText::FromString(TEXT("Unknown"));
		TScriptInterface<ITeamInterface> DiedTeamInterface = InPawn;
		//FName DiedPawnTeam = DiedTeamInterface ? DiedTeamInterface->GetTeamName() : FName(TEXT("Other"));

		/*const FText& KillType = DiedTeamInterface && DiedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? FText::FromString(TEXT("Teamkills"))
			: FText::FromString(TEXT("Frags"));*/

		const FString& KillType = DiedTeamInterface && DiedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? TEXT("Teamkills:Total")
			: TEXT("Frags:Total");

		//InstigatorPlayerState->AddStatValue(FName(FString::Printf(TEXT("%s (%s)"), *DiedPawnDisplayName.ToString(), *KillType.ToString())), 1.0f);
		InstigatorPlayerState->AddStatValue(FName(KillType), 1.0f);
	}
	if (BP_ShouldNotifyPawnDied(InPawn))
	{
		NetMulticast_OnPawnDied(InPawn->GetClass(), LastHitByDamageType, DiedPlayerState, InstigatorController ? InstigatorController->GetPawn() : nullptr);
	}
}

bool AIDGameState::BP_ShouldNotifyPawnDied_Implementation(APawn* InPawn) const
{
	return InPawn && InPawn->GetClass()->ImplementsInterface(UPawnInterface::StaticClass());
}

void AIDGameState::NetMulticast_OnPawnDied_Implementation(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn)
{
	BP_OnPawnDied(InDiedPawnClass, InLastHitByDamageType, InDiedPlayerState, InInstigatorPawn);
	OnPawnDiedDelegate.Broadcast(InDiedPawnClass, InLastHitByDamageType, InDiedPlayerState, InInstigatorPawn);
}
//~ End Death

//~ Begin Spectating
AActor* AIDGameState::BP_GetNextSpectatingViewTargetFor_Implementation(AIDPlayerController* InPlayerController, int32 InSwitchDirection)
{
	return InPlayerController->GetNextSpectatingPlayerPawn(InSwitchDirection);
}

void AIDGameState::BP_GetSpectatingViewTargetBlendParams_Implementation(AIDPlayerController* InPlayerController, AActor* InViewTarget, FViewTargetTransitionParams& OutParams)
{
	OutParams = FViewTargetTransitionParams();

	if (InPlayerController != InViewTarget)
	{
		OutParams.BlendTime = 0.25f;
	}
}
//~ End Spectating

//~ Begin Incap
void AIDGameState::HandlePlayerCharacterIncapped(APlayerCharacter* InPlayerCharacter)
{
	check(HasAuthority());

	if (InPlayerCharacter == nullptr)
	{
		return;
	}
	AController* InstigatorController = InPlayerCharacter->LastHitBy;

	TSubclassOf<UDamageType> LastHitByDamageType = nullptr;
	UIDASC_Character* IncappedCharacterASC = InPlayerCharacter->GetCharacterASC();

	if (IncappedCharacterASC)
	{
		LastHitByDamageType = IncappedCharacterASC->GetLastHitByDamageType();
	}
	AIDPlayerState* IncappedPlayerState = InPlayerCharacter->GetPlayerState<AIDPlayerState>();
	AIDPlayerState* InstigatorPlayerState = InstigatorController ? Cast<AIDPlayerState>(InstigatorController->PlayerState) : nullptr;

	if (IncappedPlayerState)
	{
		IncappedPlayerState->AddStatValue(FName(TEXT("Incaps:Self")), 1.0f);
	}
	if (InstigatorPlayerState)
	{
		//FText IncappedPawnDisplayName = InPlayerCharacter->GetPawnDisplayName();

		TScriptInterface<ITeamInterface> IncappedTeamInterface = InPlayerCharacter;

		/*const FText& IncapType = IncappedTeamInterface && IncappedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? FText::FromString(TEXT("Team incaps"))
			: FText::FromString(TEXT("Enemy incaps"));*/

		const FString& IncapType = IncappedTeamInterface && IncappedTeamInterface->GetTeamName() == InstigatorPlayerState->GetTeamName()
			? TEXT("Incaps:ToTeam")
			: TEXT("Incaps:ToEnemy");

		//InstigatorPlayerState->AddStatValue(FName(FString::Printf(TEXT("%s (%s)"), *IncappedPawnDisplayName.ToString(), *IncapType.ToString())), 1.0f);
		InstigatorPlayerState->AddStatValue(FName(*IncapType), 1.0f);
	}
	if (BP_ShouldNotifyPlayerCharacterIncapped(InPlayerCharacter))
	{
		NetMulticast_OnPlayerCharacterIncapped(InPlayerCharacter, LastHitByDamageType, InstigatorController ? InstigatorController->GetPawn() : nullptr);
	}
}

bool AIDGameState::BP_ShouldNotifyPlayerCharacterIncapped_Implementation(APlayerCharacter* InPlayerCharacter) const
{
	return InPlayerCharacter != nullptr;
}

void AIDGameState::NetMulticast_OnPlayerCharacterIncapped_Implementation(APlayerCharacter* InPlayerCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn)
{
	BP_OnPlayerCharacterIncapped(InPlayerCharacter, InLastHitByDamageType, InInstigatorPawn);
	OnPlayerCharacterIncappedDelegate.Broadcast(InPlayerCharacter, InLastHitByDamageType, InInstigatorPawn);
}

void AIDGameState::HandlePlayerCharacterRevived(APlayerCharacter* InRevivedCharacter, APlayerCharacter* InRevivingCharacter)
{
	check(HasAuthority());

	if (InRevivedCharacter == nullptr)
	{
		return;
	}
	if (AIDPlayerState* RevivingPlayerState = InRevivingCharacter ? InRevivingCharacter->GetPlayerState<AIDPlayerState>() : nullptr)
	{
		RevivingPlayerState->AddStatValue(FName(TEXT("Revives:Total")), 1.0f);
	}
	if (BP_ShouldNotifyPlayerCharacterRevived(InRevivedCharacter))
	{
		NetMulticast_OnPlayerCharacterRevived(InRevivedCharacter, InRevivingCharacter);
	}
}

bool AIDGameState::BP_ShouldNotifyPlayerCharacterRevived_Implementation(APlayerCharacter* InPlayerCharacter) const
{
	return InPlayerCharacter != nullptr;
}

void AIDGameState::NetMulticast_OnPlayerCharacterRevived_Implementation(APlayerCharacter* InRevivedCharacter, APlayerCharacter* InRevivingCharacter)
{
	BP_OnPlayerCharacterRevived(InRevivedCharacter, InRevivingCharacter);
	OnPlayerCharacterRevivedDelegate.Broadcast(InRevivedCharacter, InRevivingCharacter);
}

float AIDGameState::BP_GetPlayerCharacterReviveSpeedMul_Implementation(const APlayerCharacter* InRevivingCharacter, const APlayerCharacter* InRevivedCharacter) const
{
	return 1.0f;
}
//~ End Incap

//~ Begin Impact
void AIDGameState::Local_CreateBulletTracerFX(const UFirearmDataAsset* InFirearmAsset, const FVector& InStart, const FVector& InEnd)
{
	check(!IsNetMode(ENetMode::NM_DedicatedServer));

	const FVector& TracerVector = InEnd - InStart;
	const FRotator& TracerRotation = TracerVector.Rotation();

	if (UNiagaraSystem* TracerFX = InFirearmAsset->BulletData.TracerFX)
	{
		UNiagaraComponent* TracerFXComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), TracerFX, InStart, TracerRotation);
		TracerFXComponent->SetFloatParameter(TEXT("Scale"), InFirearmAsset->BulletData.TracerFXScale);
		TracerFXComponent->SetFloatParameter(TEXT("Length"), TracerVector.Size());
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("AIDGameState::Local_CreateBulletTracerFX() Invalid TracerFX!"));
	}
}

void AIDGameState::Local_CreateBulletImpactFX(const UFirearmDataAsset* InFirearmAsset, const FHitResult& InHitResult)
{
	check(!IsNetMode(ENetMode::NM_DedicatedServer));

	FVector DecalSize = FVector::OneVector * InFirearmAsset->BulletData.ImpactFXScale;
	DecalSize.X = 5.0f;

	UMaterialInterface* DecalMaterial = nullptr;
	UNiagaraSystem* ImpactFX = nullptr;
	BP_GetShootTracerImpactDecalMaterialAndFX(InHitResult, InFirearmAsset, DecalMaterial, ImpactFX);

	UPrimitiveComponent* AttachComponent = InHitResult.GetComponent();

	FVector ImpactLocation = InHitResult.ImpactPoint;
	FRotator ImpactRotation = (ImpactLocation - InHitResult.TraceStart).Rotation();
	//FRotator ImpactRotation = FRotator(FQuat::Slerp(InHitResult.Normal.ToOrientationQuat(), FQuat(InTracerRotation).Inverse(), 0.9f));

	if (DecalMaterial)
	{
		UDecalComponent* ImpactDecalComponent = NewObject<UDecalComponent>(AttachComponent ? AttachComponent->GetOwner() : GetWorld()->GetWorldSettings());
		ImpactDecalComponent->bAllowAnyoneToDestroyMe = true;
		ImpactDecalComponent->SetDecalMaterial(DecalMaterial);
		ImpactDecalComponent->DecalSize = DecalSize;
		ImpactDecalComponent->SetUsingAbsoluteScale(true);
		ImpactDecalComponent->SetFadeScreenSize(0.005f);
		ImpactDecalComponent->SetFadeOut(ShootImpactDecalLifeSpan * 0.5f, ShootImpactDecalLifeSpan * 0.5f, false);
		ImpactDecalComponent->SetSortOrder(5);
		ImpactDecalComponent->RegisterComponent();

		if (AttachComponent)
		{
			ImpactDecalComponent->AttachToComponent(AttachComponent, FAttachmentTransformRules(EAttachmentRule::KeepRelative, true));
		}
		ImpactDecalComponent->SetWorldLocationAndRotation(ImpactLocation, ImpactRotation);
		//DrawDebugBox(GetWorld(), InLocation, InDecalSize, InRotation.Quaternion(), FColor::Red, false, ShootImpactDecalLifeSpan, SDPG_World, 1.0f);
	}
	if (ImpactFX)
	{
		UNiagaraComponent* ImpactFXComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactFX, ImpactLocation, ImpactRotation);
	}
}

void AIDGameState::Local_CreatePhysicsImpactFX(const FVector& InImpactLocation, const FRotator& InImpactRotation, EPhysicalSurface InSurface, float InImpactVelocity)
{
	UWorld* World = GetWorld();
	check(World);

	int32 ImpactStrength = INDEX_NONE;
	float ImpactVolumeMultiplier = 1.0f;

	if (InImpactVelocity > PhysicsImpactHeavyThreshold)
	{
		ImpactStrength = 2;
	}
	else if (InImpactVelocity > PhysicsImpactMediumThreshold)
	{
		ImpactStrength = 1;
	}
	else
	{
		ImpactStrength = 0;
		ImpactVolumeMultiplier = InImpactVelocity / PhysicsImpactMediumThreshold;
	}
	UNiagaraSystem* ImpactParticles = nullptr;
	USoundBase* ImpactSound = nullptr;
	BP_GetPhysicsImpactFX(InSurface, ImpactStrength, ImpactParticles, ImpactSound);

	if (ImpactParticles)
	{
		UNiagaraComponent* ParticlesComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactParticles, InImpactLocation, InImpactRotation);
	}
	if (ImpactSound)
	{
		if (FAudioDeviceHandle AudioDevice = World->GetAudioDevice())
		{
			TArray<FAudioParameter> ParameterArray = {{"Strength", ImpactStrength}};
			AudioDevice->PlaySoundAtLocation(ImpactSound, World, ImpactVolumeMultiplier, 1.0f, 0.0f, InImpactLocation, InImpactRotation, nullptr, nullptr, &ParameterArray, nullptr);
		}
	}
}
//~ End Impact

//~ Begin Flashlight
bool AIDGameState::BP_CanCharacterActivateFlashlight_Implementation(const AIDCharacter_Base* InCharacter) const
{
	return true;
}

bool AIDGameState::BP_CanCharacterDeactivateFlashlight_Implementation(const AIDCharacter_Base* InCharacter) const
{
	return true;
}
//~ End Flashlight

//~ Begin FX
void AIDGameState::NetMulticast_CreateWorldFX_Implementation(const FVector& InLocation, UNiagaraSystem* InNiagaraFX)
{
	if (!IsNetMode(ENetMode::NM_DedicatedServer))
	{
		UNiagaraComponent* NiagaraFXComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, InNiagaraFX, InLocation, FRotator::ZeroRotator);
	}
}
//~ End FX

//~ Begin Explosion
//~ End Explosion

//~ Begin Flash
void AIDGameState::CreateFlashImpactOnly(const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration)
{
	check(HasAuthority());

	const float RadiusSquared = InRadius * InRadius;

	TArray<AActor*> AffectedActorArray;
	UKismetSystemLibrary::SphereOverlapActors(this, InLocation, InRadius, TArray<TEnumAsByte<EObjectTypeQuery>>(), ACharacter::StaticClass(), {}, AffectedActorArray);

	for (AActor* SampleAffectedActor : AffectedActorArray)
	{
		if (AIDCharacter_Base* SampleAffectedCharacter = Cast<AIDCharacter_Base>(SampleAffectedActor))
		{
			const float DistanceSquared = (SampleAffectedActor->GetActorLocation() - InLocation).SizeSquared();
			const float DurationFalloff = 1.0f - DistanceSquared / RadiusSquared;

			const float FinalDuration = InFlashMaxDuration * DurationFalloff;
			SampleAffectedCharacter->ApplyFlash(FinalDuration);
		}
	}
}
//~ End Flash

//~ Begin Sequencer
void AIDGameState::SetupAndPlayReplicatedSequence(ULevelSequencePlayer* InSequencePlayer, const TArray<FName>& InTeamFilterArray)
{
	check(HasAuthority() && InSequencePlayer);

	ClearReplicatedSequenceData();

	ReplicatedSequenceData = { InSequencePlayer, InTeamFilterArray, GetServerWorldTimeSeconds() };

	ReplicatedSequenceData.SequencePlayer->OnStop.AddDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
	ReplicatedSequenceData.SequencePlayer->OnFinished.AddDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
	
	UpdateReplicatedSequenceState();
}

void AIDGameState::UpdateReplicatedSequenceState()
{
	if (ReplicatedSequenceData.SequencePlayer == nullptr)
	{
		return;
	}
	if (!ReplicatedSequenceData.TeamFilterArray.IsEmpty())
	{
		for (AIDPlayerController* LocalPlayerContoller : LocalPlayerControllerArray)
		{
			if (!ReplicatedSequenceData.TeamFilterArray.Contains(LocalPlayerContoller->GetTeamName()))
			{
				ReplicatedSequenceData.SequencePlayer->Stop();
				return;
			}
		}
	}
	float StartTime = GetServerWorldTimeSeconds() - ReplicatedSequenceData.StartWorldTime; // Delay of local state update
	if (StartTime < 0.5f)
	{
		StartTime = 0.0f;
	}
	StartTime *= ReplicatedSequenceData.SequencePlayer->GetPlayRate(); // Sequence time already passed
	StartTime += (float)ReplicatedSequenceData.SequencePlayer->GetCurrentTime().AsSeconds(); // Consider start offset

	ReplicatedSequenceData.SequencePlayer->Play();
	ReplicatedSequenceData.SequencePlayer->SetPlaybackPosition(FMovieSceneSequencePlaybackParams(StartTime, EUpdatePositionMethod::Jump));
}

void AIDGameState::ClearReplicatedSequenceData()
{
	check(HasAuthority());

	if (ReplicatedSequenceData.SequencePlayer)
	{
		ReplicatedSequenceData.SequencePlayer->OnStop.RemoveDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
		ReplicatedSequenceData.SequencePlayer->OnFinished.RemoveDynamic(this, &AIDGameState::ClearReplicatedSequenceData);
		ReplicatedSequenceData.SequencePlayer->Stop();
	}
	ReplicatedSequenceData = FReplicatedSequenceData();
}

void AIDGameState::OnRep_ReplicatedSequenceData(const FReplicatedSequenceData& InOldReplicatedSequenceData)
{
	if (InOldReplicatedSequenceData.SequencePlayer)
	{
		InOldReplicatedSequenceData.SequencePlayer->Stop();
	}
	UpdateReplicatedSequenceState();
}
//~ End Sequencer

//~ Begin Footsteps
void AIDGameState::OnCharacterStep(AIDCharacter_Base* InCharacter, const FName& InSocketName)
{
	bool bTryPlayDefaultStepSound = false;
	BP_OnCharacterStep(InCharacter, InSocketName, bTryPlayDefaultStepSound);

	if (bTryPlayDefaultStepSound)
	{
		UCharacterMovementComponent* CharacterMovementComponent = InCharacter->GetCharacterMovement();
		TryPlayDefaultCharacterStepSound(InCharacter, InSocketName, FMath::Min(CharacterMovementComponent->Velocity.Size() / 800.0f, 1.0f));
	}
}

void AIDGameState::BP_OnCharacterStep_Implementation(AIDCharacter_Base* InCharacter, const FName& InSocketName, bool& bOutTryPlayDefaultStepSound)
{
	bOutTryPlayDefaultStepSound = true;
}

void AIDGameState::TryPlayDefaultCharacterStepSound(AIDCharacter_Base* InCharacter, const FName& InSocketName, float InStepStrength)
{
	UWorld* World = GetWorld();
	check(World);

	USkeletalMeshComponent* CharacterMesh = InCharacter->GetThirdPersonMesh();
	FVector StepLocation = CharacterMesh->GetSocketLocation(InSocketName);
	FRotator StepRotation = CharacterMesh->GetSocketRotation(InSocketName);

	UCapsuleComponent* CharacterCapsuleComponent = InCharacter->GetCapsuleComponent();
	StepLocation.Z = CharacterCapsuleComponent->GetComponentLocation().Z - InCharacter->GetDefaultHalfHeight();

	const FName& CharacterCollisionProfileName = CharacterCapsuleComponent->GetCollisionProfileName();

	FHitResult TraceHitResult;
	if (UKismetSystemLibrary::LineTraceSingleByProfile(this, StepLocation + FVector(0.0f, 0.0f, 16.0f), StepLocation - FVector(0.0f, 0.0f, 16.0f), CharacterCollisionProfileName, false, TArray<AActor*>(), EDrawDebugTrace::None, TraceHitResult, true))
	{
		EPhysicalSurface StepSurface = UGameplayStatics::GetSurfaceType(TraceHitResult);

		if (USoundBase* StepSound = BP_GetSurfaceStepSound(StepSurface))
		{
			//UGameplayStatics::PlaySoundAtLocation(this, StepSound, StepLocation, InCharacter->GetActorRotation(), InVolumeMultiplier);

			if (FAudioDeviceHandle AudioDevice = World->GetAudioDevice())
			{
				//float StepVolume = FMath::Max(InStepStrength * 0.5f, 0.1f);

				//UE_LOG(LogServer, Log, TEXT("StepVolume %f"), StepVolume);

				TArray<FAudioParameter> ParameterArray = { {"Strength", InStepStrength} };
				AudioDevice->PlaySoundAtLocation(StepSound, World, 1.0f, 1.0f, 0.0f, StepLocation, StepRotation, nullptr, nullptr, &ParameterArray, nullptr);
			}
			float AIMaxHearingRange = 2000.0f;
			UAISense_Hearing::ReportNoiseEvent(this, StepLocation, InStepStrength, InCharacter, AIMaxHearingRange);
		}
	}
}
//~ End Footsteps

//~ Begin Interact
bool AIDGameState::BP_CanCharacterPickUpItem_Implementation(const AIDCharacter_Base* InCharacter, const AIDItem* InItem) const
{
	return true;
}

bool AIDGameState::BP_CanCharacterUseSupplyBag_Implementation(const AIDCharacter_Base* InCharacter, const AIDSupplyBag* InSupplyBag) const
{
	return true;
}

float AIDGameState::BP_AdjustInteractDuration_Implementation(const TScriptInterface<IInteractInterface>& InSourceInteractInterface, const TScriptInterface<IInteractInterface>& InTargetInteractInterface, float InDuration) const
{
	return InDuration;
}

float AIDGameState::BP_GetInteractMaxDistance_Implementation(const TScriptInterface<IInteractInterface>& InSourceInteractInterface) const
{
	return 250.0f;
}
//~ End Interact

//~ Begin Items
float AIDGameState::BP_GetItemQualityOverrideForPawn_Implementation(const APawn* InPawn, const UItemDataAsset* InItemAsset) const
{
	return InItemAsset->DefaultQuality;
}
//~ End Items

//~ Begin Vehicles
bool AIDGameState::BP_CanCharacterEnterVehicle_Implementation(const AIDCharacter_Base* InCharacter, const AIDVehicle* InVehicle) const
{
	return true;
}

bool AIDGameState::BP_CanCharacterLeaveVehicle_Implementation(const AIDCharacter_Base* InCharacter, const AIDVehicle* InVehicle) const
{
	return true;
}
//~ End Vehicles

//~ Begin Phases
void AIDGameState::SetCurrentPhase(const FName& InNewPhase)
{
	check(HasAuthority());

	if (!GetWorld() || GetWorld()->bIsTearingDown)
	{
		return;
	}
	FName OldPhase = CurrentPhase;
	CurrentPhase = InNewPhase;

	if (HasAuthority())
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
		check(IDGameMode);

		IDGameMode->BP_OnPhaseEnded(OldPhase);
		IDGameMode->BP_OnPhaseStarted(CurrentPhase);

		if (AIDLevelScriptActor* IDLevelScriptActor = IDGameMode->GetIDLevelScriptActor())
		{
			IDLevelScriptActor->BP_OnPhaseEnded(OldPhase);
			IDLevelScriptActor->BP_OnPhaseStarted(CurrentPhase);
		}
	}
	OnRep_CurrentPhase(OldPhase);
}

void AIDGameState::OnRep_CurrentPhase(const FName& InOldPhase)
{
	BP_OnPhaseEnded(InOldPhase);
	BP_OnPhaseStarted(CurrentPhase);
	OnPhaseChangedDelegate.Broadcast(InOldPhase, CurrentPhase);
}
//~ End Phases

//~ Begin Widgets
//~ End Widgets

//~ Begin PopUp
void AIDGameState::OnRep_PopUpInfo()
{
	OnPopUpInfoChanged.Broadcast();
}
//~ End PopUp

//~ Begin GhostMode
void AIDGameState::SetGhostModeLocked(bool bInLocked)
{
	bGhostModeLocked = bInLocked;
}
//~ End GhostMode

//~ Begin Effects
void AIDGameState::SetAllCharactersFreeze(const bool bInFreeze)
{
	check(ClassData.FreezeEffectClass);

	for (TActorIterator<AIDCharacter_Base> SampleCharacter(GetWorld()); SampleCharacter; ++SampleCharacter)
	{
		if (bInFreeze)
		{
			SampleCharacter->GetCharacterASC()->TryApplyGameplayEffectByClass(ClassData.FreezeEffectClass);
		}
		else
		{
			SampleCharacter->GetCharacterASC()->TryRemoveGameplayEffectByClass(ClassData.FreezeEffectClass, 1);
		}
	}
}

void AIDGameState::SetAllCharactersInvulnerable(const bool bInInvulnerable)
{
	for (TActorIterator<AIDCharacter_Base> SampleCharacter(GetWorld()); SampleCharacter; ++SampleCharacter)
	{
		if (bInInvulnerable)
		{
			SampleCharacter->GetCharacterASC()->TryApplyGameplayEffectByClass(IDGameInstance->InvulnerableEffectClass);
		}
		else
		{
			SampleCharacter->GetCharacterASC()->TryRemoveGameplayEffectByClass(IDGameInstance->InvulnerableEffectClass, 1);
		}
	}
}
//~ End Effects

//~ Begin Mapping
bool AIDGameState::BP_CanCharacterUseButton_Implementation(const AIDCharacter_Base* InCharacter, const AMeshButton* InButton) const
{
	return true;
}

bool AIDGameState::BP_CanCharacterUseMovableMesh_Implementation(const AIDCharacter_Base* InCharacter, const AMeshMovable_Base* InMovableMesh) const
{
	return true;
}

bool AIDGameState::BP_CanCharacterEnterLadder_Implementation(const AIDCharacter_Base* InCharacter, const ALadder_Spline* InLadder) const
{
	return true;
}

bool AIDGameState::BP_CanCharacterLeaveLadder_Implementation(const AIDCharacter_Base* InCharacter, const ALadder_Spline* InLadder) const
{
	return true;
}
//~ End Mapping

//~ Begin Stats
const FPlayerValidStatTypesData& AIDGameState::GetValidStatTypesData(const FName& InTeamName) const
{
	if (bUsePerTeamStats && !InTeamName.IsNone())
	{
		if (const FPlayerValidStatTypesData* SampleValidStatTypes = PerTeamValidStatTypesDataMap.Find(InTeamName))
		{
			return *SampleValidStatTypes;
		}
	}
	return const_cast<TMap<FName, FPlayerValidStatTypesData>&>(PerTeamValidStatTypesDataMap).FindOrAdd(NAME_None);
}

bool AIDGameState::IsValidStatForTeam(const FName& InStatType, const FName& InTeamName) const
{
	return GetValidStatTypesData(InTeamName).ValidStatsArray.Contains(InStatType);
}
//~ End Stats
