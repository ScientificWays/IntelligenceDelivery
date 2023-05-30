// Scientific Ways

#include "Animation/IDAnimInstance_Base.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

UIDAnimInstance_Base::UIDAnimInstance_Base()
{
	bUseHolsterStaticAnimationData = false;

	CurrentHolsterStaticAnimationDataBlendTime = 0.1f;

	bUseAlternativeBasePose = false;

	CurrentAlternativeBasePoseBlendTime = 0.1f;

	bEnableIdleAnimation = true;
}

//~ Begin Editor
#if WITH_EDITOR
void UIDAnimInstance_Base::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == FName(TEXT("DefaultStaticAnimationData")))
		{
			ResetToDefaultStaticAnimationData();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void UIDAnimInstance_Base::NativeInitializeAnimation() // UAnimInstance
{
	Super::NativeInitializeAnimation();

	OwnerCharacter = Cast<AIDCharacter_Base>(GetOwningActor());
}
//~ End Initialize

//~ Begin Static
void UIDAnimInstance_Base::SetUseHolsterStaticAnimationData(const bool bUseHolster, const float InBlendTime)
{
	bUseHolsterStaticAnimationData = bUseHolster;

	CurrentHolsterStaticAnimationDataBlendTime = InBlendTime;

	K2_OnUpdateUseHolsterStaticAnimationData();
}

void UIDAnimInstance_Base::SetUseAlternativeBasePose(const bool bUseAlternative, const float InBlendTime)
{
	bUseAlternativeBasePose = bUseAlternative;

	CurrentAlternativeBasePoseBlendTime = InBlendTime;

	K2_OnUpdateUseAlternativeBasePose();
}

void UIDAnimInstance_Base::SetEnableIdleAnimation(const bool bEnable)
{
	bEnableIdleAnimation = bEnable;

	K2_OnUpdateEnableIdleAnimation();
}
//~ End Static
