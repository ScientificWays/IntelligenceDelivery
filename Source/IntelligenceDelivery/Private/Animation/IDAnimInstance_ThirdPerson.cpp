// Scientific Ways

#include "Animation/IDAnimInstance_ThirdPerson.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

UIDAnimInstance_ThirdPerson::UIDAnimInstance_ThirdPerson()
{

}

//~ Begin Editor
#if WITH_EDITOR
void UIDAnimInstance_ThirdPerson::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& MemberPropertyName = InPropertyChangedEvent.MemberProperty->GetFName();

		if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(UIDAnimInstance_ThirdPerson, DefaultStaticAnimationData))
		{
			ResetToDefaultStaticAnimationData();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void UIDAnimInstance_ThirdPerson::NativeInitializeAnimation() // UAnimInstance
{
	Super::NativeInitializeAnimation();

	OwnerCharacter = Cast<AIDCharacter_Base>(GetOwningActor());
}
//~ End Initialize

//~ Begin Static
void UIDAnimInstance_ThirdPerson::SetStaticAnimationData(const FThirdPersonStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;

	K2_OnUpdateStaticAnimationData();
}

void UIDAnimInstance_ThirdPerson::ResetToDefaultStaticAnimationData()
{
	SetStaticAnimationData(DefaultStaticAnimationData);
}

void UIDAnimInstance_ThirdPerson::SetUseAlternativeBasePose(const bool bUseAlternative, const float InBlendTime)
{
	bUseAlternativeBasePose = bUseAlternative;

	CurrentAlternativeBasePoseBlendTime = InBlendTime;

	K2_OnUpdateUseAlternativeBasePose();
}
//~ End Static
