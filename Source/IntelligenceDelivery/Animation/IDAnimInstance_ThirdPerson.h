// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/IDAnimInstance_Base.h"

#include "IDAnimInstance_ThirdPerson.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_ThirdPerson : public UIDAnimInstance_Base
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_ThirdPerson();
	
//~ Begin Static
public:
	virtual void ResetToDefaultStaticAnimationData() override { SetStaticAnimationData(DefaultStaticAnimationData); }
	void SetStaticAnimationData(const FThirdPersonStaticAnimationData& InStaticAnimationData);
	void SetDefaultStaticAnimationData(const FThirdPersonStaticAnimationData& InStaticAnimationData);
	//void SetHideUpperBody(const bool bHide);
	
	//UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateHideUpperBody"))
	//void BP_OnUpdateHideUpperBody();
	
protected:

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	FThirdPersonStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	FThirdPersonStaticAnimationData DefaultStaticAnimationData;
	
	//UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	//bool bHideUpperBody;
//~ End Static
};
