// Scientific Ways

#include "Animation/IDAnimInstance_Building.h"

UIDAnimInstance_Building::UIDAnimInstance_Building()
{

}

//~ Begin Editor
#if WITH_EDITOR
void UIDAnimInstance_Building::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UIDAnimInstance_Building, DefaultStaticAnimationData))
		{
			ResetToDefaultStaticAnimationData();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor
