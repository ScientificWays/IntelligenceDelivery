// Scientific Ways

#include "Assets/Inventory/FirearmDataAsset.h"

#include "Gameplay/IDDamageType_Bullet.h"

UFirearmDataAsset::UFirearmDataAsset()
{
	ShootImpactDamageType = UIDDamageType_Bullet::StaticClass();
	ReloadMontageData.TimingMontageIndex = 1;
}
