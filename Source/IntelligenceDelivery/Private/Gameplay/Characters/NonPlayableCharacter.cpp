// Scientific Ways

#include "Gameplay/Characters/NonPlayableCharacter.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"

#include "Gameplay/AI/IDAIController_NPC.h"
#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"

#include "Animation/IDAnimInstance_ThirdPerson.h"

ANonPlayableCharacter::ANonPlayableCharacter(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UIDCMC_Base>(ACharacter::CharacterMovementComponentName))
{
	if (IsNetMode(ENetMode::NM_Client))
	{
		PrimaryActorTick.bCanEverTick = false;
	}
	else
	{
		PrimaryActorTick.bCanEverTick = true;
	}
	AIControllerClass = AIDAIController_NPC::StaticClass();

	MovementComponent = Cast<UIDCMC_Base>(GetCharacterMovement());

	GetCapsuleComponent()->InitCapsuleSize(30.0f, 90.0f);

	MouseInputScale = 1.0f;

	bInitialized = false;

	ItemMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ItemMesh"));
	ItemMesh->bCastDynamicShadow = false;
	ItemMesh->CastShadow = false;
	ItemMesh->SetupAttachment(RootComponent);

	NavigationInvokerComponent = CreateDefaultSubobject<UNavigationInvokerComponent>(TEXT("NavigationInvokerComponent"));
	NavigationInvokerComponent->SetGenerationRadii(3000.0f, 5000.0f);

	AbilitySystemComponent = CreateDefaultSubobject<UIDASC_Character>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);

	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

//~ Begin Initialize
void ANonPlayableCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	//~ Begin Initialize
	DOREPLIFETIME(ANonPlayableCharacter, NPCType);
	//~ End Initialize

	//~ Begin Controller
	//DOREPLIFETIME(ANonPlayableCharacter, ReplicatedControlPitch);
	//DOREPLIFETIME(ANonPlayableCharacter, ReplicatedControlYaw);
	//~ End Controller
}

void ANonPlayableCharacter::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}

void ANonPlayableCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();

	ItemMesh->AttachToComponent(GetMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("GripPoint"));

	IDGameState = GetWorld()->GetGameState<AIDGameState>();

	if (HasAuthority())
	{
		IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
	}
	if (!NPCType.IsNone())
	{
		InitializeAs(NPCType);
	}
	// Test only
	else if (HasAuthority())
	{
		InitializeAs(FName(TEXT("Soldier")));
	}
}

void ANonPlayableCharacter::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);

	//ReplicatedControlPitch = GetControlRotation().Pitch;

	//ReplicatedControlYaw = GetControlRotation().Yaw;
}

void ANonPlayableCharacter::InitializeAs(const FName& InType)
{
	if (bInitialized)
	{
		return;
	}
	NPCType = InType;

	const UDataTable* TypeDataTable = IDGameState->GetClassData().NPCTypeDataTable;

	check(TypeDataTable);

	NPCTypeData = TypeDataTable->FindRow<FNPCTypeData>(InType, FString());

	check(NPCTypeData);

	TeamIdentity = { NPCTypeData->DefaultTeamName, INDEX_NONE };

	GetCapsuleComponent()->SetCollisionProfileName(TeamIdentity.TeamName == FDefaultTeams::Agent ? TEXT("AgentPawn") : TEXT("InterceptorPawn"));

	GetMesh()->SetSkeletalMesh(NPCTypeData->ThirdPersonSkeletalMesh);

	InitAnimationData();

	if (HasAuthority())
	{
		AbilitySystemComponent->InitAbilityActorInfo(GetController(), this);

		FGameplayEffectSpecHandle StartupEffectHandle = AbilitySystemComponent->MakeOutgoingSpec(NPCTypeData->SpawnEffectClass, 1.0f, AbilitySystemComponent->MakeEffectContext());

		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*StartupEffectHandle.Data.Get());

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::UseSecondary, { IDGameState->GetClassData().ShoveAbilityClass });

		AbilitySystemComponent->SetInputAbilities(EIDAbilityInputID::Reload, { IDGameState->GetClassData().ReloadAbilityClass });

		if (NPCTypeData->ItemArray.Num() > 0)
		{
			UGameplayFunctionLibrary::InitInventoryFromArray(AbilitySystemComponent, NPCTypeData->ItemArray);
		}
		if (AIDAIController* AIController = GetController<AIDAIController>())
		{
			AIController->UpdateAIDisabled();
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 20.0f, FColor::Red, FString::Printf(TEXT("%s bad AI controller!"), *GetName()));
		}
	}
	bInitialized = true;
}

