// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GameplayTypes.generated.h"

UENUM(BlueprintType)
enum class EIDAbilityInputID : uint8
{
	UsePrimary,
	UseSecondary,
	Jump,
	Crouch,
	Interact,
	Reload,
	Sprint,
	Walk,
	Shove,
	Drop,
	Flashlight
};

UENUM(BlueprintType)
enum class EIDCustomMovementMode : uint8
{
	None = 0u,
	Ladder = 1u,
	Cling = 2u
};

UENUM(BlueprintType)
enum class EExtraWidgetType : uint8
{
	None,
	GameInfo,
	ChangeTeam
};

UENUM(BlueprintType)
enum class ECharacterSkinType : uint8
{
	Default,
	DefaultDirty,
	Alternative,
	AlternativeDirty
};

UENUM(BlueprintType)
enum class EOutlineType : uint8
{
	None = 0u,
	Always = 1u,
	IfNotVisible = 2u
};

USTRUCT(BlueprintType)
struct FOutlineData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Outline", EditDefaultsOnly, BlueprintReadOnly)
	EOutlineType OutlineType;

	UPROPERTY(Category = "Outline", EditDefaultsOnly, BlueprintReadOnly)
	FLinearColor OutlineColor;

	UPROPERTY(Category = "Outline", EditDefaultsOnly, BlueprintReadOnly)
	float OutlineWidth;
};

namespace FDefaultOutlineData
{
	const FOutlineData Empty = FOutlineData();
}

USTRUCT(BlueprintType)
struct FItemStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> BasePose;

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> AlternativeBasePose;
};

USTRUCT(BlueprintType)
struct FFirstPersonStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> BasePose;

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> AlternativeBasePose;
};

USTRUCT(BlueprintType)
struct FThirdPersonStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> IdleSequence;

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAimOffsetBlendSpace1D> AimOffset;
};

USTRUCT(BlueprintType)
struct FBuildingStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> BasePose;
};

USTRUCT(BlueprintType)
struct FCharacterMontageData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> FirstPersonMontage;
	
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> ThirdPersonMontage;
	
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> FirstPersonActiveItemMontage;
	
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> ThirdPersonActiveItemMontage;
	
	UPROPERTY(Category = "Shake", EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UCameraShakeBase> FirstPersonCameraShake;
};

USTRUCT(BlueprintType)
struct FBuildingMontageData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> MeshMontage;
};

USTRUCT(BlueprintType)
struct FFirearmBulletData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Ammo, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float Caliber = 0.9f;
};

