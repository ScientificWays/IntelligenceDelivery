// Scientific Ways

#include "GAS/IDAttributeSet_Character.h"

#include "GAS/IDASC_Character.h"

UIDAttributeSet_Character::UIDAttributeSet_Character()
{
	InitMoveSpeedMul(1.0f);
	InitMoveSpeedBase(600.0f);
	InitMoveSpeedCrouchedBase(300.0f);
	InitMoveSpeedMax(1000.0f);

	InitMaxAcceleration(1500.0f);
	InitBrakingDecelerationWalking(2000.0f);
	InitGravityScale(1.0f);
	InitAirControl(0.1f);

	/*InitInteractSpeedMul(1.0f);
	InitWeaponSwitchSpeedMul(1.0f);
	InitMeleeDamageMul(1.0f);
	InitDamageShockResistance(0.0f);*/
}

//~ Begin Replication
void UIDAttributeSet_Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, RestorableHealth);
	DOREPLIFETIME(ThisClass, MaxWalkSpeed);
	DOREPLIFETIME(ThisClass, MaxWalkSpeedCrouched);
	DOREPLIFETIME(ThisClass, MaxAcceleration);
	DOREPLIFETIME(ThisClass, BrakingDecelerationWalking);
	DOREPLIFETIME(ThisClass, GravityScale);
	DOREPLIFETIME(ThisClass, AirControl);
	DOREPLIFETIME(ThisClass, Stamina);
	DOREPLIFETIME(ThisClass, MaxStamina);
	/*DOREPLIFETIME(ThisClass, InteractSpeedMul);
	DOREPLIFETIME(ThisClass, WeaponSwitchSpeedMul);
	DOREPLIFETIME(ThisClass, MeleeDamageMul);
	DOREPLIFETIME(ThisClass, DamageShockResistance);*/
}
//~ End Replication

//~ Begin Change
void UIDAttributeSet_Character::PreAttributeChange(const FGameplayAttribute& InAttribute, float& InOutNewValue) // UAttributeSet
{
	if (InAttribute == GetMaxWalkSpeedAttribute() || InAttribute == GetMaxWalkSpeedCrouchedAttribute())
	{
		InOutNewValue = FMath::Clamp(InOutNewValue, 0.0f, GetMoveSpeedMax());
	}
	else if (InAttribute == GetStaminaAttribute())
	{
		InOutNewValue = FMath::Clamp(InOutNewValue, 0.0f, GetMaxStamina());
	}
	else if (InAttribute == GetRestorableHealthAttribute())
	{
		InOutNewValue = FMath::Clamp(InOutNewValue, 0.0f, GetMaxHealth() - GetHealth());
	}
	else
	{
		Super::PreAttributeChange(InAttribute, InOutNewValue); // Default is InOutNewValue = FMath::Max(InOutNewValue, 0.0f)
	}
}

void UIDAttributeSet_Character::PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue) // UAttributeSet
{
	Super::PostAttributeChange(InAttribute, InOldValue, InNewValue);

	if (InAttribute == GetHealthAttribute())
	{
		if (OwnerCharacterASC->bUseRestorableHealth)
		{
			/* Health decreased, probably owner took damage. */
			if (InNewValue < InOldValue && OwnerCharacterASC->RestorableHealthRestoreFraction > 0.0f)
			{
				if (InNewValue > 0.0f)
				{
					RestorableHealth = (InOldValue - InNewValue) * OwnerCharacterASC->RestorableHealthRestoreFraction;
				}
			}
			RestorableHealth = FMath::Clamp(GetRestorableHealth(), 0.0f, GetMaxHealth() - GetHealth());
		}
	}
	else if (InAttribute == GetRestorableHealthAttribute())
	{
		if (OwnerCharacterASC->bUseRestorableHealth && InNewValue < InOldValue)
		{
			float RestorableHealthDecrease = InOldValue - InNewValue;
			SetHealth(GetHealth() + RestorableHealthDecrease);
			//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("%f restored"), RestoreHealthDecrease));
		}
	}
	else if (InAttribute == GetMaxHealthAttribute())
	{
		RestorableHealth = 0.0f;
	}
	else if (InAttribute == GetMoveSpeedMulAttribute())
	{
		if (GetOwningActor()->HasAuthority())
		{
			SetMaxWalkSpeed(GetMoveSpeedBase() * InNewValue);
			SetMaxWalkSpeedCrouched(GetMoveSpeedCrouchedBase() * InNewValue);
		}
	}
	else if (InAttribute == GetMoveSpeedMaxAttribute())
	{
		if (GetOwningActor()->HasAuthority())
		{
			SetMaxWalkSpeed(GetMoveSpeedBase() * GetMoveSpeedMul());
			SetMaxWalkSpeedCrouched(GetMoveSpeedCrouchedBase() * GetMoveSpeedMul());
		}
	}
	else if (InAttribute == GetMoveSpeedBaseAttribute())
	{
		if (GetOwningActor()->HasAuthority())
		{
			SetMaxWalkSpeed(InNewValue * GetMoveSpeedMul());
		}
	}
	else if (InAttribute == GetMoveSpeedCrouchedBaseAttribute())
	{
		if (GetOwningActor()->HasAuthority())
		{
			SetMaxWalkSpeedCrouched(InNewValue * GetMoveSpeedMul());
		}
	}
}
//~ End Change

//~ Begin Replication
void UIDAttributeSet_Character::OnRep_Stamina(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Stamina, InOldValue);
}

void UIDAttributeSet_Character::OnRep_MaxStamina(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxStamina, InOldValue);
}

void UIDAttributeSet_Character::OnRep_RestorableHealth(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, RestorableHealth, InOldValue);
}

void UIDAttributeSet_Character::OnRep_MaxWalkSpeed(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxWalkSpeed, InOldValue);
}

void UIDAttributeSet_Character::OnRep_MaxWalkSpeedCrouched(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxWalkSpeedCrouched, InOldValue);
}

void UIDAttributeSet_Character::OnRep_MaxAcceleration(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxAcceleration, InOldValue);
}

void UIDAttributeSet_Character::OnRep_BrakingDecelerationWalking(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, BrakingDecelerationWalking, InOldValue);
}

void UIDAttributeSet_Character::OnRep_GravityScale(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, GravityScale, InOldValue);
}

void UIDAttributeSet_Character::OnRep_AirControl(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, AirControl, InOldValue);
}

/*void UIDAttributeSet_Character::OnRep_InteractSpeedMul(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, InteractSpeedMul, InOldValue);
}

void UIDAttributeSet_Character::OnRep_WeaponSwitchSpeedMul(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, WeaponSwitchSpeedMul, InOldValue);
}

void UIDAttributeSet_Character::OnRep_MeleeDamageMul(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MeleeDamageMul, InOldValue);
}

void UIDAttributeSet_Character::OnRep_DamageShockResistance(const FGameplayAttributeData& InOldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, DamageShockResistance, InOldValue);
}*/
//~ End Replication
