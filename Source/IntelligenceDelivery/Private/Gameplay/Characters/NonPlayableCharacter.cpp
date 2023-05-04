// Scientific Ways

#include "Gameplay/Characters/NonPlayableCharacter.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"

#include "Gameplay/AI/IDAIController_NPC.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"

#include "Animation/IDAnimInstance_ThirdPerson.h"

ANonPlayableCharacter::ANonPlayableCharacter(const FObjectInitializer& InObjectInitializer)
{
	/*if (IsNetMode(ENetMode::NM_Client))
	{
		PrimaryActorTick.bCanEverTick = false;
	}
	else
	{
		PrimaryActorTick.bCanEverTick = true;
	}*/
	AIControllerClass = AIDAIController_NPC::StaticClass();

	CharacterType = TEXT("NPC");

	NavigationInvokerComponent->SetGenerationRadii(3000.0f, 5000.0f);

	bInitialized = false;

	ItemMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ItemMeshComponent"));
	ItemMeshComponent->bCastDynamicShadow = false;
	ItemMeshComponent->CastShadow = false;
	ItemMeshComponent->SetupAttachment(RootComponent);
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

	ItemMeshComponent->AttachToComponent(GetMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), TEXT("GripPoint"));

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

	CharacterBotName = NPCType.ToString();

	const UDataTable* TypeDataTable = IDGameState->GetClassData().NPCTypeDataTable;

	check(TypeDataTable);

	NPCTypeData = TypeDataTable->FindRow<FNPCTypeData>(InType, FString());

	check(NPCTypeData);

	TeamIdentity = { NPCTypeData->DefaultTeamName, INDEX_NONE };

	GetCapsuleComponent()->SetCollisionProfileName(TeamIdentity.TeamName == FDefaultTeams::Agent ? TEXT("PawnA") : TEXT("PawnB"));

	GetMesh()->SetSkeletalMesh(NPCTypeData->ThirdPersonSkeletalMesh);

	InitNPCAnimationData();

	if (HasAuthority())
	{
		CharacterASC->InitAbilityActorInfo(GetController(), this);

		FGameplayEffectSpecHandle StartupEffectHandle = CharacterASC->MakeOutgoingSpec(NPCTypeData->SpawnEffectClass, 1.0f, CharacterASC->MakeEffectContext());

		CharacterASC->ApplyGameplayEffectSpecToSelf(*StartupEffectHandle.Data.Get());

		CharacterASC->SetInputAbilities(EIDAbilityInputID::UseSecondary, { IDGameState->GetClassData().ShoveAbilityClass });

		CharacterASC->SetInputAbilities(EIDAbilityInputID::Reload, { IDGameState->GetClassData().ReloadAbilityClass });

		if (NPCTypeData->ItemArray.Num() > 0)
		{
			UGameplayFunctionLibrary::InitInventoryFromArray(CharacterASC, NPCTypeData->ItemArray);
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

	CharacterASC->BindAbilityActivationToInputComponent(InInputComponent, FGameplayAbilityInputBinds(FString("UsePrimary"), FString("UseSecondary"), FTopLevelAssetPath(FName("/Script/IntelligenceDelivery"), FName("EIDAbilityInputID"))));
}
//~ End Input

//~ Begin Info
//~ End Info

//~ Begin Team
//~ End Team

//~ Begin Health
void ANonPlayableCharacter::OnDie() // AIDCharacter_Base
{
	check(HasAuthority() && IDGameMode);

	IDGameMode->HandleNPCDie(this);

	Super::OnDie();
}
//~ End Health

//~ Begin Animation
void ANonPlayableCharacter::InitNPCAnimationData()
{
	check(NPCTypeData);

	if (!NPCTypeData->bInventoryBased)
	{
		GetMesh()->SetAnimInstanceClass(NPCTypeData->ThirdPersonAnimClass);

		UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = GetThirdPersonAnimInstance();

		check(ThirdPersonAnimInstance);

		ThirdPersonAnimInstance->SetStaticAnimationData(NPCTypeData->ThirdPersonCharacterStaticAnimationData);
	}
}
//~ End Animation
