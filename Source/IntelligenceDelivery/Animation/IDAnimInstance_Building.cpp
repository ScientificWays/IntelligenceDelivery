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

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, DefaultStaticAnimationData))
		{
			ResetToDefaultStaticAnimationData();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Static
void UIDAnimInstance_Building::SetStaticAnimationData(const FBuildingStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;
	K2_OnUpdateStaticAnimationData();
}

void UIDAnimInstance_Building::SetDefaultStaticAnimationData(const FBuildingStaticAnimationData& InStaticAnimationData)
{
	DefaultStaticAnimationData = InStaticAnimationData;
	K2_OnUpdateDefaultStaticAnimationData();
}
//~ End Static
