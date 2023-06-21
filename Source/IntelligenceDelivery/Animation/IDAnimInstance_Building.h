// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Animation/Types_Animation.h"

#include "IDAnimInstance_Building.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDAnimInstance_Building : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	UIDAnimInstance_Building();
	
//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Static
public:
	
	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetStaticAnimationData(const FBuildingStaticAnimationData& InStaticAnimationData);
	
	UFUNCTION(Category = "Static", BlueprintCallable)
	void SetDefaultStaticAnimationData(const FBuildingStaticAnimationData& InStaticAnimationData);

	UFUNCTION(Category = "Static", BlueprintCallable)
	void ResetToDefaultStaticAnimationData() { SetStaticAnimationData(DefaultStaticAnimationData); }
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateStaticAnimationData"))
	void K2_OnUpdateStaticAnimationData();
	
	UFUNCTION(Category = "Static", BlueprintImplementableEvent, meta = (DisplayName = "OnUpdateStaticAnimationData"))
	void K2_OnUpdateDefaultStaticAnimationData();
	
protected:

	UPROPERTY(Category = "Static", BlueprintReadOnly)
	FBuildingStaticAnimationData CurrentStaticAnimationData;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	FBuildingStaticAnimationData DefaultStaticAnimationData;
//~ End Static
};
