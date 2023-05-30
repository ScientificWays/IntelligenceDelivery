// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Animation.generated.h"

USTRUCT(BlueprintType)
struct FItemStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> AlternativeBasePose = nullptr;
};

USTRUCT(BlueprintType)
struct FFirstPersonStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Base pose", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;
	
	UPROPERTY(Category = "Base pose", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	bool bBasePosePitchIK = true;
	
	UPROPERTY(Category = "Base pose", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bBasePosePitchIK", ClampMin = "0.0"))
	float BasePosePitchIKScale = 0.05f;
	
	UPROPERTY(Category = "Alternative base pose", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> AlternativeBasePose = nullptr;
	
	UPROPERTY(Category = "Alternative base pose", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	bool bAlternativeBasePosePitchIK = false;
	
	UPROPERTY(Category = "Alternative base pose", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bAlternativeBasePosePitchIK", ClampMin = "0.0"))
	float AlternativeBasePosePitchIKScale = 0.0f;
};

USTRUCT(BlueprintType)
struct FThirdPersonStaticAnimationData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "UpperBody", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> UpperBodyIdle = nullptr;

	UPROPERTY(Category = "UpperBody", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAimOffsetBlendSpace1D> UpperBodyAimOffset = nullptr;

	UPROPERTY(Category = "UpperBody", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAimOffsetBlendSpace1D> UpperBodyAlternativeAimOffset = nullptr;
};

USTRUCT(BlueprintType)
struct FBuildingStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;
};

USTRUCT(BlueprintType)
struct FCharacterMontageData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> FirstPersonMontage = nullptr;
	
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> ThirdPersonMontage = nullptr;
	
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> FirstPersonActiveItemMontage = nullptr;
	
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> ThirdPersonActiveItemMontage = nullptr;
	
	UPROPERTY(Category = "Shake", EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UCameraShakeBase> FirstPersonCameraShake = nullptr;
};

USTRUCT(BlueprintType)
struct FBuildingMontageData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> MeshMontage = nullptr;
};
