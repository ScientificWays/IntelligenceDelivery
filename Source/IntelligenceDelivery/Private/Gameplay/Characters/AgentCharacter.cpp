// Scientific Ways

#include "Gameplay/Characters/AgentCharacter.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

AAgentCharacter::AAgentCharacter()
{
	DefaultCapsuleCollisionProfile = TEXT("PawnA");
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	CharacterType = TEXT("Agent");

	AverageSpeedHealthThreshold = 40.0f;
	SlowSpeedHealthThreshold = 20.0f;

	IncapMaxNum = 3;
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
		CharacterASC->InitInventoryData(5);

		CharacterASC->AddInputAbility(EIDAbilityInputID::Sprint, ScooterAbilityClass);
	}
}
//~ End Initialize

//~ Begin Health
void AAgentCharacter::UpdateHealthBasedState() // AIDCharacter_Base
{
	if (!IDGameState)
	{
		return;
	}
	const UIDAttributeSet_Character* AttributeSet = CharacterASC->GetAttributeSet<UIDAttributeSet_Character>();

	check(AttributeSet);

	float CurrentHealth = AttributeSet->GetHealth();

	if (CurrentHealth == 0.0f || bIncapped)
	{
		HealthStateColor = FLinearColor(0.5f, 0.0f, 0.0f, 0.5f);

		return;
	}
	float NewMoveSpeedMul = 1.0f;

	//UCharacterMovementComponent* BaseCMC = GetCharacterMovement();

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
		CharacterASC->SetNumericAttributeBase(AttributeSet->GetMoveSpeedMulAttribute(), NewMoveSpeedMul);
	}
}
//~ End Health
