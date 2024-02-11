// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Audio.generated.h"

USTRUCT(BlueprintType)
struct FMoodSoundData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<UMetaSoundSource> MetaSound = nullptr;

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere)
	FQuartzClockSettings ClockSettings = FQuartzClockSettings();

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere)
	float ClockBeatsPerMinute = 60.0f;

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere)
	float CrossFadeDuration = 0.0f;

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere)
	EAudioFaderCurve CrossFadeCurve = EAudioFaderCurve::Linear;

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere)
	bool bPeriodic = false;

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere, meta = (EditCondition = "bPeriodic", EditConditionHides))
	FVector2D PeriodMinMax = FVector2D::ZeroVector;

	UPROPERTY(Category = "Mood", BlueprintReadWrite, EditAnywhere, meta = (EditCondition = "bPeriodic", EditConditionHides))
	FVector2D InitialDelayMinMax = FVector2D::ZeroVector;
};

UENUM(BlueprintType)
enum class EMoodFactorCalcType : uint8
{
	/* Override old value with new. */
	Set,
	/* Add to current value. */
	Add,
	/* Select min value between old and new. */
	Min,
	/* Select max value between old and new. */
	Max
};

USTRUCT(BlueprintType)
struct FMoodFactorData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	TObjectPtr<UCurveFloat> DecaySpeedCurve = nullptr;

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	float BonusValueIfConditionMet = 0.0f;
};

USTRUCT(BlueprintType)
struct FMoodConditionsData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	float MoodValue = 0.0f;

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	TMap<FName, float> RequiredFactorMultiplierMap = TMap<FName, float>();

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	float TargetTotalFactorsValue = 1.0f;

	UPROPERTY(Category = "Mood", EditDefaultsOnly)
	bool bInvertResult = false;
};

USTRUCT(BlueprintType)
struct FPlayerMoodData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Mood", BlueprintReadOnly)
	TMap<FName, float> FactorValueMap;
};
