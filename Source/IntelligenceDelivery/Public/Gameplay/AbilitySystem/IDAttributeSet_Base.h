// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAttributeSet_Base.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName)								\
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName)						\
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName)									\
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName)									\
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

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

	UPROPERTY(ReplicatedUsing = OnRep_Health, BlueprintReadOnly)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UIDAttributeSet_Base, Health)

	UPROPERTY(ReplicatedUsing = OnRep_MaxHealth, BlueprintReadOnly)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UIDAttributeSet_Base, MaxHealth)

	UPROPERTY(ReplicatedUsing = OnRep_Health, BlueprintReadOnly)
	FGameplayAttributeData EvasionChance;
	ATTRIBUTE_ACCESSORS(UIDAttributeSet_Base, EvasionChance)
//~ End Attributes

//~ Begin Replication
protected:

	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& InOldHealth);

	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& InOldMaxHealth);

	UFUNCTION()
	virtual void OnRep_EvasionChance(const FGameplayAttributeData& InOldEvasionChance);
//~ End Replication
};
