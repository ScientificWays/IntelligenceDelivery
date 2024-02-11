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
	
//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Change
protected:
	virtual void PreAttributeChange(const FGameplayAttribute& InAttribute, float& InOutNewValue) override; // UAttributeSet
	virtual void PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue) override; // UAttributeSet
//~ End Change

//~ Begin Attributes
public:

	UPROPERTY(ReplicatedUsing = "OnRep_RestorableHealth", BlueprintReadOnly)
	FGameplayAttributeData RestorableHealth;
	ATTRIBUTE_ACCESSORS(ThisClass, RestorableHealth)

	/* Server-side */
	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData RestoreSpeed;
	ATTRIBUTE_ACCESSORS(ThisClass, RestoreSpeed)
		
	/* Server-side */
	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData RestoreFraction;
	ATTRIBUTE_ACCESSORS(ThisClass, RestoreFraction)
		
	/* Server-side */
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
		
	/* Server-side */
	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData MoveSpeedMul;
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedMul)
		
	/* Server-side */
	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData MoveSpeedMax;
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedMax)
		
	/* Server-side */
	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData MoveSpeedBase;
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedBase)
		
	/* Server-side */
	UPROPERTY(BlueprintReadOnly)
	FGameplayAttributeData MoveSpeedCrouchedBase;
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedCrouchedBase)
		
	UPROPERTY(ReplicatedUsing = "OnRep_SprintEnergy", BlueprintReadOnly)
	FGameplayAttributeData SprintEnergy;
	ATTRIBUTE_ACCESSORS(ThisClass, SprintEnergy)

	UPROPERTY(ReplicatedUsing = "OnRep_GravityScale", BlueprintReadOnly)
	FGameplayAttributeData GravityScale;
	ATTRIBUTE_ACCESSORS(ThisClass, GravityScale)

	UPROPERTY(ReplicatedUsing = "OnRep_AirControl", BlueprintReadOnly)
	FGameplayAttributeData AirControl;
	ATTRIBUTE_ACCESSORS(ThisClass, AirControl)

	/*UPROPERTY(ReplicatedUsing = "OnRep_InteractSpeedMul", BlueprintReadOnly)
	FGameplayAttributeData InteractSpeedMul;
	ATTRIBUTE_ACCESSORS(ThisClass, InteractSpeedMul)

	UPROPERTY(ReplicatedUsing = "OnRep_WeaponSwitchSpeedMul", BlueprintReadOnly)
	FGameplayAttributeData WeaponSwitchSpeedMul;
	ATTRIBUTE_ACCESSORS(ThisClass, WeaponSwitchSpeedMul)

	UPROPERTY(ReplicatedUsing = "OnRep_MeleeDamageMul", BlueprintReadOnly)
	FGameplayAttributeData MeleeDamageMul;
	ATTRIBUTE_ACCESSORS(ThisClass, MeleeDamageMul)

	UPROPERTY(ReplicatedUsing = "OnRep_DamageShockResistance", BlueprintReadOnly)
	FGameplayAttributeData DamageShockResistance;
	ATTRIBUTE_ACCESSORS(ThisClass, DamageShockResistance)*/
//~ End Attributes

//~ Begin Replication
protected:

	UFUNCTION()
	virtual void OnRep_RestorableHealth(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_MaxWalkSpeed(const FGameplayAttributeData& InOldValue);
	
	UFUNCTION()
	virtual void OnRep_MaxWalkSpeedCrouched(const FGameplayAttributeData& InOldValue);
	
	UFUNCTION()
	virtual void OnRep_MaxAcceleration(const FGameplayAttributeData& InOldValue);
	
	UFUNCTION()
	virtual void OnRep_BrakingDecelerationWalking(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_SprintEnergy(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_GravityScale(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_AirControl(const FGameplayAttributeData& InOldValue);

	/*UFUNCTION()
	virtual void OnRep_InteractSpeedMul(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_WeaponSwitchSpeedMul(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_MeleeDamageMul(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_DamageShockResistance(const FGameplayAttributeData& InOldValue);*/
//~ End Replication
};
