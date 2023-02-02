// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/GameplayTypes.h"

#include "IDAnimInstance_ThirdPerson.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_ThirdPerson : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_ThirdPerson();
	
//~ Begin Static
public:

	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetStaticAnimationData(const FThirdPersonStaticAnimationData& InStaticAnimationData) { CurrentStaticAnimationData = InStaticAnimationData; }

	UFUNCTION(Category = "Static", BlueprintCallable)
	void ResetToDefaultStaticAnimationData() { CurrentStaticAnimationData = DefaultStaticAnimationData; }

protected:

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	FThirdPersonStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	FThirdPersonStaticAnimationData DefaultStaticAnimationData;
//~ End Static
	
//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor
};
