// Scientific Ways

#include "Gameplay/Types_Inventory.h"

#include "Assets/Inventory/AmmoDataAsset.h"
#include "Assets/Inventory/WeaponDataAsset.h"

#include "Gameplay/IDDamageType_Melee.h"
#include "Gameplay/IDDamageType_Bullet.h"

const FItemPickupData FItemPickupData::None = FItemPickupData();
const FInventoryWeapon FInventoryWeapon::None = FInventoryWeapon();
const FInventoryReserveAmmo FInventoryReserveAmmo::None = FInventoryReserveAmmo();
const FInventorySlot FInventorySlot::None = FInventorySlot();

FItemPickupData::FItemPickupData(const FInventoryWeapon& InWeapon)
{
	Asset = InWeapon.Asset;
	Data = InWeapon.AmmoData;
}

FItemPickupData::FItemPickupData(const FInventoryReserveAmmo& InReserveAmmo)
{
	Asset = InReserveAmmo.Asset;
	Data = { InReserveAmmo.Num };
}

bool FItemPickupData::IsDataZeroed() const
{
	if (Data.IsEmpty())
	{
		return false;
	}
	for (int32 SampleDataValue : Data)
	{
		if (SampleDataValue > 0)
		{
			return false;
		}
	}
	return true;
}

FInventoryWeapon::FInventoryWeapon(const FItemPickupData& InPickupData)
{
	Asset = Cast<UWeaponDataAsset>(InPickupData.Asset);
	check(Asset);
	AmmoData = InPickupData.Data;
}

FInventoryReserveAmmo::FInventoryReserveAmmo(const FItemPickupData& InPickupData)
{
	Asset = Cast<UAmmoDataAsset>(InPickupData.Asset);
	check(Asset);
	Num = InPickupData.Data.IsValidIndex(0) ? InPickupData.Data[0] : 0;
}
