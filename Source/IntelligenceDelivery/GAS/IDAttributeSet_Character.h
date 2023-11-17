// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GAS/IDAttributeSet_Base.h"

#include "IDAttributeSet_Character.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAttributeSet_Character : public UIDAttributeSet_Base
{
	GENERATED_BODY()
	
public:

	UIDAttributeSet_Character();

//~ Begin Overrides
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PreAttributeChange(const FGameplayAttribute& InAttribute, float& InNewValue) override; // UAttributeSet
	void PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue) override; // UAttributeSet
	void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& InData) override; // UAttributeSet
//~ End Overrides

//~ Begin Attributes
public:

	UPROPERTY(ReplicatedUsing = "OnRep_RestorableHealth", BlueprintReadOnly)
	FGameplayAttributeData RestorableHealth;
	ATTRIBUTE_ACCESSORS(ThisClass, RestorableHealth)

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData RestoreSpeed;
	ATTRIBUTE_ACCESSORS(ThisClass, RestoreSpeed)

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData RestorePercentage;
	ATTRIBUTE_ACCESSORS(ThisClass, RestorePercentage)

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData RestoreCooldown;
	ATTRIBUTE_ACCESSORS(ThisClass, RestoreCooldown)

	UPROPERTY(ReplicatedUsing = "OnRep_MaxWalkSpeed", BlueprintReadOnly)
	FGameplayAttributeData MaxWalkSpeed;
	ATTRIBUTE_ACCESSORS(ThisClass, MaxWalkSpeed)
		
	UPROPERTY(ReplicatedUsing = "OnRep_MaxWalkSpeedCrouched", BlueprintReadOnly)
	FGameplayAttributeData MaxWalkSpeedCrouched;
	ATTRIBUTE_ACCESSORS(ThisClass, MaxWalkSpeedCrouched)

	UPROPERTY(ReplicatedUsing = "OnRep_MaxAcceleration", BlueprintReadOnly)
	FGameplayAttributeData MaxAcceleration;
	ATTRIBUTE_ACCESSORS(ThisClass, MaxAcceleration)
		
	UPROPERTY(ReplicatedUsing = "OnRep_BrakingDecelerationWalking", BlueprintReadOnly)
	FGameplayAttributeData BrakingDecelerationWalking;
	ATTRIBUTE_ACCESSORS(ThisClass, BrakingDecelerationWalking)
		
	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData MoveSpeedMul; // Server-side
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedMul)

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData MoveSpeedBase; // Server-side
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedBase)

	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData MoveSpeedCrouchedBase; // Server-side
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedCrouchedBase)

	//UPROPERTY(ReplicatedUsing = "OnRep_SprintEnergy", BlueprintReadOnly)
	//FGameplayAttributeData SprintEnergy;
	//ATTRIBUTE_ACCESSORS(ThisClass, SprintEnergy)

	UPROPERTY(ReplicatedUsing = "OnRep_GravityScale", BlueprintReadOnly)
	FGameplayAttributeData GravityScale;
	ATTRIBUTE_ACCESSORS(ThisClass, GravityScale)

	UPROPERTY(ReplicatedUsing = "OnRep_AirControl", BlueprintReadOnly)
	FGameplayAttributeData AirControl;
	ATTRIBUTE_ACCESSORS(ThisClass, AirControl)

	UPROPERTY(ReplicatedUsing = "OnRep_InteractSpeedMul", BlueprintReadOnly)
	FGameplayAttributeData InteractSpeedMul;
	ATTRIBUTE_ACCESSORS(ThisClass, InteractSpeedMul)

	UPROPERTY(ReplicatedUsing = "OnRep_WeaponSwitchSpeedMul", BlueprintReadOnly)
	FGameplayAttributeData WeaponSwitchSpeedMul;
	ATTRIBUTE_ACCESSORS(ThisClass, WeaponSwitchSpeedMul)

	UPROPERTY(ReplicatedUsing = "OnRep_MeleeDamageMul", BlueprintReadOnly)
	FGameplayAttributeData MeleeDamageMul;
	ATTRIBUTE_ACCESSORS(ThisClass, MeleeDamageMul)
//~ End Attributes

//~ Begin Replication
protected:

	UFUNCTION()
	virtual void OnRep_RestorableHealth(const FGameplayAttributeData& InOldRestorableHealth);

	UFUNCTION()
	virtual void OnRep_MaxWalkSpeed(const FGameplayAttributeData& InOldMaxWalkSpeed);
	
	UFUNCTION()
	virtual void OnRep_MaxWalkSpeedCrouched(const FGameplayAttributeData& InOldMaxWalkSpeedCrouched);
	
	UFUNCTION()
	virtual void OnRep_MaxAcceleration(const FGameplayAttributeData& InOldMaxAcceleration);
	
	UFUNCTION()
	virtual void OnRep_BrakingDecelerationWalking(const FGameplayAttributeData& InOldBrakingDecelerationWalking);

	//UFUNCTION()
	//virtual void OnRep_SprintEnergy(const FGameplayAttributeData& InOldSprintEnergy);

	UFUNCTION()
	virtual void OnRep_GravityScale(const FGameplayAttributeData& InOldGravityScale);

	UFUNCTION()
	virtual void OnRep_AirControl(const FGameplayAttributeData& InOldAirControl);

	UFUNCTION()
	virtual void OnRep_InteractSpeedMul(const FGameplayAttributeData& InOldInteractSpeedMul);

	UFUNCTION()
	virtual void OnRep_WeaponSwitchSpeedMul(const FGameplayAttributeData& InOldWeaponSwitchSpeedMul);

	UFUNCTION()
	virtual void OnRep_MeleeDamageMul(const FGameplayAttributeData& InOldMeleeDamageMul);
//~ End Replication
};
