// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAttributeSet_Base.generated.h"

#define ATTRIBUTE_ACCESSORS(InClassName, InPropertyName)							\
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(InClassName, InPropertyName)					\
	GAMEPLAYATTRIBUTE_VALUE_GETTER(InPropertyName)									\
	GAMEPLAYATTRIBUTE_VALUE_SETTER(InPropertyName)									\
	GAMEPLAYATTRIBUTE_VALUE_INITTER(InPropertyName)

/**
 *	Base attribute set for any vulnerable pawn (character, building)
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAttributeSet_Base : public UAttributeSet
{
	GENERATED_BODY()
	
public:

	UIDAttributeSet_Base();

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

	/*UPROPERTY(ReplicatedUsing = "OnRep_DamageResistance", BlueprintReadOnly)
	FGameplayAttributeData DamageResistance;
	ATTRIBUTE_ACCESSORS(ThisClass, DamageResistance)

	UPROPERTY(ReplicatedUsing = "OnRep_StumbleResistance", BlueprintReadOnly)
	FGameplayAttributeData StumbleResistance;
	ATTRIBUTE_ACCESSORS(ThisClass, StumbleResistance)*/
//~ End Attributes

//~ Begin Replication
protected:

	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_BulletEvasionChance(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_MeleeEvasionChance(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_ShoveEvasionChance(const FGameplayAttributeData& InOldValue);

	/*UFUNCTION()
	virtual void OnRep_DamageResistance(const FGameplayAttributeData& InOldValue);

	UFUNCTION()
	virtual void OnRep_StumbleResistance(const FGameplayAttributeData& InOldValue);*/
//~ End Replication
};
