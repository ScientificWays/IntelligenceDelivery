// Scientific Ways

#include "Animation/IDAnimInstance_FirstPerson.h"

UIDAnimInstance_FirstPerson::UIDAnimInstance_FirstPerson()
{
	
}

//~ Begin Static
void UIDAnimInstance_FirstPerson::SetStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;
	BP_OnUpdateStaticAnimationData();
}

void UIDAnimInstance_FirstPerson::SetDefaultStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData)
{
	DefaultStaticAnimationData = InStaticAnimationData;
	BP_OnUpdateDefaultStaticAnimationData();
}
//~ End Static
