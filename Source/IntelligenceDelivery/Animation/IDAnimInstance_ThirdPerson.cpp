// Scientific Ways

#include "Animation/IDAnimInstance_ThirdPerson.h"

UIDAnimInstance_ThirdPerson::UIDAnimInstance_ThirdPerson()
{
	
}

//~ Begin Static
void UIDAnimInstance_ThirdPerson::SetStaticAnimationData(const FThirdPersonStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;
	BP_OnUpdateStaticAnimationData();
}

void UIDAnimInstance_ThirdPerson::SetDefaultStaticAnimationData(const FThirdPersonStaticAnimationData& InStaticAnimationData)
{
	DefaultStaticAnimationData = InStaticAnimationData;
	BP_OnUpdateDefaultStaticAnimationData();
}

/*void UIDAnimInstance_ThirdPerson::SetHideUpperBody(const bool bHide)
{
	bHideUpperBody = bHide;
	BP_OnUpdateHideUpperBody();
}*/
//~ End Static
