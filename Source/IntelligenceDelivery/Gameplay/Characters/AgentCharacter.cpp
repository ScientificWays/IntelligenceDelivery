// Scientific Ways

#include "Gameplay/Characters/AgentCharacter.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "GAS/IDASC_Character.h"

AAgentCharacter::AAgentCharacter()
{
	DefaultCapsuleCollisionProfile = TEXT("PawnA");
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	CharacterType = TEXT("Agent");
	DefaultTeamIdentity = FDefaultTeamNames::Agents;

	CharacterASC->SetDelayedInventoryInitialize(false);
	CharacterASC->SetInventoryType(EInventoryType::UniqueSlots);
	CharacterASC->SetInventorySlotNum(5);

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

	
}
//~ End Initialize

//~ Begin Interact
bool AAgentCharacter::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const // IInteractInterface
{
	if (Super::CanReceiveInteractFrom(InSourceInteractInterface, OutInteractDuration))
	{
		return true;
	}
	if (const AAgentCharacter* AcceptorAgentCharacter = Cast<const AAgentCharacter>(InSourceInteractInterface.GetObject()))
	{
		if (IsBotControlled() && AcceptorAgentCharacter->CanTakeIntelligenceFromAgent(this))
		{
			OutInteractDuration = 0.5f;
			return true;
		}
	}
	return false;
}

bool AAgentCharacter::OnReceiveInteractFinish(const bool bInWasCancelled) // IInteractInterface
{
	if (Super::OnReceiveInteractFinish(bInWasCancelled))
	{
		return true;
	}
	if (AAgentCharacter* AcceptorAgentCharacter = Cast<AAgentCharacter>(ReplicatedInteractData.SourceActor))
	{
		if (!bInWasCancelled && IsBotControlled() && AcceptorAgentCharacter->TryTakeIntelligenceFromAgent(this))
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
bool AAgentCharacter::CanTakeIntelligenceFromAgent(const AAgentCharacter* InOther) const
{
	if (const UWeaponDataAsset* IntelligenceAsset = Cast<UWeaponDataAsset>(UGameplayFunctionLibrary::GetItemAssetFromName(this, FDefaultItemNames::Intelligence)))
	{
		return IsEqualTeam(const_cast<AAgentCharacter*>(InOther))
			&& !CharacterASC->HasWeapon(IntelligenceAsset)
			&& InOther->GetCharacterASC()->HasWeapon(IntelligenceAsset);
	}
	else
	{
		return false;
	}
}

bool AAgentCharacter::TryTakeIntelligenceFromAgent(AAgentCharacter* InOther)
{
	if (const UWeaponDataAsset* IntelligenceAsset = Cast<UWeaponDataAsset>(UGameplayFunctionLibrary::GetItemAssetFromName(this, FDefaultItemNames::Intelligence)))
	{
		FItemPickupData PickupData = FItemPickupData(IntelligenceAsset);
		if (CanTakeIntelligenceFromAgent(InOther) && TryPickUpItem(PickupData))
		{
			InOther->GetCharacterASC()->RemoveWeapons(IntelligenceAsset, 1);
			return true;
		}
	}
	return false;
}
//~ End Intelligence
