// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Animation.generated.h"

USTRUCT(BlueprintType)
struct FWeaponStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> AlternativeBasePose = nullptr;

	bool IsValid() const { return BasePose && AlternativeBasePose; }
	static const FWeaponStaticAnimationData None;
};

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

	bool IsValid() const { return BasePose && AlternativeBasePose; }
	static const FFirstPersonStaticAnimationData None;
};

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

	bool IsValid() const { return UpperBodyIdle && UpperBodyAimOffset && UpperBodyAlternativeAimOffset; }
	static const FThirdPersonStaticAnimationData None;
};

USTRUCT(BlueprintType)
struct FBuildingStaticAnimationData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Static", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UAnimSequence> BasePose = nullptr;

	bool IsValid() const { return (bool)BasePose; }
	static const FBuildingStaticAnimationData None;
};

USTRUCT(BlueprintType)
struct INTELLIGENCEDELIVERY_API FCharacterMontageData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite, meta = (DisplayName = "FP: Character Montage"))
	TObjectPtr<UAnimMontage> FirstPersonMontage = nullptr;

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite, meta = (DisplayName = "FP: Weapon Montage"))
	TObjectPtr<UAnimMontage> FirstPersonActiveWeaponMontage = nullptr;

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite, meta = (DisplayName = "TP: Character Montage"))
	TObjectPtr<UAnimMontage> ThirdPersonMontage = nullptr;
	
	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite, meta = (DisplayName = "TP: Weapon Montage"))
	TObjectPtr<UAnimMontage> ThirdPersonActiveWeaponMontage = nullptr;

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	int32 TimingMontageIndex = 0;

	UPROPERTY(Category = "Shake", EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UCameraShakeBase> FirstPersonCameraShake = nullptr;

	UPROPERTY(Category = "Time", EditAnywhere, BlueprintReadWrite)
	float TimeMul = 1.0f;

	FORCEINLINE UAnimMontage* GetRelevantTimingMontage() const;
};

USTRUCT(BlueprintType)
struct INTELLIGENCEDELIVERY_API FBuildingMontageData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Montage", EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> MeshMontage = nullptr;

	UPROPERTY(Category = "Time", EditAnywhere, BlueprintReadWrite)
	float TimeMul = 1.0f;

	FORCEINLINE UAnimMontage* GetRelevantTimingMontage() const;
};
