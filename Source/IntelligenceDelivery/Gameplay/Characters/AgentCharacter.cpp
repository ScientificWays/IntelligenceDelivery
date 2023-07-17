// Scientific Ways

#include "Gameplay/Characters/AgentCharacter.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "GAS/IDASC_Character.h"

AAgentCharacter::AAgentCharacter()
{
	DefaultCapsuleCollisionProfile = TEXT("PawnA");
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	CharacterType = TEXT("Agent");
	DefaultTeamIdentity = FTeamIdentity(FDefaultTeams::Agents);

	CharacterASC->bInventoryBased = true;
	CharacterASC->bDelayedInventoryInitialize = false;
	CharacterASC->InventoryType = EInventoryType::DeliveryStatic;
	CharacterASC->InventorySlotNum = 5;

	AverageHealthThreshold = 40.0f;
	LowHealthThreshold = 20.0f;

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
		CharacterASC->AddInputAbility(EIDAbilityInputID::Sprint, ScooterAbilityClass);
	}
}
//~ End Initialize

//~ Begin Interact
bool AAgentCharacter::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (Super::TryReceiveInteractFrom(InSourceInteractInterface, OutInteractDuration))
	{
		return true;
	}
	if (AAgentCharacter* AcceptorAgentCharacter = Cast<AAgentCharacter>(InSourceInteractInterface.GetObject()))
	{
		if (IsBotControlled() && AcceptorAgentCharacter->CanTakeIntelligenceFromAgent(this))
		{
			OutInteractDuration = 1.0f;
			return true;
		}
	}
	return false;
}

bool AAgentCharacter::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (Super::TryFinishReceiveInteract(bWasCancelled))
	{
		return true;
	}
	if (AAgentCharacter* AcceptorAgentCharacter = Cast<AAgentCharacter>(ReplicatedInteractData.SourceActor))
	{
		if (!bWasCancelled && IsBotControlled() && AcceptorAgentCharacter->TryTakeIntelligenceFromAgent(this))
		{
			return true;
		}
	}
	return false;
}
//~ End Interact

//~ Begin Health
void AAgentCharacter::UpdateHealthBasedState() // AIDCharacter_Base
{
	if (!IDGameState)
	{
		return;
	}
	float CurrentHealth = CharacterASC->GetHealth();

	if (CurrentHealth == 0.0f || IsIncapped())
	{
		HealthStateColor = FLinearColor(0.5f, 0.0f, 0.0f, 1.0f);
		return;
	}
	TSubclassOf<UGameplayEffect> NewHealthBasedEffectClass = nullptr;

	if (CurrentHealth < AverageHealthThreshold)
	{
		if (CurrentHealth < LowHealthThreshold)
		{
			HealthStateColor = FLinearColor::Red;
			NewHealthBasedEffectClass = LowHealthThresholdEffectClass;
		}
		else
		{
			HealthStateColor = FLinearColor::Yellow;
			NewHealthBasedEffectClass = AverageHealthThresholdEffectClass;
		}
	}
	else
	{
		HealthStateColor = FLinearColor::Green;
		NewHealthBasedEffectClass = NormalHealthThresholdEffectClass;
	}
	if (NewHealthBasedEffectClass != CurrentHealthBasedEffectClass)
	{
		if (CurrentHealthBasedGameplayEffectHandle.IsValid())
		{
			CharacterASC->RemoveActiveGameplayEffect(CurrentHealthBasedGameplayEffectHandle);
		}
		if (NewHealthBasedEffectClass)
		{
			FGameplayEffectSpecHandle NewHealthBasedEffectHandle = CharacterASC->MakeOutgoingSpec(NewHealthBasedEffectClass, 1.0f, CharacterASC->MakeEffectContext());
			CurrentHealthBasedGameplayEffectHandle = CharacterASC->ApplyGameplayEffectSpecToSelf(*NewHealthBasedEffectHandle.Data);

			CurrentHealthBasedEffectClass = NewHealthBasedEffectClass;
		}
	}
}
//~ End Health

//~ Begin Intelligence
bool AAgentCharacter::CanTakeIntelligenceFromAgent(AAgentCharacter* InAgentCharacter) const
{
	return IsEqualTeam(InAgentCharacter)
		&& !CharacterASC->HasItem(FDefaultItemNames::Intelligence)
		&& InAgentCharacter->GetCharacterASC()->HasItem(FDefaultItemNames::Intelligence);
}

bool AAgentCharacter::TryTakeIntelligenceFromAgent(class AAgentCharacter* InAgentCharacter)
{
	if (CanTakeIntelligenceFromAgent(InAgentCharacter) && CharacterASC->TryGiveItem(FInventoryItem(FDefaultItemNames::Intelligence)))
	{
		InAgentCharacter->GetCharacterASC()->RemoveItem(FDefaultItemNames::Intelligence);
		return true;
	}
	return false;
}
//~ End Intelligence
