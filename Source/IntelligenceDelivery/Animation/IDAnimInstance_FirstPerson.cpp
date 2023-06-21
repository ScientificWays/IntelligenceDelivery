// Scientific Ways

#include "Animation/IDAnimInstance_FirstPerson.h"

UIDAnimInstance_FirstPerson::UIDAnimInstance_FirstPerson()
{
	
}

//~ Begin Static
void UIDAnimInstance_FirstPerson::SetStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;
	K2_OnUpdateStaticAnimationData();
}

void UIDAnimInstance_FirstPerson::SetDefaultStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData)
{
	DefaultStaticAnimationData = InStaticAnimationData;
	K2_OnUpdateDefaultStaticAnimationData();
}
//~ End Static
