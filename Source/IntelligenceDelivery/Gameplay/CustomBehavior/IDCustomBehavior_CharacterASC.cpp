// Scientific Ways

#include "Gameplay/CustomBehavior/IDCustomBehavior_CharacterASC.h"

#define LOCTEXT_NAMESPACE "IDCustomBehavior"

UIDCustomBehavior_CharacterASC::UIDCustomBehavior_CharacterASC()
{
	bIsGetMeleeSwingDamageImplemented = GetClass()->IsFunctionImplementedInScript(GET_FUNCTION_NAME_CHECKED(ThisClass, BP_GetMeleeSwingDamage));
}

#undef LOCTEXT_NAMESPACE
