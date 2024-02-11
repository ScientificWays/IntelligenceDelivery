// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Audio/Types_Audio.h"

#include "MoodAudioComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UMoodAudioComponent : public UAudioComponent
{
	GENERATED_BODY()

public:

	UMoodAudioComponent();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void OnRegister() override; // UActorComponent
	virtual void BeginPlay() override; // UActorComponent
	virtual void EndPlay(EEndPlayReason::Type InReason) override; // UActorComponent
//~ End Initialize

//~ Begin Update
protected:

	UFUNCTION()
	void OnAudioFinishedCallback();

	void RestartPeriodicSound();

	FTimerHandle PeriodicPlayHandle;
//~ End Update

//~ Begin Mood
public:

	UFUNCTION(Category = "Mood", BlueprintCallable)
	UQuartzClockHandle* GetQuartzClockHandle() const { return QuartzClockHandle; }

	UFUNCTION(Category = "Mood", BlueprintCallable)
	const FName& GetQuartzClockName() const { return MoodQuartzClockName; }

	UFUNCTION(Category = "Mood", BlueprintCallable)
	void ApplyMoodSoundData(const float InMoodValue, const FMoodSoundData& InMoodSoundData, const bool bInUpdateIfSameMoodValue = false);

	static FName MoodQuartzClockName;
protected:

	UFUNCTION()
	void OnPlayQuantizedCallback(EQuartzCommandDelegateSubType InEventType, FName InName);

	void UpdateQuartzClock();

	UPROPERTY()
	FOnQuartzCommandEventBP OnPlayQuantizedDelegate;

	UPROPERTY()
	UQuartzClockHandle* QuartzClockHandle;

	UPROPERTY(Category = "Mood", BlueprintReadOnly)
	float CurrentMoodValue;

	UPROPERTY(Category = "Mood", BlueprintReadOnly, meta = (DisplayName = "CurrentMoodSoundData"))
	FMoodSoundData CurrentData;
//~ End Mood
};
