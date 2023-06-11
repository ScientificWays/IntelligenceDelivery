// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/IDAnimInstance_Base.h"

#include "IDAnimInstance_Item.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_Item : public UIDAnimInstance_Base
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_Item();
	
//~ Begin Static
public:
	virtual void ResetToDefaultStaticAnimationData() override { SetStaticAnimationData(DefaultStaticAnimationData); }
	void SetStaticAnimationData(const FItemStaticAnimationData& InStaticAnimationData);
protected:

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	FItemStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	FItemStaticAnimationData DefaultStaticAnimationData;
//~ End Static
};
