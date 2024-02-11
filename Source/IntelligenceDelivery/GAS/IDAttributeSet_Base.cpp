// Scientific Ways

#include "GAS/IDAttributeSet_Base.h"

UIDAttributeSet_Base::UIDAttributeSet_Base()
{
	InitHealth(100.0f);
	InitMaxHealth(100.0f);

	InitBulletEvasionChance(0.0f);
	InitMeleeEvasionChance(0.0f);
	InitShoveEvasionChance(0.0f);
}

//~ Begin Replication
void UIDAttributeSet_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, Health);
	DOREPLIFETIME(ThisClass, MaxHealth);
	DOREPLIFETIME(ThisClass, BulletEvasionChance);
	DOREPLIFETIME(ThisClass, MeleeEvasionChance);
	DOREPLIFETIME(ThisClass, ShoveEvasionChance);
}
//~ End Replication

//~ Begin Change
void UIDAttributeSet_Base::PreAttributeChange(const FGameplayAttribute& InAttribute, float& InOutNewValue) // UAttributeSet
{
	if (InAttribute == GetHealthAttribute())
	{
		InOutNewValue = FMath::Clamp(InOutNewValue, 0.0f, GetMaxHealth());
	}
	else
	{
		InOutNewValue = FMath::Max(InOutNewValue, 0.0f);
	}
}

void UIDAttributeSet_Base::PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue) // UAttributeSet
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
			SetHealth(GetHealth() * InNewValue / InOldValue);
		}
	}
}
//~ End Change

//~ Begin Replication
void UIDAttributeSet_Base::OnRep_Health(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Health, InOldValue);	
}


void UIDAttributeSet_Base::OnRep_MaxHealth(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxHealth, InOldValue);
}

void UIDAttributeSet_Base::OnRep_BulletEvasionChance(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, BulletEvasionChance, InOldValue);
}

void UIDAttributeSet_Base::OnRep_MeleeEvasionChance(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MeleeEvasionChance, InOldValue);
}

void UIDAttributeSet_Base::OnRep_ShoveEvasionChance(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, ShoveEvasionChance, InOldValue);
}

/*void UIDAttributeSet_Base::OnRep_DamageResistance(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, DamageResistance, InOldValue);
}

void UIDAttributeSet_Base::OnRep_StumbleResistance(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, StumbleResistance, InOldValue);
}*/
//~ End Replication
