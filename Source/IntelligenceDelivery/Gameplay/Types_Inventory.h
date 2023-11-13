// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Materials.h"

#include "Animation/Types_Animation.h"

#include "Types_Inventory.generated.h"

namespace FDefaultItemNames
{
	const FName Intelligence = TEXT("Intelligence");
}

USTRUCT(BlueprintType)
struct FFirearmBulletData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "FX", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> TracerFX = nullptr;
	
	UPROPERTY(Category = "FX", BlueprintReadOnly, EditDefaultsOnly)
	float TracerFXScale = 1.0f;
	
	UPROPERTY(Category = "FX", BlueprintReadOnly, EditDefaultsOnly)
	float ImpactFXScale = 1.0f;

	UPROPERTY(Category = "Caliber", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float CaliberRadius = 0.45f;

	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float HitMaxHearingRange = 500.0f;
};

USTRUCT(BlueprintType)
struct INTELLIGENCEDELIVERY_API FFirearmData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ShootMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 ShootBulletCount = 1;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float RecoilScale = 0.0f;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ShootImpactDamage = 1.0f;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ShootImpactImpulseScale = 0.2f;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDDamageType_Bullet> ShootImpactDamageType = nullptr;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UCurveFloat> ShootDamageFalloffCurve = nullptr;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float ShootMaxRange = 0.001f;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float ShootCooldown = 1.0f;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float FirstDelay = 0.0f;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	bool bResetFirstDelay = false;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ShootOwnerEffectClass = nullptr;
	
	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	bool bRemoveShootOwnerEffectOnAbilityEnd = true;

	UPROPERTY(Category = "Shoot", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ShootTargetEffectClass = nullptr;

	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ShootMaxHearingRange = 3500.0f;

	UPROPERTY(Category = "Analyst", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ShootLoudnessMultiplier = 1.0f;
	
	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly)
	bool bCanReload = false;
	
	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload && bCanAim"))
	bool bReloadBlocksAim = false;
	
	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload"))
	FCharacterMontageData ReloadMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload"))
	bool bReloadSingle = false;
	
	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload"))
	bool bHasTacticalReload = false;

	UPROPERTY(Category = "Reload", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanReload", ClampMin = "0.001"))
	float ReloadTime = 0.001f;
	
	UPROPERTY(Category = "Ammo", BlueprintReadOnly, EditDefaultsOnly)
	bool bInfiniteReserveAmmo = false;

	UPROPERTY(Category = "Ammo", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 MaxMagazineAmmo = 1;

	UPROPERTY(Category = "Ammo", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "!bInfiniteReserveAmmo", ClampMin = "0"))
	int32 MaxReserveAmmo = 0;
	
	UPROPERTY(Category = "Ammo", BlueprintReadOnly, EditDefaultsOnly)
	FFirearmBulletData BulletData = FFirearmBulletData();
	
	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float SpreadBase = 0.0f;
	
	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float SpreadBaseCrouched = 0.0f;
	
	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float SpreadMultiplierMin = 0.0f;

	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1.0"))
	float SpreadMultiplierMax = 1.0f;
	
	UPROPERTY(Category = "Spread", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float SpreadPostShootAdditive = 0.0f;
	
	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly)
	bool bCanAim = false;
	
	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanAim"))
	float AimToggleTime = 0.4f;
	
	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanAim", ClampMin = "0.0", ClampMax = "80.0"))
	float AimZoomMagnification = 20.0f;
	
	UPROPERTY(Category = "Aim", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bCanAim", ClampMin = "-180.0", ClampMax = "180.0"))
	float AimZoomRoll = 0.0f;
	
	UPROPERTY(Category = "Scope", BlueprintReadOnly, EditDefaultsOnly)
	bool bUseScopeMaterial = false;
	
	UPROPERTY(Category = "Scope", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bUseScopeMaterial", ClampMin = "0.001", ClampMax = "90.0", UIMin = "5.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float ScopeFOV = 60.0f;

	FFirearmData();

	static const FFirearmData None;
};

USTRUCT(BlueprintType)
struct FMeleeTraceData
{
	GENERATED_BODY()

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

USTRUCT(BlueprintType)
struct INTELLIGENCEDELIVERY_API FMeleeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly)
	float SwingDamage = 10.0f;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float SwingRange = 200.0f;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float PreSwingDelay = 0.2f;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float SwingDuration = 0.2f;

	UPROPERTY(Category = "Swing", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float PostSwingDelay = 0.2f;
	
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

	FMeleeData();

	static const FMeleeData None;
};

USTRUCT(BlueprintType)
struct FThrowableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Raise", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData RaiseMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Raise", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float RaiseDuration = 0.0f;
	
	UPROPERTY(Category = "Throw", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ThrowMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Throw", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class AIDThrowable> ThrowableClass = nullptr;

	UPROPERTY(Category = "Throw", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ThrowDuration = 0.0f;

	UPROPERTY(Category = "Throw", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 MaxCharges = 1;
};

USTRUCT(BlueprintType)
struct FConsumableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ConsumeMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ConsumeEffectClass = nullptr;

	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 MaxCharges = 1;

	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ConsumeDelay = 0.0f;

	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float PostConsumeCooldown = 0.0f;

	UPROPERTY(Category = "Consume", BlueprintReadOnly, EditDefaultsOnly)
	bool bHealing = false;
};

USTRUCT(BlueprintType)
struct FPlaceableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData PlaceMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<AActor> PlaceableClass = nullptr;
	
	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class AIDPreview> PreviewClass = nullptr;

	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly)
	float PreviewInitialYawOffset = 0.0f;
	
	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 PlaceMaxCharges = 1;

	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float PlaceDelay = 0.0f;

	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float PostPlaceCooldown = 0.0f;

	UPROPERTY(Category = "Placeable", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1"))
	int32 MaxPlaced = 10;
};

USTRUCT(BlueprintType)
struct FShoveData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData ShoveMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ShoveDelay = 0.2f;

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.001"))
	float ShoveRange = 200.0f;

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float PostShoveCooldown = 0.2f;
	
	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ImpactImpulseScale = 1.0f;
	
	UPROPERTY(Category = "Stumble", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float StumbleDuration = 0.0f;
	
	UPROPERTY(Category = "Stumble", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> StumbleEffectClass = nullptr;

	UPROPERTY(Category = "AI", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float ShoveHitMaxHearingRange = 150.0f;
};

UENUM(BlueprintType)
enum class EInventoryType : uint8
{
	Array,
	ArrayArray,
	UniqueSlots,
	Num				UMETA(Hidden)
};

UENUM(BlueprintType)
enum class EItemType : uint8
{
	Firearm = 0u,
	Melee = 1u,
	Throwable = 2u,
	Consumable = 3u,
	Placeable = 4u,
	Custom = 5u,
	Num = 6u			UMETA(Hidden)
};

UENUM(BlueprintType)
enum class ESlotType : uint8
{
	Primary = 0u,
	Secondary = 1u,
	Throwable = 2u,
	Consumable = 3u,
	Placeable = 4u,
	Active = 255u
};

USTRUCT(BlueprintType)
struct FItemData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(Category = "Type", BlueprintReadOnly, EditDefaultsOnly)
	ESlotType SlotType = ESlotType::Primary;

	UPROPERTY(Category = "Type", BlueprintReadOnly, EditDefaultsOnly)
	EItemType ItemType = EItemType::Firearm;
	
	/**
	 *	Used for several different things:
	 *	1) Make AI pick up better item if teammate player doesn't need it
	 *	2) Make character cosmetic reaction (e.g. voice acting) which depends quality
	 */
	UPROPERTY(Category = "Type", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float DefaultItemQuality = 1.0f;
	
	UPROPERTY(Category = "Type", BlueprintReadOnly, EditDefaultsOnly)
	FName ExtraDataTableRow = NAME_None;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> AbilityPrimary = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> AbilitySecondary = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> AbilityReload = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> AbilityShove = nullptr;

	UPROPERTY(Category = "Equip", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData EquipMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Equip", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float EquipDuration = 1.0f;

	UPROPERTY(Category = "Holster", BlueprintReadOnly, EditDefaultsOnly)
	FCharacterMontageData HolsterMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Holster", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	float HolsterDuration = 1.0f;
	
	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText::GetEmpty();

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UTexture2D> Thumbnail = nullptr;

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1.0", UIMin = "64.0", UIMax = "256", Delta = "1.0"))
	FVector2D SlotSize = FVector2D(64.0f, 64.0f);

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	FWidgetTransform ThumbnailTransform = FWidgetTransform();

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<USkeletalMesh> SkeletalMesh = nullptr;

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UStaticMesh> StaticMesh = nullptr;
	
	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	FItemStaticAnimationData FirstPersonItemStaticAnimationData = FItemStaticAnimationData();
	
	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	FItemStaticAnimationData ThirdPersonItemStaticAnimationData = FItemStaticAnimationData();
	
	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	FFirstPersonStaticAnimationData FirstPersonStaticAnimationData = FFirstPersonStaticAnimationData();

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	FThirdPersonStaticAnimationData ThirdPersonStaticAnimationData = FThirdPersonStaticAnimationData();
	
	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	FOutlineData OutlineData = FOutlineData();

	UPROPERTY(Category = "Appearance", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDWidget_ItemHint> HintWidgetClass = nullptr;
	
	UPROPERTY(Category = "Attachment", BlueprintReadOnly, EditDefaultsOnly)
	FName ThirdPersonInactiveAttachmentPoint = NAME_None;
	
	UPROPERTY(Category = "Attachment", BlueprintReadOnly, EditDefaultsOnly)
	FTransform ThirdPersonInactiveAttachmentTransform = FTransform();
	
	UPROPERTY(Category = "Flashlight", BlueprintReadOnly, EditDefaultsOnly)
	bool bAttachFlashlight = false;

	UPROPERTY(Category = "Shove", BlueprintReadOnly, EditDefaultsOnly)
	FShoveData ShoveData = FShoveData();

	static const FItemData None;
};

USTRUCT(BlueprintType)
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(Category = "Item", EditAnywhere, BlueprintReadWrite)
	FName ItemName = NAME_None;

	// As firearm: [0] CurrentMagazineAmmo, [1] CurrentReserveAmmo
	UPROPERTY(Category = "Item", EditAnywhere, BlueprintReadWrite)
	TArray<int32> ExtraData = TArray<int32>();

	FInventoryItem(FName InItemName = FName(), TArray<int32> InExtraData = TArray<int32>()) : ItemName(InItemName), ExtraData(InExtraData) {}

	static const FInventoryItem None;
};

USTRUCT(BlueprintType)
struct FItemCache
{
	GENERATED_BODY()

	UPROPERTY(/*Category = "Item", BlueprintReadOnly*/)
	FName ItemName = NAME_None;

	const FItemData* ItemData = nullptr;
	const FFirearmData* FirearmData = nullptr;
	const FMeleeData* MeleeData = nullptr;
	const FThrowableData* ThrowableData = nullptr;
	const FConsumableData* ConsumableData = nullptr;
	const FPlaceableData* PlaceableData = nullptr;
};

USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = "Item", EditAnywhere, BlueprintReadOnly)
	FInventoryItem Item = FInventoryItem();

	UPROPERTY(Category = "Cache", BlueprintReadOnly, NotReplicated)
	FItemCache ItemCache = FItemCache();

	UPROPERTY(Category = "Mesh", BlueprintReadOnly, NotReplicated)
	TObjectPtr<UStaticMeshComponent> InactiveItemMesh = nullptr;

	static const FInventorySlot Empty;
};

USTRUCT(BlueprintType)
struct FInventoryData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Mesh", BlueprintReadOnly, NotReplicated)
	TObjectPtr<class UFirstPersonMeshComponent> FirstPersonActiveItemMesh = nullptr;
	
	UPROPERTY(Category = "Mesh", BlueprintReadOnly, NotReplicated)
	TObjectPtr<USkeletalMeshComponent> ThirdPersonActiveItemMesh = nullptr;

	UPROPERTY(Category = "Slots", BlueprintReadOnly)
	TArray<FInventorySlot> SlotArray = TArray<FInventorySlot>();

	UPROPERTY(Category = "ActiveSlot", BlueprintReadOnly)
	int32 ActiveSlotIndex = 0;

	UPROPERTY(NotReplicated)
	FName ActiveSlotItemName = NAME_None;
};
