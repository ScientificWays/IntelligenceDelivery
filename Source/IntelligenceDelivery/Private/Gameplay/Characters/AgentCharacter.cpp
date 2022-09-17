// Scientific Ways

#include "Gameplay/Characters/AgentCharacter.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Interfaces/ControllerInterface.h"

#include "NavModifierVolume.h"

AAgentCharacter::AAgentCharacter()
{
	DefaultCapsuleCollisionProfile = TEXT("PawnA");
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	struct FItemMeshData
	{
		USkeletalMeshComponent*& Mesh;

		FName MeshName;
	};

	/*NavModifierVolume = CreateDefaultSubobject<ANavModifierVolume>(TEXT("NavModifierVolume"));
	NavModifierVolume->SetupAttachment(RootComponent, TEXT("NavModifierVolume"));*/

	AverageSpeedHealthThreshold = 40.0f;

	SlowSpeedHealthThreshold = 20.0f;

	IncapMaxNum = 3;

	CharacterType = TEXT("Agent");
}

//~ Begin Initialize
void AAgentCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
}

void AAgentCharacter::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	
}

void AAgentCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		AbilitySystemComponent->InitInventoryData(5);

		AbilitySystemComponent->AddInputAbility(EIDAbilityInputID::Sprint, ScooterAbilityClass);
	}
}
//~ End Initialize

//~ Begin AbilitySystem
void AAgentCharacter::UpdateHealthBasedState()
{
	if (!IDGameState)
	{
		return;
	}
	const UIDAttributeSet_Character* AttributeSet = AbilitySystemComponent->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	float CurrentHealth = AttributeSet->GetHealth();

	if (CurrentHealth == 0.0f || bIncapped)
	{
		HealthStateColor = FLinearColor(0.5f, 0.0f, 0.0f, 0.5f);

		return;
	}
	float NewMoveSpeedMul = 1.0f;

	//UCharacterMovementComponent* MovementComponent = GetCharacterMovement();

	if (CurrentHealth < AverageSpeedHealthThreshold)
	{
		if (CurrentHealth < SlowSpeedHealthThreshold)
		{
			HealthStateColor = FLinearColor::Red;

			NewMoveSpeedMul = 0.25f;
		}
		else
		{
			HealthStateColor = FLinearColor::Yellow;

			NewMoveSpeedMul = 0.5f;
		}
	}
	else
	{
		HealthStateColor = FLinearColor::Green;

		NewMoveSpeedMul = 1.0f;
	}
	if (HasAuthority() && NewMoveSpeedMul != AttributeSet->GetMoveSpeedMul())
	{
		AbilitySystemComponent->SetNumericAttributeBase(AttributeSet->GetMoveSpeedMulAttribute(), NewMoveSpeedMul);
	}
}
//~ End AbilitySystem
