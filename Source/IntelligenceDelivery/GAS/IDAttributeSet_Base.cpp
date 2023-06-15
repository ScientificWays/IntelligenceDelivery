// Scientific Ways

#include "GAS/IDAttributeSet_Base.h"

#include "Interfaces/ControllerInterface.h"

UIDAttributeSet_Base::UIDAttributeSet_Base()
{
	InitTraceShootEvasionChance(0.0f);
	InitMeleeSwingEvasionChance(0.0f);
	InitShoveEvasionChance(0.0f);
	//InitHealth(100.0f);
	//InitMaxHealth(100.0f);
}

//~ Begin Overrides
void UIDAttributeSet_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, Health);
	DOREPLIFETIME(ThisClass, MaxHealth);
	DOREPLIFETIME(ThisClass, TraceShootEvasionChance);
	DOREPLIFETIME(ThisClass, MeleeSwingEvasionChance);
	DOREPLIFETIME(ThisClass, ShoveEvasionChance);
}

void UIDAttributeSet_Base::PreAttributeChange(const FGameplayAttribute& InAttribute, float& InNewValue)
{
	Super::PreAttributeChange(InAttribute, InNewValue);
	
	if (InAttribute == GetHealthAttribute())
	{
		InNewValue = FMath::Clamp(InNewValue, 0.0f, GetMaxHealth());
	}
	else if (InAttribute == GetMaxHealthAttribute())
	{
		InNewValue = FMath::Max(0.0f, InNewValue);
	}
	else if (InAttribute == GetTraceShootEvasionChanceAttribute())
	{
		InNewValue = FMath::Clamp(InNewValue, 0.0f, 1.0f);
	}
	else if (InAttribute == GetMeleeSwingEvasionChanceAttribute())
	{
		InNewValue = FMath::Clamp(InNewValue, 0.0f, 1.0f);
	}
	else if (InAttribute == GetShoveEvasionChanceAttribute())
	{
		InNewValue = FMath::Clamp(InNewValue, 0.0f, 1.0f);
	}
}

void UIDAttributeSet_Base::PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue)
{
	Super::PostAttributeChange(InAttribute, InOldValue, InNewValue);

	if (InAttribute == GetMaxHealthAttribute())
	{
		if (InOldValue == 0.0f || InNewValue == 0.0f || GetHealth() == 0.0f)
		{
			SetHealth(InNewValue);
		}
		else
		{
			check(InNewValue > 0.0f && GetHealth() < InOldValue);

			float AdjustedHealth = GetHealth() * InNewValue / InOldValue;
			SetHealth(GetHealth() * InNewValue / InOldValue);
		}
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

void UIDAttributeSet_Base::OnRep_TraceShootEvasionChance(const FGameplayAttributeData& InOldTraceShootEvasionChance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, TraceShootEvasionChance, InOldTraceShootEvasionChance);


}

void UIDAttributeSet_Base::OnRep_MeleeSwingEvasionChance(const FGameplayAttributeData& InOldMeleeSwingEvasionChance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MeleeSwingEvasionChance, InOldMeleeSwingEvasionChance);


}

void UIDAttributeSet_Base::OnRep_ShoveEvasionChance(const FGameplayAttributeData& InOldShoveEvasionChance)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, ShoveEvasionChance, InOldShoveEvasionChance);


}
//~ End Replication
