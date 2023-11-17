// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/IDAnimInstance_Base.h"

#include "IDAnimInstance_Weapon.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_Weapon : public UIDAnimInstance_Base
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_Weapon();
	
//~ Begin Static
public:
	virtual void ResetToDefaultStaticAnimationData() override { SetStaticAnimationData(DefaultStaticAnimationData); }
	void SetStaticAnimationData(const FWeaponStaticAnimationData& InStaticAnimationData);
protected:

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	FWeaponStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	FWeaponStaticAnimationData DefaultStaticAnimationData;
//~ End Static
};
