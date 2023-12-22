// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "MeleeDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FMeleeTraceData
{
	GENERATED_BODY()

	/**
	 *	Delta relative to character aim direction.
	 *	X (roll) is not useful
	 *	Y (pitch) makes trace go higher for positive values
	 *	Z (yaw) makes trace go more right for positive values
	 */
	UPROPERTY(Category = "Trace", BlueprintReadOnly, EditDefaultsOnly)
	FRotator RotationDelta = FRotator::ZeroRotator;
};

USTRUCT(BlueprintType)
struct FMeleePatternData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Pattern", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData PatternMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Trace", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FMeleeTraceData> TraceArray = TArray<FMeleeTraceData>();
};

USTRUCT(BlueprintType)
struct FMeleeBlockData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Toggle", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float EnterEffectApplyDelay = 0.0f;

	UPROPERTY(Category = "Toggle", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float EnterPoseDelay = 0.2f;

	UPROPERTY(Category = "Toggle", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float LeavePoseDelay = 0.25f;

	UPROPERTY(Category = "Parry", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ParryMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Parry", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ParryOwnerEffectClass = nullptr;

	UPROPERTY(Category = "Parry", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ParryTargetEffectClass = nullptr;

	UPROPERTY(Category = "Riposte", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FMeleePatternData> RipostePatternArray = TArray<FMeleePatternData>();

	UPROPERTY(Category = "Riposte", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float RiposteActivationMaxDelay = 0.5f;

	UPROPERTY(Category = "Riposte", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> RiposteOwnerEffectClass = nullptr;

	UPROPERTY(Category = "Riposte", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> RiposteTargetEffectClass = nullptr;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UMeleeDataAsset : public UWeaponDataAsset
{
	GENERATED_BODY()

public:

	UMeleeDataAsset();
	
	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	float SwingDamage = 10.0f;

	/* Character's Blackboard's CombatDesiredRangeMax key will be set to this when this melee is active. */
	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float SwingRange = 200.0f;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float SwingImpactImpulseScale = 0.5f;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDDamageType_Melee> SwingImpactDamageType = nullptr;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FMeleePatternData> SwingPatternArray = TArray<FMeleePatternData>();

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> SwingOwnerEffectClass = nullptr;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	bool bRemoveSwingOwnerEffectOnAbilityEnd = true;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> SwingTargetEffectClass = nullptr;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	bool bApplySwingTargetEffectOnRiposte = true;

	UPROPERTY(Category = "Block", BlueprintReadOnly, EditDefaultsOnly)
	FMeleeBlockData BlockData = FMeleeBlockData();

	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float SwingHitMaxHearingRange = 300.0f;
};
