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
	
	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic, meta = (AutoCreateRefTerm = "InItemName"))
	static void SetCharacterStaticAnimationData(class AIDCharacter_Base* InCharacter, const FName& InItemName);
	static void SetCharacterStaticAnimationData(class AIDCharacter_Base* InCharacter, const struct FItemData* InItemData);

	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic, meta = (AutoCreateRefTerm = "InItemName"))
	static void SetCharacterDefaultStaticAnimationData(class AIDCharacter_Base* InCharacter, const FFirstPersonStaticAnimationData& InFirstPersonStaticAnimationData, const FThirdPersonStaticAnimationData& InThirdPersonStaticAnimationData, const bool bApplyDefaultStaticAnimationData);
	
	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterHolsterStaticAnimationData(class AIDCharacter_Base* InCharacter, const bool bUseHolster, const float InBlendTime, const bool bFirstPerson = true, const bool bThirdPerson = true);

	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterAlternativeBasePose(class AIDCharacter_Base* InCharacter, const bool bUseAlternative, const float InBlendTime, const bool bFirstPerson = true, const bool bThirdPerson = true);

	UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterEnableIdleAnimation(class AIDCharacter_Base* InCharacter, const bool bEnable, const bool bFirstPerson = true, const bool bThirdPerson = true);
	
	//UFUNCTION(Category = "StaticData", BlueprintCallable, BlueprintCosmetic)
	//static void ToggleCharacterHideUpperBody(class AIDCharacter_Base* InCharacter, const bool bHide);
//~ End StaticData

//~ Begin Cached
public:
	static const FName DefaultGroupName;
//~ End Cached
};
