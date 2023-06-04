// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/IDAnimInstance_Base.h"

#include "IDAnimInstance_FirstPerson.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_FirstPerson : public UIDAnimInstance_Base
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_FirstPerson();
	
//~ Begin Static
public:
	virtual void ResetToDefaultStaticAnimationData() override { SetStaticAnimationData(DefaultStaticAnimationData); }
	void SetStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData);
	void SetDefaultStaticAnimationData(const FFirstPersonStaticAnimationData& InStaticAnimationData);
protected:

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	FFirstPersonStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	FFirstPersonStaticAnimationData DefaultStaticAnimationData;
//~ End Static
};
