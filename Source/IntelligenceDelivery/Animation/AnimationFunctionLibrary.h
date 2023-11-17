// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AnimationFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAnimationFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

//~ Begin StaticData
public:
	
	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	static void SetCharacterStaticAnimationData(class AIDCharacter_Base* InCharacter, const class UWeaponDataAsset* InWeaponAsset);

	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic, meta = (AutoCreateRefTerm = "InItemName"))
	static void SetCharacterDefaultStaticAnimationData(class AIDCharacter_Base* InCharacter, const FFirstPersonStaticAnimationData& InFirstPersonStaticAnimationData, const FThirdPersonStaticAnimationData& InThirdPersonStaticAnimationData, const bool bInApplyDefaultStaticAnimationData);
	
	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterHolsterStaticAnimationData(class AIDCharacter_Base* InCharacter, const bool bInUseHolster, const float InBlendTime, const bool bInFirstPerson = true, const bool bInThirdPerson = true);

	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterAlternativeBasePose(class AIDCharacter_Base* InCharacter, const bool bInUseAlternative, const float InBlendTime, const bool bInFirstPerson = true, const bool bInThirdPerson = true);

	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterEnableIdleAnimation(class AIDCharacter_Base* InCharacter, const bool bInEnable, const bool bInFirstPerson = true, const bool bInThirdPerson = true);
//~ End StaticData

//~ Begin Cached
public:
	static const FName DefaultGroupName;
//~ End Cached
};
