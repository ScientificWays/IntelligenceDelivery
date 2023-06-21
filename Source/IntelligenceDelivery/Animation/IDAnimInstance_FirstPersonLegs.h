// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/IDAnimInstance_Base.h"

#include "IDAnimInstance_FirstPersonLegs.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_FirstPersonLegs : public UIDAnimInstance_Base
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_FirstPersonLegs();

//~ Begin Static
public:

	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetIncapped(const bool InValue);
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateIncapped"))
	void K2_OnUpdateIncapped();

protected:

	UPROPERTY(Category = "Static", EditAnywhere, BlueprintReadOnly)
	bool bIncapped;
//~ End Static
};
