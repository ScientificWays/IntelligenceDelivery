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

//~ Begin Static
public:
	
	UFUNCTION(Category = "Static", BlueprintCallable, BlueprintCosmetic)
	static void SetCharacterStaticAnimationData(class AIDCharacter_Base* InCharacter, const FName& InItemName);
	static void SetCharacterStaticAnimationData(class AIDCharacter_Base* InCharacter, const struct FItemData* InItemData);
	
	UFUNCTION(Category = "Static", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterHolsterStaticAnimationData(class AIDCharacter_Base* InCharacter, const bool bUseHolster, const float InBlendTime, const bool bFirstPerson = true, const bool bThirdPerson = true);

	UFUNCTION(Category = "Static", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterAlternativeBasePose(class AIDCharacter_Base* InCharacter, const bool bUseAlternative, const float InBlendTime, const bool bFirstPerson = true, const bool bThirdPerson = true);

	UFUNCTION(Category = "Static", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterEnableIdleAnimation(class AIDCharacter_Base* InCharacter, const bool bEnable, const bool bFirstPerson = true, const bool bThirdPerson = true);
	
	UFUNCTION(Category = "Static", BlueprintCallable, BlueprintCosmetic)
	static void ToggleCharacterHideUpperBody(class AIDCharacter_Base* InCharacter, const bool bHide);
//~ End Static
};
