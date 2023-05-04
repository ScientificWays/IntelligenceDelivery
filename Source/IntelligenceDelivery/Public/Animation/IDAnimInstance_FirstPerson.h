// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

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
	
#if WITH_EDITORONLY_DATA
	//virtual bool PCV_ShouldWarnAboutNodesNotUsingFastPath() const override { return true; } // UAnimInstance
	//virtual bool PCV_ShouldNotifyAboutNodesNotUsingFastPath() const override { return true; } // UAnimInstance
#endif // WITH_EDITORONLY_DATA
//~ End Editor

//~ Begin Initialize
protected:
	virtual void NativeInitializeAnimation() override; // UAnimInstance
//~ End Initialize
	
//~ Begin Static
public:
	void SetStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData);
	void ResetToDefaultStaticAnimationData();
	void SetUseAlternativeBasePose(const bool bUseAlternative, const float InBlendTime);
	void SetEnableIdleAnimation(const bool bEnableIdle);
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateStaticAnimationData"))
	void K2_OnUpdateStaticAnimationData();
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateUseAlternativeBasePose"))
	void K2_OnUpdateUseAlternativeBasePose();
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateEnableIdleAnimation"))
	void K2_OnUpdateEnableIdleAnimation();
	
protected:

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	FFirstPersonStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	FFirstPersonStaticAnimationData DefaultStaticAnimationData;

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	bool bUseAlternativeBasePose;

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	float CurrentAlternativeBasePoseBlendTime;

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	bool bEnableIdleAnimation;
//~ End Static

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDCharacter_Base> OwnerCharacter;
//~ End Cached
};
