// Scientific Ways

#include "Assets/Inventory/MeleeDataAsset.h"

#include "Gameplay/IDDamageType_Melee.h"

UMeleeDataAsset::UMeleeDataAsset()
{
	SwingImpactDamageType = UIDDamageType_Melee::StaticClass();
}
