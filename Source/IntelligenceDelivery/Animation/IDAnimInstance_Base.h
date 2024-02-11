// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "IDAnimInstance_Base.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_Base : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_Base();
	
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
	virtual void ResetToDefaultStaticAnimationData() {}
	void SetUseHolsterStaticAnimationData(const bool bUseHolster, const float InBlendTime);
	void SetUseAlternativeBasePose(const bool bUseAlternative, const float InBlendTime);
	void SetEnableIdleAnimation(const bool bEnable);
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateStaticAnimationData"))
	void BP_OnUpdateStaticAnimationData();
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateDefaultStaticAnimationData"))
	void BP_OnUpdateDefaultStaticAnimationData();
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateEnableHolsterStaticAnimationData"))
	void BP_OnUpdateUseHolsterStaticAnimationData();
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateUseAlternativeBasePose"))
	void BP_OnUpdateUseAlternativeBasePose();
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateEnableIdleAnimation"))
	void BP_OnUpdateEnableIdleAnimation();
	
protected:

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditAnywhere)
	bool bUseHolsterStaticAnimationData;
	
	UPROPERTY(Category = "Static", BlueprintReadOnly, EditAnywhere)
	float CurrentHolsterStaticAnimationDataBlendTime;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditAnywhere)
	bool bUseAlternativeBasePose;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditAnywhere)
	float CurrentAlternativeBasePoseBlendTime;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditAnywhere)
	bool bEnableIdleAnimation;
//~ End Static

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDCharacter_Base> OwnerCharacter;
//~ End Cached
};
