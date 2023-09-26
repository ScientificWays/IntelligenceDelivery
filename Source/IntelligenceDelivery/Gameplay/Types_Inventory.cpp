// Scientific Ways

#include "Gameplay/Types_Inventory.h"

#include "Gameplay/IDDamageType_Melee.h"
#include "Gameplay/IDDamageType_Bullet.h"

const FFirearmData FFirearmData::None = FFirearmData();
const FMeleeData FMeleeData::None = FMeleeData();
const FItemData FItemData::None = FItemData();

const FInventoryItem FInventoryItem::None = FInventoryItem();
const FInventorySlot FInventorySlot::Empty = FInventorySlot();

FFirearmData::FFirearmData() : ShootImpactDamageType(UIDDamageType_Bullet::StaticClass())
{

}

FMeleeData::FMeleeData() : SwingImpactDamageType(UIDDamageType_Melee::StaticClass())
{

}