void ANonPlayableCharacter::OnRep_NPCType()
{
	if (IDGameState)
	{
		InitializeAs(NPCType);
	}
}
//~ End Initalize

//~ Begin Input
void ANonPlayableCharacter::SetupPlayerInputComponent(UInputComponent* InInputComponent)
{
	check(InInputComponent);

	AbilitySystemComponent->BindAbilityActivationToInputComponent(InInputComponent, FGameplayAbilityInputBinds(FString("UsePrimary"), FString("UseSecondary"), FTopLevelAssetPath("IDAbilityInputID")));
}
//~ End Input

//~ Begin Info
bool ANonPlayableCharacter::IsFullHealth() const // ICharacterInterface
{
	const UIDAttributeSet_Character* AttributeSet = AbilitySystemComponent->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	return AttributeSet->GetHealth() == AttributeSet->GetMaxHealth();
}

bool ANonPlayableCharacter::IsZeroHealth() const // ICharacterInterface
{
	const UIDAttributeSet_Character* AttributeSet = AbilitySystemComponent->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	return AttributeSet->GetHealth() == 0.0f;
}
//~ End Info

//~ Begin Team
const bool ANonPlayableCharacter::IsEnemy(AController* InController) const // ITeamInterface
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

//~ Begin ICharacterInterface Interface
void ANonPlayableCharacter::OnDie()
{
	check(HasAuthority());

	AbilitySystemComponent->CancelAllAbilities();

	AbilitySystemComponent->RemoveActiveEffects(FGameplayEffectQuery());

	AbilitySystemComponent->RemoveAllItems(true);

	IDGameMode->HandleNPCDie(this);

	AController* DiedController = GetController();

	IDGameState->OnCharacterDie(DiedController, this, LastHitBy ? LastHitBy->GetPawn<ACharacter>() : nullptr);
	
	OnDieDelegate.Broadcast();

	Destroy();
}
//~ End ICharacterInterface Interface

//~ Begin AbilitySystem
float ANonPlayableCharacter::TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) // AActor
{
	check(HasAuthority());

	float AdjustedDamage = Super::TakeDamage(InDamageAmount, InDamageEvent, InEventInstigator, InDamageCauser);

	IDGameState->OnCharacterReceivedDamage(GetController(), this, Cast<ACharacter>(InDamageCauser), AdjustedDamage);

	FGameplayEffectContextHandle DamageEffectContext = AbilitySystemComponent->MakeEffectContext();

	DamageEffectContext.AddSourceObject(this);

	DamageEffectContext.AddInstigator(InEventInstigator, InDamageCauser);

	FGameplayEffectSpecHandle DamageEffectHandle = AbilitySystemComponent->MakeOutgoingSpec(IDGameState->GetClassData().DamageEffectClass, 1.0f, DamageEffectContext);

	DamageEffectHandle.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(FName("Data.Damage")), -AdjustedDamage);

	FActiveGameplayEffectHandle ActiveEffectHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*DamageEffectHandle.Data.Get());

	return AdjustedDamage;
}

void ANonPlayableCharacter::OnHealthChanged(float InNewHealth)
{
	if (InNewHealth == 0.0f)
	{
		if (HasAuthority())
		{
			OnDie();
		}
	}
}
//~ End AbilitySystem

//~ Begin Animations
void ANonPlayableCharacter::InitAnimationData()
{
	check(NPCTypeData);

	if (!NPCTypeData->bInventoryBased)
	{
		GetMesh()->SetAnimInstanceClass(NPCTypeData->ThirdPersonAnimClass);

		UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = GetThirdPersonAnimInstance();

		check(ThirdPersonAnimInstance);

		ThirdPersonAnimInstance->SetStaticAnimationData(NPCTypeData->ThirdPersonStaticAnimationData);
	}
}
//~ End Animations
