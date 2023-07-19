// Scientific Ways

#include "Gameplay/Types_Inventory.h"

#include "Gameplay/IDDamageType_Melee.h"
#include "Gameplay/IDDamageType_Bullet.h"

FFirearmData::FFirearmData() : ShootImpactDamageType(UIDDamageType_Bullet::StaticClass())
{

}

FMeleeData::FMeleeData() : SwingImpactDamageType(UIDDamageType_Melee::StaticClass())
{

}
