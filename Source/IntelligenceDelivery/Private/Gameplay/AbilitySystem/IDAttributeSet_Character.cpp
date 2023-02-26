// Scientific Ways

#include "Gameplay/AbilitySystem/IDAttributeSet_Character.h"

UIDAttributeSet_Character::UIDAttributeSet_Character()
{
	InitMoveSpeedMul(1.0f);
	InitMoveSpeedBase(600.0f);
	InitMoveSpeedCrouchedBase(300.0f);

	InitMaxAcceleration(1500.0f);
	InitBrakingDecelerationWalking(2000.0f);
	InitGravityScale(1.0f);
	InitAirControl(0.1f);

	InitInteractSpeedMul(1.0f);
	InitItemSwitchSpeedMul(1.0f);
	InitMeleeDamageMul(1.0f);
}

//~ Begin Overrides
void UIDAttributeSet_Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UIDAttributeSet_Character, RestorableHealth);
	DOREPLIFETIME(UIDAttributeSet_Character, MaxWalkSpeed);
	DOREPLIFETIME(UIDAttributeSet_Character, MaxWalkSpeedCrouched);
	DOREPLIFETIME(UIDAttributeSet_Character, MaxAcceleration);
	DOREPLIFETIME(UIDAttributeSet_Character, BrakingDecelerationWalking);
	DOREPLIFETIME(UIDAttributeSet_Character, GravityScale);
	DOREPLIFETIME(UIDAttributeSet_Character, AirControl);
	DOREPLIFETIME(UIDAttributeSet_Character, InteractSpeedMul);
	DOREPLIFETIME(UIDAttributeSet_Character, ItemSwitchSpeedMul);
	DOREPLIFETIME(UIDAttributeSet_Character, MeleeDamageMul);
}

void UIDAttributeSet_Character::PreAttributeChange(const FGameplayAttribute& InAttribute, float& InNewValue)
{
	Super::PreAttributeChange(InAttribute, InNewValue);

	if (InAttribute == GetRestorableHealthAttribute())
	{
		if (InNewValue < 0.0f)
		{
			InNewValue = 0.0f;
		}
	}
	else if(InAttribute == GetMoveSpeedBaseAttribute())
	{
		if (InNewValue < 0.0f)
		{
			InNewValue = 0.0f;
		}
	}
	else if (InAttribute == GetMoveSpeedCrouchedBaseAttribute())
	{
		if (InNewValue < 0.0f)
		{
			InNewValue = 0.0f;
		}
	}
	else if (InAttribute == GetMaxAccelerationAttribute())
	{
		if (InNewValue < 0.0f)
		{
			InNewValue = 0.0f;
		}
	}
	else if (InAttribute == GetBrakingDecelerationWalkingAttribute())
	{
		if (InNewValue < 0.0f)
		{
			InNewValue = 0.0f;
		}
	}
}

void UIDAttributeSet_Character::PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue)
{
	Super::PostAttributeChange(InAttribute, InOldValue, InNewValue);

	if (InAttribute == GetHealthAttribute())
	{
		if (InNewValue < InOldValue && GetRestorePercentage() > 0.0f)
		{
			float NewRestorableHealth = 0.0f;

			if (InNewValue > 0.0f)
			{
				NewRestorableHealth = (InOldValue - InNewValue) * GetRestorePercentage();
			}
			RestorableHealth = NewRestorableHealth;
		}
	}
	else if (InAttribute == GetRestorableHealthAttribute() && InNewValue < InOldValue)
	{
		float RestoreHealthDecrease = InOldValue - InNewValue;

		//GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("%f restored"), RestoreHealthDecrease));

		SetHealth(GetHealth() + RestoreHealthDecrease);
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

void UIDAttributeSet_Character::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& InData)
{
	Super::PostGameplayEffectExecute(InData);


}
//~ End Overrides

//~ Begin Replication
void UIDAttributeSet_Character::OnRep_RestorableHealth(const FGameplayAttributeData& InOldRestorableHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, RestorableHealth, InOldRestorableHealth);


}

/*void UIDAttributeSet_Character::OnRep_RestoreSpeed(const FGameplayAttributeData& InOldRestoreSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, RestoreSpeed, InOldRestoreSpeed);


}*/

void UIDAttributeSet_Character::OnRep_MaxWalkSpeed(const FGameplayAttributeData& InOldMaxWalkSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, MaxWalkSpeed, InOldMaxWalkSpeed);


}

void UIDAttributeSet_Character::OnRep_MaxWalkSpeedCrouched(const FGameplayAttributeData& InOldMaxWalkSpeedCrouched)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, MaxWalkSpeedCrouched, InOldMaxWalkSpeedCrouched);


}

void UIDAttributeSet_Character::OnRep_MaxAcceleration(const FGameplayAttributeData& InOldMaxAcceleration)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, MaxAcceleration, InOldMaxAcceleration);


}

void UIDAttributeSet_Character::OnRep_BrakingDecelerationWalking(const FGameplayAttributeData& InOldBrakingDecelerationWalking)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, BrakingDecelerationWalking, InOldBrakingDecelerationWalking);


}

void UIDAttributeSet_Character::OnRep_GravityScale(const FGameplayAttributeData& InOldGravityScale)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, GravityScale, InOldGravityScale);


}

void UIDAttributeSet_Character::OnRep_AirControl(const FGameplayAttributeData& InOldAirControl)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, AirControl, InOldAirControl);


}

void UIDAttributeSet_Character::OnRep_InteractSpeedMul(const FGameplayAttributeData& InOldInteractSpeedMul)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, InteractSpeedMul, InOldInteractSpeedMul);


}

void UIDAttributeSet_Character::OnRep_ItemSwitchSpeedMul(const FGameplayAttributeData& InOldItemSwitchSpeedMul)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, ItemSwitchSpeedMul, InOldItemSwitchSpeedMul);


}

void UIDAttributeSet_Character::OnRep_MeleeDamageMul(const FGameplayAttributeData& InOldMeleeDamageMul)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIDAttributeSet_Character, MeleeDamageMul, InOldMeleeDamageMul);


}
//~ End Replication
