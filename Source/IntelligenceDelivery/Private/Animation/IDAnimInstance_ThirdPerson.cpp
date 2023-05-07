// Scientific Ways

#include "Animation/IDAnimInstance_ThirdPerson.h"

UIDAnimInstance_ThirdPerson::UIDAnimInstance_ThirdPerson()
{

}

//~ Begin Static
void UIDAnimInstance_ThirdPerson::SetStaticAnimationData(const FThirdPersonStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;

	K2_OnUpdateStaticAnimationData();
}
//~ End Static
