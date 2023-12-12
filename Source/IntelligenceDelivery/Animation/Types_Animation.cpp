// Scientific Ways

#include "Animation/Types_Animation.h"

const FWeaponStaticAnimationData FWeaponStaticAnimationData::None = FWeaponStaticAnimationData();
const FFirstPersonStaticAnimationData FFirstPersonStaticAnimationData::None = FFirstPersonStaticAnimationData();
const FThirdPersonStaticAnimationData FThirdPersonStaticAnimationData::None = FThirdPersonStaticAnimationData();
const FBuildingStaticAnimationData FBuildingStaticAnimationData::None = FBuildingStaticAnimationData();

UAnimMontage* FCharacterMontageData::GetRelevantTimingMontage() const
{
	switch (TimingMontageIndex)
	{
		case 0:
		{
			return FirstPersonMontage;
		}
		case 1:
		{
			return FirstPersonActiveWeaponMontage;
		}
		case 2:
		{
			return ThirdPersonMontage;
		}
		case 3:
		{
			return ThirdPersonActiveWeaponMontage;
		}
		default:
		{
			ensureAlwaysMsgf(false, TEXT("FCharacterMontageData::GetRelevantTimingMontage() has invalid TimingMontageIndex! (%i)"), TimingMontageIndex);
			return nullptr;
		}
	}
}

UAnimMontage* FBuildingMontageData::GetRelevantTimingMontage() const
{ 
	return MeshMontage;
}
