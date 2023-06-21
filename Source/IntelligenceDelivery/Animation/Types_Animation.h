// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Animation.generated.h"

USTRUCT(BlueprintType)
struct FItemStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> AlternativeBasePose = nullptr;
};

namespace FDefaultItemStaticAnimationData
{
	static const FItemStaticAnimationData None = FItemStaticAnimationData();
}

USTRUCT(BlueprintType)
struct FFirstPersonStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Base pose", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;
	
	UPROPERTY(Category = "Base pose", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	bool bBasePosePitchIK = true;
	
	UPROPERTY(Category = "Base pose", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bBasePosePitchIK", ClampMin = "0.0"))
	float BasePosePitchIKScale = 0.05f;
	
	UPROPERTY(Category = "Alternative base pose", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> AlternativeBasePose = nullptr;
	
	UPROPERTY(Category = "Alternative base pose", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0.0"))
	bool bAlternativeBasePosePitchIK = false;
	
	UPROPERTY(Category = "Alternative base pose", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bAlternativeBasePosePitchIK", ClampMin = "0.0"))
	float AlternativeBasePosePitchIKScale = 0.05f;
};

namespace FDefaultFirstPersonStaticAnimationData
{
	static const FFirstPersonStaticAnimationData None = FFirstPersonStaticAnimationData();
}

USTRUCT(BlueprintType)
struct FThirdPersonStaticAnimationData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "UpperBody", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> UpperBodyIdle = nullptr;

	UPROPERTY(Category = "UpperBody", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAimOffsetBlendSpace> UpperBodyAimOffset = nullptr;

	UPROPERTY(Category = "UpperBody", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAimOffsetBlendSpace> UpperBodyAlternativeAimOffset = nullptr;
};

namespace FDefaultThirdPersonStaticAnimationData
{
	static const FThirdPersonStaticAnimationData None = FThirdPersonStaticAnimationData();
}

USTRUCT(BlueprintType)
struct FBuildingStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;
};

namespace FDefaultBuildingStaticAnimationData
{
	static const FBuildingStaticAnimationData None = FBuildingStaticAnimationData();
}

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
