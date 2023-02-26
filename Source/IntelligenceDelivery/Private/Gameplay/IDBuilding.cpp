// Scientific Ways

#include "Gameplay/IDBuilding.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AI/IDAIController_Building.h"
#include "Gameplay/AbilitySystem/IDASC_Building.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Building.h"

#include "Animation/IDAnimInstance_Building.h"

#include "Interfaces/CharacterInterface.h"

AIDBuilding::AIDBuilding()
{
	PrimaryActorTick.bCanEverTick = true;

	AIControllerClass = AIDAIController_Building::StaticClass();

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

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

	AbilitySystemComponent = CreateDefaultSubobject<UIDASC_Building>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

//~ Begin Initialize
void AIDBuilding::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	
}

void AIDBuilding::BeginPlay() // AActor
{
	Super::BeginPlay();
	
	
}
//~ End Initialize

//~ Begin Tick
void AIDBuilding::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);

	
}
//~ End Tick

//~ Begin Controller
void AIDBuilding::PossessedBy(AController* InController) // APawn
{
	Super::PossessedBy(InController);

	AIDAIController* NewController = Cast<AIDAIController>(InController);

	check(NewController && ControllerBehaviorTree);

	if (ControllerBehaviorTree)
	{
		NewController->RunBehaviorTree(ControllerBehaviorTree);
	}
	AbilitySystemComponent->InitAbilityActorInfo(NewController, this);
}
//~ End Controller

//~ Begin AbilitySystem
UAbilitySystemComponent* AIDBuilding::GetAbilitySystemComponent() const // IAbilitySystemInterface
{
	return AbilitySystemComponent;
}

float AIDBuilding::TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) // AActor
{
	check(HasAuthority());

	float AdjustedDamage = Super::TakeDamage(InDamageAmount, InDamageEvent, InEventInstigator, InDamageCauser);

	AbilitySystemComponent->TakeDamage(AdjustedDamage, InDamageEvent.DamageTypeClass, InEventInstigator, InDamageCauser);

	return AdjustedDamage;
}
//~ End AbilitySystem

//~ Begin Animation
UIDAnimInstance_Building* AIDBuilding::GetBuildingAnimInstance() const
{
	return GetMeshComponent() ? Cast<UIDAnimInstance_Building>(GetMeshComponent()->GetAnimInstance()) : nullptr;
}
//~ End Animation

//~ Begin Team
const FTeamIdentity& AIDBuilding::GetTeamIdentity() const // ITeamInterface
{
	if (TScriptInterface<ITeamInterface> OwnerTeamInterface = GetInstigator())
	{
		return OwnerTeamInterface->GetTeamIdentity();
	}
	else
	{
		return FDefaultTeamIdentity::None;
	}
}

const bool AIDBuilding::IsEnemy(AController* InController) const // ITeamInterface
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
//~ End Team
