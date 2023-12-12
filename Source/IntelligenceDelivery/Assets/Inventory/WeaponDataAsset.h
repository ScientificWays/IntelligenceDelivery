// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/Types_Weapon.h"

#include "Animation/Types_Animation.h"

#include "Assets/Inventory/ItemDataAsset.h"

#include "WeaponDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FShoveData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ShoveMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float ShoveRange = 200.0f;

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ImpactImpulseScale = 5.0f;

	UPROPERTY(Category = "Stumble", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> StumbleEffectClass = nullptr;

	UPROPERTY(Category = "Stumble", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float StumbleDuration = 2.0f;

	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ShoveHitMaxHearingRange = 250.0f;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UWeaponDataAsset : public UItemDataAsset
{
	GENERATED_BODY()

public:

	UWeaponDataAsset();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& InContext) const override; // UObject
#endif
//~ End Editor

public:

	UPROPERTY(Category = "Type", BlueprintReadOnly, EditDefaultsOnly)
	ESlotType SlotType = ESlotType::Primary;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDGA_Base> AbilityPrimary = nullptr;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDGA_Base> AbilitySecondary = nullptr;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDGA_Base> AbilityReload = nullptr;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDGA_Base> AbilityShove = nullptr;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDGA_Base> AbilityDrop = nullptr;

	UPROPERTY(Category = "EquipHolster", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData EquipMontageData = FCharacterMontageData();

	UPROPERTY(Category = "EquipHolster", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData HolsterMontageData = FCharacterMontageData();

	UPROPERTY(Category = "EquipHolster", BlueprintReadOnly, EditDefaultsOnly)
	bool bCanInterruptEquipHolster = true;

	UPROPERTY(Category = "Meshes", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<USkeletalMesh> ActiveSkeletalMesh = nullptr;

	UPROPERTY(Category = "Meshes", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UStaticMesh> InactiveStaticMesh = nullptr;

	UPROPERTY(Category = "Meshes", BlueprintReadOnly, EditDefaultsOnly)
	FName ThirdPersonInactiveAttachmentPoint = NAME_None;

	UPROPERTY(Category = "Meshes", BlueprintReadOnly, EditDefaultsOnly)
	FTransform ThirdPersonInactiveAttachmentTransform = FTransform();

	UPROPERTY(Category = "Animations", BlueprintReadOnly, EditDefaultsOnly, meta = (DisplayName = "FP: Character Static Animation Data"))
	FFirstPersonStaticAnimationData FirstPersonStaticAnimationData = FFirstPersonStaticAnimationData();

	UPROPERTY(Category = "Animations", BlueprintReadOnly, EditDefaultsOnly, meta = (DisplayName = "FP: Weapon Static Animation Data"))
	FWeaponStaticAnimationData FirstPersonWeaponStaticAnimationData = FWeaponStaticAnimationData();

	UPROPERTY(Category = "Animations", BlueprintReadOnly, EditDefaultsOnly, meta = (DisplayName = "TP: Character Static Animation Data"))
	FThirdPersonStaticAnimationData ThirdPersonStaticAnimationData = FThirdPersonStaticAnimationData();

	UPROPERTY(Category = "Animations", BlueprintReadOnly, EditDefaultsOnly, meta = (DisplayName = "TP: Weapon Static Animation Data"))
	FWeaponStaticAnimationData ThirdPersonWeaponStaticAnimationData = FWeaponStaticAnimationData();

	UPROPERTY(Category = "Flashlight", BlueprintReadOnly, EditDefaultsOnly)
	bool bAttachFlashlight = false;

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly)
	FShoveData ShoveData = FShoveData();
};
