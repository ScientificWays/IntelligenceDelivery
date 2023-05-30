// Scientific Ways

#include "Gameplay/AbilitySystem/IDAttributeSet_Base.h"

#include "Interfaces/ControllerInterface.h"

UIDAttributeSet_Base::UIDAttributeSet_Base()
{
	InitEvasionChance(0.0f);
	//InitHealth(100.0f);
	//InitMaxHealth(100.0f);
}

//~ Begin Overrides
void UIDAttributeSet_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UIDAttributeSet_Base, Health);
	DOREPLIFETIME(UIDAttributeSet_Base, MaxHealth);
	DOREPLIFETIME(UIDAttributeSet_Base, EvasionChance);
}

void UIDAttributeSet_Base::PreAttributeChange(const FGameplayAttribute& InAttribute, float& InNewValue)
{
	Super::PreAttributeChange(InAttribute, InNewValue);
	
	if (InAttribute == GetHealthAttribute())
	{
		InNewValue = FMath::Clamp(InNewValue, 0.0f, GetMaxHealth());
	}
	else if (InAttribute == GetEvasionChanceAttribute())
	{
		InNewValue = FMath::Clamp(InNewValue, 0.0f, 1.0f);
	}
}

void UIDAttributeSet_Base::PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue)
{
	Super::PostAttributeChange(InAttribute, InOldValue, InNewValue);

	if (InAttribute == GetMaxHealthAttribute())
	{
		SetHealth(InNewValue);
	}
}

void UIDAttributeSet_Base::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& InData)
{
	Super::PostGameplayEffectExecute(InData);

	
}
//~ End Overrides

//~ Begin Replication
void UIDAttributeSet_Base::OnRep_Health(const FGameplayAttributeData& InOldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Health, InOldHealth);

	
}


void UIDAttributeSet_Base::OnRep_MaxHealth(const FGameplayAttributeData& InOldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxHealth, InOldMaxHealth);


}

void UIDAttributeSet_Base::OnRep_EvasionChance(const FGameplayAttributeData& InOldEvasionChance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, EvasionChance, InOldEvasionChance);


}
//~ End Replication
