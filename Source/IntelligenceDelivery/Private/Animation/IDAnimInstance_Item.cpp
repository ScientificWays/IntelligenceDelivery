// Scientific Ways

#include "Animation/IDAnimInstance_Item.h"

UIDAnimInstance_Item::UIDAnimInstance_Item()
{

}

//~ Begin Static
void UIDAnimInstance_Item::SetStaticAnimationData(const FItemStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;

	K2_OnUpdateStaticAnimationData();
}
//~ End Static
