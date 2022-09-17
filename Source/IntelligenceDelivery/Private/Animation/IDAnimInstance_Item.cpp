// Scientific Ways

#include "Animation/IDAnimInstance_Item.h"

UIDAnimInstance_Item::UIDAnimInstance_Item()
{

}

//~ Begin Editor
#if WITH_EDITOR
void UIDAnimInstance_Item::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UIDAnimInstance_Item, DefaultStaticAnimationData))
		{
			ResetToDefaultStaticAnimationData();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor
