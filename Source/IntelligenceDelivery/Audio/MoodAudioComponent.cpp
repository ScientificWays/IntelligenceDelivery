// Scientific Ways

#include "Audio/MoodAudioComponent.h"

FName UMoodAudioComponent::MoodQuartzClockName = TEXT("MoodQuartzClock");

UMoodAudioComponent::UMoodAudioComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;

	bCanPlayMultipleInstances = true;
	CurrentMoodValue = -1.0f;
}

//~ Begin Editor
#if WITH_EDITOR
void UMoodAudioComponent::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		//if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, bDelayedRotation))
		{
			
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void UMoodAudioComponent::OnRegister() // UActorComponent
{
	Super::OnRegister();

	
}

void UMoodAudioComponent::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	OnAudioFinished.AddDynamic(this, &UMoodAudioComponent::OnAudioFinishedCallback);
	OnPlayQuantizedDelegate.BindDynamic(this, &UMoodAudioComponent::OnPlayQuantizedCallback);
}

void UMoodAudioComponent::EndPlay(EEndPlayReason::Type InReason) // UActorComponent
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(PeriodicPlayHandle);
	}
	Super::EndPlay(InReason);
}
//~ End Initialize

//~ Begin Update
void UMoodAudioComponent::OnAudioFinishedCallback()
{
	UWorld* World = GetWorld();

	if (World == nullptr)
	{
		UE_LOG(LogAudio, Error, TEXT("UMoodAudioComponent::OnAudioFinishedCallback() World is nullptr!"));
		return;
	}
	if (CurrentData.bPeriodic)
	{
		float Delay = FMath::RandRange(CurrentData.PeriodMinMax.X, CurrentData.PeriodMinMax.Y);
		World->GetTimerManager().SetTimer(PeriodicPlayHandle, this, &UMoodAudioComponent::RestartPeriodicSound, Delay, false);
	}
}

void UMoodAudioComponent::RestartPeriodicSound()
{
	Play();
}
//~ End Update

//~ Begin Mood
void UMoodAudioComponent::ApplyMoodSoundData(const float InMoodValue, const FMoodSoundData& InMoodSoundData, const bool bInUpdateIfSameMoodValue)
{
	UWorld* World = GetWorld();

	if (World == nullptr)
	{
		UE_LOG(LogAudio, Error, TEXT("UMoodAudioComponent::ApplyMoodSoundData() World is nullptr!"));
		return;
	}
	if (InMoodSoundData.MetaSound == nullptr)
	{
		UE_LOG(LogAudio, Error, TEXT("UMoodAudioComponent::ApplyMoodSoundData() called with InMoodSoundData->MetaSound == nullptr!"));
		return;
	}
	if (!bInUpdateIfSameMoodValue && CurrentMoodValue == InMoodValue)
	{
		return;
	}
	CurrentMoodValue = InMoodValue;
	CurrentData = InMoodSoundData;

	UQuartzSubsystem* QuartzSubsystem = UQuartzSubsystem::Get(World);

	if (!QuartzSubsystem || !QuartzSubsystem->IsQuartzEnabled())
	{
		UE_LOG(LogAudio, Error, TEXT("UMoodAudioComponent::ApplyMoodSoundData() QuartzSubsystem is not available!"));
		return;
	}
	if (GetPlayState() != EAudioComponentPlayState::FadingOut || GetPlayState() != EAudioComponentPlayState::Stopped)
	{
		if (QuartzClockHandle)
		{
			float BarDuration = QuartzClockHandle->GetDurationOfQuantizationTypeInSeconds(World, EQuartzCommandQuantization::Bar);
			float BarTimeLeft = BarDuration * (1.0f - QuartzClockHandle->GetBeatProgressPercent(EQuartzCommandQuantization::Bar));

			//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, FString::Printf(TEXT("Bar time left: %.3f"), BarTimeLeft));
			StopDelayed(BarTimeLeft);
		}
		else
		{
			Stop();
		}
	}
	SetSound(CurrentData.MetaSound);

	if (QuartzClockHandle)
	{
		FQuartzQuantizationBoundary QuartzBoundary;
		QuartzBoundary.Quantization = EQuartzCommandQuantization::Bar;

		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, FString::Printf(TEXT("Queue new piece at %.3f"), GetWorld()->GetTimeSeconds()));
		
		PlayQuantized(
			World,
			QuartzClockHandle,
			QuartzBoundary,
			OnPlayQuantizedDelegate,
			0.0f,
			/*CurrentData.CrossFadeDuration*/0.0f,
			1.0f,
			/*CurrentData.CrossFadeCurve*/EAudioFaderCurve::Linear
		);
	}
	else
	{
		FadeIn(CurrentData.CrossFadeDuration, 1.0f, 0.0f, CurrentData.CrossFadeCurve);

		UpdateQuartzClock();
		ensure(QuartzClockHandle);
	}
}

void UMoodAudioComponent::OnPlayQuantizedCallback(EQuartzCommandDelegateSubType InEventType, FName InName)
{
	if (InEventType == EQuartzCommandDelegateSubType::CommandOnQueued)
	{
		
	}
	else if (InEventType == EQuartzCommandDelegateSubType::CommandOnStarted)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, FString::Printf(TEXT("Play new piece at %.3f"), GetWorld()->GetTimeSeconds()));
		UpdateQuartzClock();
	}
}

void UMoodAudioComponent::UpdateQuartzClock()
{
	UWorld* World = GetWorld();
	ensure(World);

	bool bQuartzEnabled = false;
	UQuartzSubsystem* QuartzSubsystem = UQuartzSubsystem::Get(World);

	if (QuartzSubsystem && QuartzSubsystem->IsQuartzEnabled())
	{
		QuartzClockHandle = QuartzSubsystem->CreateNewClock(World, MoodQuartzClockName, CurrentData.ClockSettings, true);

		FQuartzQuantizationBoundary QuartzBoundary;
		QuartzBoundary.bResetClockOnQueued = true;

		FOnQuartzCommandEventBP Delegate;

		QuartzClockHandle->SetBeatsPerMinute(World, QuartzBoundary, Delegate, QuartzClockHandle, CurrentData.ClockBeatsPerMinute);
		QuartzClockHandle->StartClock(World, QuartzClockHandle);
	}
}
//~ End Mood
