// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAttributeSet_Base.generated.h"

#define ATTRIBUTE_ACCESSORS(InClassName, InPropertyName)								\
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(InClassName, InPropertyName)						\
	GAMEPLAYATTRIBUTE_VALUE_GETTER(InPropertyName)									\
	GAMEPLAYATTRIBUTE_VALUE_SETTER(InPropertyName)									\
	GAMEPLAYATTRIBUTE_VALUE_INITTER(InPropertyName)

/** Tried to use macros like DECLARE_ATTRIBUTE_AND_ONREP(InSetType, InName) because all declarations differ only by AttributeSet type
 *  and attribute name, but unreal header tool can't see UPROPERTY() and UFUNCTION() macros inside DECLARE_ATTRIBUTE_AND_ONREP()
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAttributeSet_Base : public UAttributeSet
{
	GENERATED_BODY()
	
public:

	UIDAttributeSet_Base();

//~ Begin Overrides
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PreAttributeChange(const FGameplayAttribute& InAttribute, float& InNewValue) override; // UAttributeSet
	void PostAttributeChange(const FGameplayAttribute& InAttribute, float InOldValue, float InNewValue) override; // UAttributeSet
	void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& InData) override; // UAttributeSet
//~ End Overrides

//~ Begin Attributes
public:

	UPROPERTY(ReplicatedUsing = "OnRep_Health", BlueprintReadOnly)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(ThisClass, Health)

	UPROPERTY(ReplicatedUsing = "OnRep_MaxHealth", BlueprintReadOnly)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(ThisClass, MaxHealth)

	UPROPERTY(ReplicatedUsing = "OnRep_BulletEvasionChance", BlueprintReadOnly)
	FGameplayAttributeData BulletEvasionChance;
	ATTRIBUTE_ACCESSORS(ThisClass, BulletEvasionChance)

	UPROPERTY(ReplicatedUsing = "OnRep_MeleeEvasionChance", BlueprintReadOnly)
	FGameplayAttributeData MeleeEvasionChance;
	ATTRIBUTE_ACCESSORS(ThisClass, MeleeEvasionChance)

	UPROPERTY(ReplicatedUsing = "OnRep_ShoveEvasionChance", BlueprintReadOnly)
	FGameplayAttributeData ShoveEvasionChance;
	ATTRIBUTE_ACCESSORS(ThisClass, ShoveEvasionChance)
//~ End Attributes

//~ Begin Replication
protected:

	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& InOldHealth);

	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& InOldMaxHealth);

	UFUNCTION()
	virtual void OnRep_BulletEvasionChance(const FGameplayAttributeData& InOldBulletEvasionChance);

	UFUNCTION()
	virtual void OnRep_MeleeEvasionChance(const FGameplayAttributeData& InOldMeleeEvasionChance);

	UFUNCTION()
	virtual void OnRep_ShoveEvasionChance(const FGameplayAttributeData& InOldShoveEvasionChance);
//~ End Replication
};
