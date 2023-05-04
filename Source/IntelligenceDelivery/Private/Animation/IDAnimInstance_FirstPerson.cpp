// Scientific Ways

#include "Animation/IDAnimInstance_FirstPerson.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

UIDAnimInstance_FirstPerson::UIDAnimInstance_FirstPerson()
{
	bUseAlternativeBasePose = false;

	CurrentAlternativeBasePoseBlendTime = 0.1f;

	bEnableIdleAnimation = true;
}

//~ Begin Editor
#if WITH_EDITOR
void UIDAnimInstance_FirstPerson::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UIDAnimInstance_FirstPerson, DefaultStaticAnimationData))
		{
			ResetToDefaultStaticAnimationData();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void UIDAnimInstance_FirstPerson::NativeInitializeAnimation() // UAnimInstance
{
	Super::NativeInitializeAnimation();

	OwnerCharacter = Cast<AIDCharacter_Base>(GetOwningActor());
}
//~ End Initialize

//~ Begin Static
void UIDAnimInstance_FirstPerson::SetStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData)
{
	CurrentStaticAnimationData = InStaticAnimationData;

	K2_OnUpdateStaticAnimationData();
}

void UIDAnimInstance_FirstPerson::ResetToDefaultStaticAnimationData()
{
	SetStaticAnimationData(DefaultStaticAnimationData);
}

void UIDAnimInstance_FirstPerson::SetUseAlternativeBasePose(const bool bUseAlternative, const float InBlendTime)
{
	bUseAlternativeBasePose = bUseAlternative;

	CurrentAlternativeBasePoseBlendTime = InBlendTime;

	K2_OnUpdateUseAlternativeBasePose();
}

void UIDAnimInstance_FirstPerson::SetEnableIdleAnimation(const bool bEnableIdle)
{
	bEnableIdleAnimation = bEnableIdle;

	K2_OnUpdateEnableIdleAnimation();
}
//~ End Static
