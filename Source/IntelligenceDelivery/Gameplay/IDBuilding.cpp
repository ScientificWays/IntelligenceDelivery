// Scientific Ways

#include "Gameplay/IDBuilding.h"

#include "AI/IDAIController_Building.h"

#include "Framework/IDGameState.h"

#include "Gameplay/GameplayFunctionLibrary.h"

#include "GAS/IDASC_Building.h"
#include "GAS/IDAttributeSet_Building.h"

#include "Animation/IDAnimInstance_Building.h"

AIDBuilding::AIDBuilding()
{
	PrimaryActorTick.bCanEverTick = true;

	AIControllerClass = AIDAIController_Building::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Movable;

	BoundsComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoundsComponent"));
	BoundsComponent->SetBoxExtent({ 32.0f, 32.0f, 32.0f });
	BoundsComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	BoundsComponent->CanCharacterStepUpOn = ECB_Yes;
	BoundsComponent->SetShouldUpdatePhysicsVolume(true);
	BoundsComponent->SetCanEverAffectNavigation(false);
	BoundsComponent->bDynamicObstacle = true;
	BoundsComponent->SetupAttachment(RootComponent);

	MeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->AlwaysLoadOnClient = true;
	MeshComponent->AlwaysLoadOnServer = true;
	MeshComponent->bOwnerNoSee = false;
	MeshComponent->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPose;
	MeshComponent->bCastDynamicShadow = true;
	MeshComponent->bAffectDynamicIndirectLighting = true;
	MeshComponent->PrimaryComponentTick.TickGroup = TG_PrePhysics;
	MeshComponent->SetCollisionProfileName(TEXT("CharacterMesh"));
	MeshComponent->SetGenerateOverlapEvents(false);
	MeshComponent->SetCanEverAffectNavigation(false);
	MeshComponent->SetupAttachment(RootComponent);

	BuildingASC = CreateDefaultSubobject<UIDASC_Building>(TEXT("BuildingASC"));
	BuildingASC->SetIsReplicated(true);
	BuildingASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	DefaultTeamIdentity = FDefaultTeamNames::Neutrals;

	BuildingDisplayName = FText::GetEmpty();
}

//~ Begin Editor
#if WITH_EDITOR
void AIDBuilding::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, DefaultTeamIdentity))
		{
			DefaultTeamIdentity.UniqueSlotIndex = INDEX_NONE;
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Replication
void AIDBuilding::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	
}
//~ End Replication

//~ Begin Initialize
void AIDBuilding::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}

void AIDBuilding::BeginPlay() // AActor
{
	Super::BeginPlay();

	BuildingASC->InitAbilityActorInfo(GetOwner() ? GetOwner() : this, this);
}

void AIDBuilding::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	Super::EndPlay(InReason);

	
}
//~ End Initialize

//~ Begin Tick
void AIDBuilding::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);

	
}
//~ End Tick

//~ Begin Controller
void AIDBuilding::PossessedBy(AController* InController) // APawn
{
	Super::PossessedBy(InController);
	check(InController == Controller);

	BuildingASC->InitAbilityActorInfo(GetOwner() ? GetOwner() : this, this);

	if (AAIController* AIController = Cast<AAIController>(InController))
	{
		AIController->RunBehaviorTree(GetDefaultBehaviorTree());
	}
}
//~ End Controller

//~ Begin AI
void AIDBuilding::GetOwnerStateSet(TSet<FName>& OutStateSet) const
{
	if (AIDAIController* OwnerController = GetController<AIDAIController>())
	{
		OutStateSet = OwnerController->GetStateSet();
	}
}

void AIDBuilding::NotifyAIStateStart(const FName& InStateName, const bool bInControllerChanged) // IPawnInterface
{
	BP_OnAIStateStart(InStateName, bInControllerChanged);
}

void AIDBuilding::NotifyAIStateEnd(const FName& InStateName, const bool bInControllerChanged) // IPawnInterface
{
	BP_OnAIStateEnd(InStateName, bInControllerChanged);
}
//~ End AI

//~ Begin AbilitySystem
UAbilitySystemComponent* AIDBuilding::GetAbilitySystemComponent() const // IAbilitySystemInterface
{
	return BuildingASC;
}
//~ End AbilitySystem

//~ Begin GameplayTags
void AIDBuilding::GetOwnedGameplayTags(FGameplayTagContainer& OutTagContainer) const // IGameplayTagAssetInterface
{
	check(BuildingASC);
	return BuildingASC->GetOwnedGameplayTags(OutTagContainer);
}
//~ End GameplayTags

//~ Begin Health
float AIDBuilding::TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) // AActor
{
	check(HasAuthority());

	FHitResult HitResult;
	FVector Direction;
	InDamageEvent.GetBestHitInfo(this, InEventInstigator, HitResult, Direction);

	float AdjustedDamage = Super::TakeDamage(InDamageAmount, InDamageEvent, InEventInstigator, InDamageCauser);
	AdjustedDamage = BuildingASC->ReceiveDamage(AdjustedDamage, { Direction, HitResult, InDamageEvent.DamageTypeClass, InEventInstigator, InDamageCauser });

	return AdjustedDamage;
}

void AIDBuilding::OnHealthChanged(float InOldHealth, float InNewHealth)
{
	if (HasAuthority())
	{
		if (InNewHealth == 0.0f)
		{
			OnZeroHealth();
		}
	}
}

void AIDBuilding::OnMaxHealthChanged(float InMaxHealth)
{
	
}

void AIDBuilding::OnZeroHealth()
{
	Kill();
}
//~ End Health

//~ Begin Death
void AIDBuilding::Kill() // IPawnInterface
{
	check(HasAuthority());

	BuildingASC->DestroyActiveState();

	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		IDGameState->HandlePawnDied(this);
	}
	BuildingASC->OnDiedDelegate.Broadcast();
	Destroy(true);
}
//~ End Death

//~ Begin Animation
UIDAnimInstance_Building* AIDBuilding::GetBuildingAnimInstance() const
{
	return GetMeshComponent() ? Cast<UIDAnimInstance_Building>(GetMeshComponent()->GetAnimInstance()) : nullptr;
}
//~ End Animation

//~ Begin Team
const FTeamIdentity& AIDBuilding::GetTeamIdentity() const // ITeamInterface
{
	if (this != GetInstigator())
	{
		if (TScriptInterface<ITeamInterface> InstigatorTeamInterface = GetInstigator())
		{
			return InstigatorTeamInterface->GetTeamIdentity();
		}
	}
	return DefaultTeamIdentity;
}

void AIDBuilding::SetTeamIdentity(const FTeamIdentity& InTeamIdentity) // ITeamInderface
{
	if (this != GetInstigator())
	{
		if (TScriptInterface<ITeamInterface> InstigatorTeamInterface = GetInstigator())
		{
			InstigatorTeamInterface->SetTeamIdentity(InTeamIdentity);
		}
	}
	else
	{
		DefaultTeamIdentity = InTeamIdentity;
	}
}
//~ End Team
