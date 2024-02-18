// Scientific Ways

#include "Gameplay/CustomBehavior/IDCustomBehavior_BaseASC.h"

#define LOCTEXT_NAMESPACE "IDCustomBehavior"

UIDCustomBehavior_BaseASC::UIDCustomBehavior_BaseASC()
{
	bIsGetRelevantWeaponAssetImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_GetRelevantWeaponAsset));

	bIsGetFirearmAmmoImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_GetFirearmAmmo));
	bIsGetFirearmMaxAmmoImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_GetFirearmMaxAmmo));
	bIsGetFirearmSpreadImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_GetFirearmSpread));
	bIsAddFirearmAmmoImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_AddFirearmAmmo));

	bIsAdjustIncomingDamageImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_AdjustIncomingDamage));
	bIsAdjustIncomingStumbleDurationImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_AdjustIncomingStumbleDuration));
}

#undef LOCTEXT_NAMESPACE
