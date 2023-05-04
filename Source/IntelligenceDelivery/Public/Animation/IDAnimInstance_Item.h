// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "IDAnimInstance_Item.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_Item : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_Item();
	
//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Static
public:

	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetStaticAnimationData(const FItemStaticAnimationData& InStaticAnimationData) { CurrentStaticAnimationData = InStaticAnimationData; }

	UFUNCTION(Category = "Static", BlueprintCallable)
	void ResetToDefaultStaticAnimationData() { CurrentStaticAnimationData = DefaultStaticAnimationData; }
	
	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetUseAlternativeBasePose(const bool bUseAlternative, const float InBlendTime) { bUseAlternativeBasePose = bUseAlternative; CurrentAlternativeBasePoseBlendTime = InBlendTime; }

protected:

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	FItemStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	FItemStaticAnimationData DefaultStaticAnimationData;

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	bool bUseAlternativeBasePose;

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	float CurrentAlternativeBasePoseBlendTime;
//~ End Static
};
