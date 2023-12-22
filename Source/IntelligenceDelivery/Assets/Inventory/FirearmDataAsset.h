// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "FirearmDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FFirearmBulletData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Type", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<const class UAmmoDataAsset> AmmoAsset = nullptr;

	UPROPERTY(Category = "FX", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> TracerFX = nullptr;

	UPROPERTY(Category = "FX", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001", Delta = "0.1"))
	float TracerFXScale = 1.0f;

	UPROPERTY(Category = "FX", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001", Delta = "0.1"))
	float ImpactFXScale = 1.0f;

	UPROPERTY(Category = "Caliber", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", UIMax = "2.0", Delta = "0.05"))
	float CaliberRadius = 0.45f;

	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", Delta = "100.0"))
	float HitMaxHearingRange = 500.0f;
};

USTRUCT(BlueprintType)
struct INTELLIGENCEDELIVERY_API FFirearmData : public FTableRowBase
{
	GENERATED_BODY()
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UFirearmDataAsset : public UWeaponDataAsset
{
	GENERATED_BODY()

public:

	UFirearmDataAsset();
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ShootMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 ShootBulletNum = 1;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", UIMax = "10.0", Delta = "0.1"))
	float RecoilScale = 0.1f;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", Delta = "1.0"))
	float ShootImpactDamage = 1.0f;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", Delta = "0.1"))
	float ShootImpactImpulseScale = 0.2f;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDDamageType_Bullet> ShootImpactDamageType = nullptr;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UCurveFloat> ShootDamageFalloffCurve = nullptr;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001", Delta = "100.0"))
	float ShootMaxRange = 5000.0f;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001", Delta = "0.1"))
	float ShootCooldown = 0.5f;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", UIMax = "2.0", Delta = "0.05"))
	float FirstDelay = 0.0f;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "FirstDelay > 0.0f", EditConditionHides))
	bool bResetFirstDelay = false;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ShootOwnerEffectClass = nullptr;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	bool bRemoveShootOwnerEffectOnAbilityEnd = true;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ShootTargetEffectClass = nullptr;

	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", Delta = "100.0"))
	float ShootMaxHearingRange = 1500.0f;

	/* Character's Blackboard's CombatDesiredRangeMax key will be set to this when this melee is active. */
	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", Delta = "100.0"))
	float ShootDesiredRangeMax = 5000.0f;

	UPROPERTY(Category = "Analyst", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", UIMax = "10.0", Delta = "0.1"))
	float ShootLoudnessMultiplier = 1.0f;

	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly)
	bool bCanReload = false;

	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload && bCanAim", EditConditionHides))
	bool bReloadBlocksAim = false;

	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload", EditConditionHides))
	FCharacterMontageData ReloadMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload", EditConditionHides))
	bool bReloadSingle = false;

	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload", EditConditionHides))
	bool bHasTacticalReload = false;

	UPROPERTY(Category = "Ammo", BlueprintReadOnly, EditDefaultsOnly)
	bool bInfiniteReserveAmmo = false;

	UPROPERTY(Category = "Ammo", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 MagazineCapacity = 1;

	UPROPERTY(Category = "Ammo", BlueprintReadOnly, EditDefaultsOnly)
	FFirearmBulletData BulletData = FFirearmBulletData();

	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMax = "15.0", Delta = "0.1", ForceUnits = "Degrees"))
	float SpreadBase = 0.0f;

	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMax = "15.0", Delta = "0.1", ForceUnits = "Degrees"))
	float SpreadBaseCrouched = 0.0f;

	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", UIMax = "1.0", Delta = "0.1"))
	float SpreadVelocityMultiplierMin = 1.0f;

	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1.0", UIMax = "5.0", Delta = "0.1"))
	float SpreadVelocityMultiplierMax = 1.0f;

	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMax = "15.0", Delta = "0.1", ForceUnits = "Degrees"))
	float SpreadPostShootAdditive = 0.0f;

	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly)
	bool bCanAim = false;

	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanAim", EditConditionHides, ClampMin = "0.0", Delta = "0.1"))
	float AimToggleTime = 0.4f;

	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanAim", EditConditionHides, ClampMin = "0.0", ClampMax = "80.0", Delta = "1.0"))
	float AimZoomMagnification = 20.0f;

	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanAim", EditConditionHides, ClampMin = "-180.0", ClampMax = "180.0", UIMin = "-5.0", UIMax = "5.0", Delta = "0.5"))
	float AimZoomRoll = 0.0f;

	UPROPERTY(Category = "Scope", BlueprintReadOnly, EditDefaultsOnly)
	bool bUseScopeMaterial = false;

	UPROPERTY(Category = "Scope", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bUseScopeMaterial", EditConditionHides, ClampMin = "0.001", ClampMax = "90.0", UIMin = "5.0", Delta = "1.0", ForceUnits = "Degrees"))
	float ScopeFOV = 60.0f;
};
