// Scientific Ways

#include "Animation/IDAnimInstance_Weapon.h"

UIDAnimInstance_Weapon::UIDAnimInstance_Weapon()
{

}

//~ Begin Static
void UIDAnimInstance_Weapon::SetStaticAnimationData(const FWeaponStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;
	BP_OnUpdateStaticAnimationData();
}
//~ End Static
