// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/GameplayTypes.h"

#include "IDAnimInstance_FirstPerson.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_FirstPerson : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_FirstPerson();
	
//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor
	
//~ Begin Initialize
protected:
	virtual void NativeInitializeAnimation() override; // UAnimInstance
//~ End Initialize
	
//~ Begin Static
public:

	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData) { CurrentStaticAnimationData = InStaticAnimationData; }

	UFUNCTION(Category = "Static", BlueprintCallable)
	void ResetToDefaultStaticAnimationData() { CurrentStaticAnimationData = DefaultStaticAnimationData; }
	
	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetUseAlternativeBasePose(const bool bUseAlternative, const float InBlendTime) { bUseAlternativeBasePose = bUseAlternative; CurrentAlternativeBasePoseBlendTime = InBlendTime; }
	
	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetEnableIdleAnimation(const bool bEnable) { bEnableIdleAnimation = bEnable; }

protected:

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	FFirstPersonStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	FFirstPersonStaticAnimationData DefaultStaticAnimationData;

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	bool bUseAlternativeBasePose;

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	float CurrentAlternativeBasePoseBlendTime;

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	bool bEnableIdleAnimation;
//~ End Static

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDCharacter_Base> OwnerCharacter;
//~ End Cached
};
