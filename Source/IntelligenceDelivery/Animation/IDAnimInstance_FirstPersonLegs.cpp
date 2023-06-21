// Scientific Ways

#include "Animation/IDAnimInstance_FirstPersonLegs.h"

UIDAnimInstance_FirstPersonLegs::UIDAnimInstance_FirstPersonLegs()
{
	
}

//~ Begin Static
void UIDAnimInstance_FirstPersonLegs::SetIncapped(const bool InValue)
{
	bIncapped = InValue;
	K2_OnUpdateIncapped();
}
//~ End Static