USTRUCT(BlueprintType)
struct FFirearmData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ShootMontageData;

	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0"))
	int32 MaxMagazineAmmo = 0;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0"))
	int32 ShootBulletCount = 1;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RecoilScale = 0.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ShootImpactDamage = 1.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ShootImpactImpulseScale = 1.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UCurveFloat> ShootDamageFalloffCurve;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float ShootMaxRange = 0.001f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float ShootCooldown = 0.001f;

	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float FirstDelay = 0.0f;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	bool bResetFirstDelay = false;
	
	UPROPERTY(Category = "Shoot", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ShootOwnerEffect;

	UPROPERTY(Category = "Ammo", EditDefaultsOnly, BlueprintReadOnly)
	bool bInfiniteReserveAmmo = false;

	UPROPERTY(Category = "Ammo", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInfiniteReserveAmmo", ClampMin = "0"))
	int32 MaxReserveAmmo = 0;
	
	UPROPERTY(Category = "Ammo", EditDefaultsOnly, BlueprintReadOnly)
	FFirearmBulletData FirearmBulletData = FFirearmBulletData();
	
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
	
	UPROPERTY(Category = "FX", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UNiagaraSystem> TracerFX;
	
	UPROPERTY(Category = "FX", EditDefaultsOnly, BlueprintReadOnly)
	float TracerFXScale = 1.0f;
	
	UPROPERTY(Category = "FX", EditDefaultsOnly, BlueprintReadOnly)
	float ImpactFXScale = 1.0f;

	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly)
	bool bCanReload = false;
	
	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload && bCanAim"))
	bool bReloadBlocksAim = false;
	
	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload"))
	FCharacterMontageData ReloadMontageData;

	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload"))
	bool bReloadSingle = false;
	
	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload"))
	bool bHasTacticalReload = false;

	UPROPERTY(Category = "Reload", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bCanReload", ClampMin = "0.001"))
	float ReloadTime = 0.001f;
	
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

	UPROPERTY(Category = Trace, EditDefaultsOnly, BlueprintReadOnly)
	FRotator RotationDelta;
};

USTRUCT(BlueprintType)
struct FMeleePatternData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Pattern, EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData PatternMontageData;

	UPROPERTY(Category = Trace, EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMeleeTraceData> TraceArray;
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
	FCharacterMontageData ParryMontageData;
	
	UPROPERTY(Category = "Parry", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ParryOwnerEffect;
	
	UPROPERTY(Category = "Parry", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ParryTargetEffect;
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMeleePatternData> RipostePatternArray;
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RiposteActivationMaxDelay = 0.5f;
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> RiposteOwnerEffect;
	
	UPROPERTY(Category = "Riposte", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> RiposteTargetEffect;
};

USTRUCT(BlueprintType)
struct FMeleeData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly)
	float SwingDamage;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float SwingRange;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PreSwingDelay;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SwingDuration;

	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostSwingDelay;
	
	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SwingImpactImpulseScale = 1.0f;
	
	UPROPERTY(Category = "Swing", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FMeleePatternData> SwingPatternArray;
	
	UPROPERTY(Category = "Block", EditDefaultsOnly, BlueprintReadOnly)
	FMeleeBlockData BlockData;
};

USTRUCT(BlueprintType)
struct FThrowableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Raise, EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData RaiseMontageData;
	
	UPROPERTY(Category = Raise, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float RaiseDuration;
	
	UPROPERTY(Category = Throw, EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ThrowMontageData;

	UPROPERTY(Category = Throw, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class AIDThrowable> ThrowableClass;

	UPROPERTY(Category = Throw, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ThrowDuration;

	UPROPERTY(Category = Throw, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 MaxCharges;
};

USTRUCT(BlueprintType)
struct FConsumableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Consume, EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ConsumeMontageData;
	
	UPROPERTY(Category = Consume, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ConsumeEffect;

	UPROPERTY(Category = Consume, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 MaxCharges;

	UPROPERTY(Category = Consume, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ConsumeDelay;

	UPROPERTY(Category = Consume, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostConsumeCooldown;

	UPROPERTY(Category = Consume, EditDefaultsOnly, BlueprintReadOnly)
	bool bHealing;
};

USTRUCT(BlueprintType)
struct FPlaceableData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Placeable, EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData PlaceMontageData;
	
	UPROPERTY(Category = Placeable, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AActor> PlaceableClass;
	
	UPROPERTY(Category = Placeable, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class AIDPreview> PreviewClass;

	UPROPERTY(Category = Placeable, EditDefaultsOnly, BlueprintReadOnly)
	float PreviewInitialYawOffset;
	
	UPROPERTY(Category = Placeable, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 PlaceMaxCharges;

	UPROPERTY(Category = Placeable, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PlaceDelay;

	UPROPERTY(Category = Placeable, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostPlaceCooldown;
};

USTRUCT(BlueprintType)
struct FShoveData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData ShoveMontageData;

	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ShoveDelay;

	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.001"))
	float ShoveRange;

	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PostShoveCooldown;
	
	UPROPERTY(Category = "Shove", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float ImpactImpulseScale = 1.0f;
	
	UPROPERTY(Category = "Stumble", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float StumbleDuration;
	
	UPROPERTY(Category = "Stumble", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> StumbleEffect;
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

	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly)
	ESlotType SlotType;

	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly)
	EItemType ItemType;
	
	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly)
	FName ExtraDataTableRow;

	UPROPERTY(Category = Equip, EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData EquipMontageData;
	
	UPROPERTY(Category = Equip, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float EquipDuration;

	UPROPERTY(Category = Holster, EditDefaultsOnly, BlueprintReadOnly)
	FCharacterMontageData HolsterMontageData;
	
	UPROPERTY(Category = Holster, EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float HolsterDuration;
	
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> Thumbnail;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FWidgetTransform ThumbnailTransform;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USkeletalMesh> SkeletalMesh;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UStaticMesh> StaticMesh;
	
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FItemStaticAnimationData FirstPersonItemStaticAnimationData;
	
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FItemStaticAnimationData ThirdPersonItemStaticAnimationData;
	
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FFirstPersonStaticAnimationData FirstPersonArmsStaticAnimationData;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FThirdPersonStaticAnimationData ThirdPersonArmsStaticAnimationData;
	
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FName ThirdPersonInactiveAttachmentSocket;
	
	UPROPERTY(Category = "Flashlight", EditDefaultsOnly, BlueprintReadOnly)
	bool bAttachFlashlight;
	
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FOutlineData OutlineData;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class UItemHintWidget> HintWidgetClass;

	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilityPrimary;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilitySecondary;

	UPROPERTY(Category = Shove, EditDefaultsOnly, BlueprintReadOnly)
	FShoveData ShoveData;
};

USTRUCT(BlueprintType)
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(Category = Item, EditAnywhere, BlueprintReadWrite)
	FName ItemName;

	// As firearm: [0] CurrentMagazineAmmo, [1] CurrentReserveAmmo
	UPROPERTY(Category = Item, EditAnywhere, BlueprintReadWrite)
	TArray<int32> ExtraData;

	FInventoryItem(FName InItemName = FName(), TArray<int32> InExtraData = TArray<int32>()) : ItemName(InItemName), ExtraData(InExtraData) {}
};

USTRUCT(BlueprintType)
struct FItemCache
{
	GENERATED_BODY()

	UPROPERTY(Category = Item, BlueprintReadOnly)
	FName ItemName;

	const FItemData* ItemData;

	const FFirearmData* FirearmData;

	const FMeleeData* MeleeData;

	const FThrowableData* ThrowableData;

	const FConsumableData* ConsumableData;

	const FPlaceableData* PlaceableData;
};

USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = Item, EditAnywhere, BlueprintReadOnly)
	FInventoryItem Item;

	UPROPERTY(Category = Cache, NotReplicated, BlueprintReadOnly)
	FItemCache ItemCache;

	UPROPERTY(Category = "Mesh", NotReplicated, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> InactiveItemMesh;
};

USTRUCT(BlueprintType)
struct FInventoryData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Mesh", NotReplicated, BlueprintReadOnly)
	TObjectPtr<class UFirstPersonMeshComponent> FirstPersonActiveItemMesh;
	
	UPROPERTY(Category = "Mesh", NotReplicated, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> ThirdPersonActiveItemMesh;

	UPROPERTY(Category = Slots, BlueprintReadOnly)
	TArray<FInventorySlot> SlotArray;

	UPROPERTY(Category = Slots, BlueprintReadOnly)
	int32 ActiveSlotIndex;
};

USTRUCT(BlueprintType)
struct FNPCTypeData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USkeletalMesh> ThirdPersonSkeletalMesh;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class UIDAnimInstance_ThirdPerson> ThirdPersonAnimClass;
	
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	FThirdPersonStaticAnimationData ThirdPersonStaticAnimationData;

	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UAnimInstance> DeathAnimClass;

	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly)
	FName DefaultTeamName;

	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> SpawnEffectClass;
	
	UPROPERTY(Category = "Inventory", EditDefaultsOnly, BlueprintReadOnly)
	bool bInventoryBased;

	// Array index is used as slot
	UPROPERTY(Category = "Inventory", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bInventoryBased"))
	TArray<FName> ItemArray;
};

UENUM(BlueprintType)
enum class EBattlefieldZoneType : uint8
{
	None,
	TeamZone,
	Front,
	Rear,
	Flank
};

template<typename VertexType>
struct FVertexData
{
	FVertexData() {}

	FVertexData(VertexType& InVertex) : Vertex(InVertex) {}

	VertexType Vertex;
};

template<typename FirstVertexType, typename SecondVertexType>
struct FLinkData
{
	FLinkData() {}

	FLinkData(FirstVertexType& InFirstVertex, SecondVertexType& InSecondVertex) : FirstVertex(InFirstVertex), SecondVertex(InSecondVertex) {}

	FirstVertexType FirstVertex;

	SecondVertexType SecondVertex;
};

UENUM(BlueprintType)
enum class ELocationContextType : uint8
{
	Actor,
	Location
};

USTRUCT(BlueprintType)
struct FCharacterClassData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Class, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class APlayableCharacter> PlayerCharacterClass;
		
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
		
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> DisplayIconAlive;
		
	UPROPERTY(Category = Appearance, EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> DisplayIconDead;
};

namespace FDefaultCharacterClassData
{
	const FCharacterClassData Invalid = FCharacterClassData();
}

USTRUCT(BlueprintType)
struct FIntelligenceData
{
	GENERATED_BODY()

	UPROPERTY(Category = Intelligence, EditDefaultsOnly, BlueprintReadOnly)
	float ExtraAttackPriority;

	UPROPERTY(Category = Intelligence, EditDefaultsOnly, BlueprintReadOnly)
	float DamageBlockPercentage;

	UPROPERTY(Category = Intelligence, EditDefaultsOnly, BlueprintReadOnly)
	float DroppedChargeDamage;

	UPROPERTY(Category = Intelligence, EditDefaultsOnly, BlueprintReadOnly)
	float UnlockTime;
};

USTRUCT(BlueprintType)
struct FPrimitiveMaterialData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Material, BlueprintReadWrite)
	TArray<TObjectPtr<UMaterialInterface>> MaterialArray;
};

USTRUCT(BlueprintType)
struct FIDGameplayAbilityActorInfo : public FGameplayAbilityActorInfo
{
	GENERATED_BODY()

	virtual void InitFromActor(AActor* InOwnerActor, AActor* InAvatarActor, UAbilitySystemComponent* InAbilitySystemComponent) override;
};
