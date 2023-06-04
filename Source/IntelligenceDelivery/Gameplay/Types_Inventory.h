// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Materials.h"

#include "Animation/Types_Animation.h"

#include "Types_Inventory.generated.h"

USTRUCT(BlueprintType)
struct FFirearmBulletData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "FX", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UNiagaraSystem> TracerFX = nullptr;
	
	UPROPERTY(Category = "FX", EditDefaultsOnly, BlueprintReadOnly)
	float TracerFXScale = 1.0f;
	
	UPROPERTY(Category = "FX", EditDefaultsOnly, BlueprintReadOnly)
	float ImpactFXScale = 1.0f;

	UPROPERTY(Category = "Trace", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float HalfCaliber = 0.45f;
};

USTRUCT(BlueprintType)
struct FFirearmData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ShootMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 MaxMagazineAmmo = 1;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 ShootBulletCount = 1;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RecoilScale = 0.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ShootImpactDamage = 1.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ShootImpactImpulseScale = 1.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UCurveFloat> ShootDamageFalloffCurve = nullptr;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float ShootMaxRange = 0.001f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float ShootCooldown = 1.0f;

	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float FirstDelay = 0.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	bool bResetFirstDelay = false;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ShootOwnerEffect = nullptr;
	
	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly)
	bool bCanReload = false;
	
	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload && bCanAim"))
	bool bReloadBlocksAim = false;
	
	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload"))
	FCharacterMontageData ReloadMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload"))
	bool bReloadSingle = false;
	
	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload"))
	bool bHasTacticalReload = false;

	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload", ClampMin = "0.001"))
	float ReloadTime = 0.001f;
	
	UPROPERTY(Category = "Ammo", EditDefaultsOnly, BlueprintReadOnly)
	bool bInfiniteReserveAmmo = false;

	UPROPERTY(Category = "Ammo", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInfiniteReserveAmmo", ClampMin = "0"))
	int32 MaxReserveAmmo = 0;
	
	UPROPERTY(Category = "Ammo", EditDefaultsOnly, BlueprintReadOnly)
	FFirearmBulletData BulletData = FFirearmBulletData();
	
	UPROPERTY(Category = "Spread", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float SpreadBase = 0.0f;
	
	UPROPERTY(Category = "Spread", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float SpreadBaseCrouched = 0.0f;
	
	UPROPERTY(Category = "Spread", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SpreadMultiplierMin = 0.0f;

	UPROPERTY(Category = "Spread", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1.0"))
	float SpreadMultiplierMax = 1.0f;
	
	UPROPERTY(Category = "Spread", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float SpreadPostShootAdditive = 0.0f;
	
	UPROPERTY(Category = "Aim", EditDefaultsOnly, BlueprintReadOnly)
	bool bCanAim = false;
	
	UPROPERTY(Category = "Aim", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanAim"))
	float AimToggleTime = 0.4f;
	
	UPROPERTY(Category = "Aim", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanAim", ClampMin = "0.0", ClampMax = "80.0"))
	float AimZoomMagnification = 20.0f;
	
	UPROPERTY(Category = "Aim", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanAim", ClampMin = "-180.0", ClampMax = "180.0"))
	float AimZoomRoll = 0.0f;
	
	UPROPERTY(Category = "Scope", EditDefaultsOnly, BlueprintReadOnly)
	bool bUseScopeMaterial = false;
	
	UPROPERTY(Category = "Scope", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bUseScopeMaterial", ClampMin = "0.001", ClampMax = "90.0", UIMin = "5.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float ScopeFOV = 60.0f;
};

namespace FDefaultFirearmData
{
	const FFirearmData Empty = FFirearmData();
}

USTRUCT(BlueprintType)
struct FMeleeTraceData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Trace", EditDefaultsOnly, BlueprintReadOnly)
	FRotator RotationDelta = FRotator();
};

USTRUCT(BlueprintType)
struct FMeleePatternData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Pattern", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData PatternMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Trace", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMeleeTraceData> TraceArray = TArray<FMeleeTraceData>();
};

USTRUCT(BlueprintType)
struct FMeleeBlockData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Toggle", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float EnterEffectDelay = 0.0f;
	
	UPROPERTY(Category = "Toggle", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float EnterPoseDelay = 0.2f;
	
	UPROPERTY(Category = "Toggle", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float LeavePoseDelay = 0.25f;
	
	UPROPERTY(Category = "Parry", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ParryMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Parry", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ParryOwnerEffect = nullptr;
	
	UPROPERTY(Category = "Parry", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ParryTargetEffect = nullptr;
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMeleePatternData> RipostePatternArray = TArray<FMeleePatternData>();
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RiposteActivationMaxDelay = 0.5f;
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> RiposteOwnerEffect = nullptr;
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> RiposteTargetEffect = nullptr;
};

USTRUCT(BlueprintType)
struct FMeleeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly)
	float SwingDamage = 10.0f;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float SwingRange = 200.0f;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PreSwingDelay = 0.2f;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SwingDuration = 0.2f;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostSwingDelay = 0.2f;
	
	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SwingImpactImpulseScale = 1.0f;
	
	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMeleePatternData> SwingPatternArray = TArray<FMeleePatternData>();
	
	UPROPERTY(Category = "Block", EditDefaultsOnly, BlueprintReadOnly)
	FMeleeBlockData BlockData = FMeleeBlockData();
};

USTRUCT(BlueprintType)
struct FThrowableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Raise", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData RaiseMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Raise", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RaiseDuration = 0.0f;
	
	UPROPERTY(Category = "Throw", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ThrowMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Throw", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class AIDThrowable> ThrowableClass = nullptr;

	UPROPERTY(Category = "Throw", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ThrowDuration = 0.0f;

	UPROPERTY(Category = "Throw", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 MaxCharges = 1;
};

USTRUCT(BlueprintType)
struct FConsumableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Consume", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ConsumeMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Consume", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ConsumeEffect = nullptr;

	UPROPERTY(Category = "Consume", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 MaxCharges = 1;

	UPROPERTY(Category = "Consume", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ConsumeDelay = 0.0f;

	UPROPERTY(Category = "Consume", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostConsumeCooldown = 0.0f;

	UPROPERTY(Category = "Consume", EditDefaultsOnly, BlueprintReadOnly)
	bool bHealing = false;
};

USTRUCT(BlueprintType)
struct FPlaceableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Placeable", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData PlaceMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Placeable", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AActor> PlaceableClass = nullptr;
	
	UPROPERTY(Category = "Placeable", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class AIDPreview> PreviewClass = nullptr;

	UPROPERTY(Category = "Placeable", EditDefaultsOnly, BlueprintReadOnly)
	float PreviewInitialYawOffset = 0.0f;
	
	UPROPERTY(Category = "Placeable", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 PlaceMaxCharges = 1;

	UPROPERTY(Category = "Placeable", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PlaceDelay = 0.0f;

	UPROPERTY(Category = "Placeable", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostPlaceCooldown = 0.0f;
};

USTRUCT(BlueprintType)
struct FShoveData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ShoveMontageData = FCharacterMontageData();

	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ShoveDelay = 0.2f;

	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float ShoveRange = 200.0f;

	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostShoveCooldown = 0.2f;
	
	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ImpactImpulseScale = 1.0f;
	
	UPROPERTY(Category = "Stumble", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float StumbleDuration = 0.0f;
	
	UPROPERTY(Category = "Stumble", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> StumbleEffect = nullptr;
};

UENUM(BlueprintType)
enum class EInventoryType : uint8
{
	Array,
	ArrayArray,
	DeliveryStatic,
	Num				UMETA(Hidden)
};

UENUM(BlueprintType)
enum class EItemType : uint8
{
	Firearm,
	Melee,
	Throwable,
	Consumable,
	Placeable,
	Custom,
	Num				UMETA(Hidden)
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

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	ESlotType SlotType = ESlotType::Primary;

	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	EItemType ItemType = EItemType::Firearm;
	
	UPROPERTY(Category = "Type", EditDefaultsOnly, BlueprintReadOnly)
	FName ExtraDataTableRow = NAME_None;

	UPROPERTY(Category = "Equip", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData EquipMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Equip", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float EquipDuration = 1.0f;

	UPROPERTY(Category = "Holster", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData HolsterMontageData = FCharacterMontageData();
	
	UPROPERTY(Category = "Holster", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float HolsterDuration = 1.0f;
	
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName = FText();

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> Thumbnail = nullptr;

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FWidgetTransform ThumbnailTransform = FWidgetTransform();

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USkeletalMesh> SkeletalMesh = nullptr;

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UStaticMesh> StaticMesh = nullptr;
	
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FItemStaticAnimationData FirstPersonItemStaticAnimationData = FItemStaticAnimationData();
	
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FItemStaticAnimationData ThirdPersonItemStaticAnimationData = FItemStaticAnimationData();
	
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FFirstPersonStaticAnimationData FirstPersonArmsStaticAnimationData = FFirstPersonStaticAnimationData();

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FThirdPersonStaticAnimationData ThirdPersonCharacterStaticAnimationData = FThirdPersonStaticAnimationData();
	
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FOutlineData OutlineData = FOutlineData();

	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class UIDWidget_ItemHint> HintWidgetClass = nullptr;
	
	UPROPERTY(Category = "Attachment", EditDefaultsOnly, BlueprintReadOnly)
	FName ThirdPersonInactiveAttachmentPoint = NAME_None;
	
	UPROPERTY(Category = "Attachment", EditDefaultsOnly, BlueprintReadOnly)
	FTransform ThirdPersonInactiveAttachmentTransform = FTransform();
	
	UPROPERTY(Category = "Flashlight", EditDefaultsOnly, BlueprintReadOnly)
	bool bAttachFlashlight = false;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilityPrimary = nullptr;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilitySecondary = nullptr;

	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly)
	FShoveData ShoveData = FShoveData();
};

namespace FDefaultItemData
{
	static const FItemData None = FItemData();
}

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
};

namespace FDefaultInventoryItem
{
	static const FInventoryItem None = FInventoryItem();
}

USTRUCT(BlueprintType)
struct FItemCache
{
	GENERATED_BODY()

	UPROPERTY(Category = "Item", BlueprintReadOnly)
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
};

namespace FDefaultInventorySlot
{
	static const FInventorySlot& Empty = FInventorySlot();
}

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
