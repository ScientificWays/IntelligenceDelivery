// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Inventory/Types_Weapon.h"

#include "Types_Inventory.generated.h"

namespace FDefaultItemNames
{
	const FName Intelligence = TEXT("Intelligence");
}

UENUM(BlueprintType)
enum class EInventoryType : uint8
{
	Array,
	//ArrayArray,
	UniqueSlots,
	Num				UMETA(Hidden)
};

USTRUCT(BlueprintType)
struct FItemPickupData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Asset", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<const class UItemDataAsset> Asset = nullptr;

	UPROPERTY(Category = "Item", BlueprintReadWrite, EditAnywhere)
	TArray<int32> Data = {};

	FItemPickupData(const class UItemDataAsset* InAsset = nullptr, TArray<int32> InData = {}) : Asset(InAsset), Data(InData) {}
	FItemPickupData(const FInventoryWeapon& InWeapon);
	FItemPickupData(const FInventoryReserveAmmo& InReserveAmmo);

	bool IsDataZeroed() const;

	static const FItemPickupData None;
};

USTRUCT(BlueprintType)
struct FInventoryWeapon
{
	GENERATED_BODY()

	UPROPERTY(Category = "Asset", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<const class UWeaponDataAsset> Asset = nullptr;

	// Common usage: [0] magazine ammo, charges, [1] alt-fire ammo
	UPROPERTY(Category = "Ammo", BlueprintReadWrite, EditAnywhere)
	TArray<int32> AmmoData = {};

	FInventoryWeapon(const class UWeaponDataAsset* InAsset = nullptr, TArray<int32> InAmmoData = {}) : Asset(InAsset), AmmoData(InAmmoData) {}
	FInventoryWeapon(const FItemPickupData& InPickupData);
	static const FInventoryWeapon None;
};

USTRUCT(BlueprintType)
struct FInventoryReserveAmmo
{
	GENERATED_BODY()

	UPROPERTY(Category = "Asset", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<const class UAmmoDataAsset> Asset = nullptr;

	UPROPERTY(Category = "Ammo", BlueprintReadWrite, EditAnywhere)
	int32 Num = 0;

	FORCEINLINE bool operator==(const FInventoryReserveAmmo& InOther) const { return Asset == InOther.Asset; }
	FORCEINLINE bool operator!=(const FInventoryReserveAmmo& InOther) const { return !(*this == InOther); }

	FInventoryReserveAmmo(class UAmmoDataAsset* InAsset = nullptr, int32 InNum = 0) : Asset(InAsset), Num(InNum) {}
	FInventoryReserveAmmo(const FItemPickupData& InPickupData);
	static const FInventoryReserveAmmo None;
};

USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = "Weapon", BlueprintReadWrite, EditAnywhere)
	FInventoryWeapon Weapon = FInventoryWeapon();

	UPROPERTY(Category = "Mesh", BlueprintReadWrite, EditAnywhere, NotReplicated, Transient)
	TObjectPtr<UStaticMeshComponent> InactiveWeaponMesh = nullptr;

	static const FInventorySlot None;
};

USTRUCT(BlueprintType)
struct FInventoryData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Mesh", BlueprintReadWrite, EditAnywhere, NotReplicated, Transient)
	TObjectPtr<class UFirstPersonMeshComponent> FirstPersonActiveWeaponMesh = nullptr;
	
	UPROPERTY(Category = "Mesh", BlueprintReadWrite, EditAnywhere, NotReplicated, Transient)
	TObjectPtr<USkeletalMeshComponent> ThirdPersonActiveWeaponMesh = nullptr;

	UPROPERTY(Category = "Slots", BlueprintReadWrite, EditAnywhere)
	TArray<FInventorySlot> SlotArray = TArray<FInventorySlot>();

	UPROPERTY(Category = "Ammo", BlueprintReadWrite, EditAnywhere)
	TArray<FInventoryReserveAmmo> ReserveAmmoArray = TArray<FInventoryReserveAmmo>();

	UPROPERTY(Category = "ActiveSlot", BlueprintReadWrite, EditAnywhere, Transient)
	int32 ActiveSlotIndex = 0;

	UPROPERTY(NotReplicated, Transient)
	TObjectPtr<const class UWeaponDataAsset> ActiveSlotWeaponAsset = nullptr;
};
