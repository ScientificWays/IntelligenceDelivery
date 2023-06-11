// Scientific Ways

#include "Framework/IDGameUserSettings.h"

#include "AudioDevice.h"

#include "Framework/Types_Framework.h"

DEFINE_LOG_CATEGORY(LogIDGameUserSettings);

UIDGameUserSettings::UIDGameUserSettings()
{

}

UIDGameUserSettings* UIDGameUserSettings::GetIDGameUserSettings()
{
	return Cast<UIDGameUserSettings>(GEngine->GetGameUserSettings());
}

//~ Begin General
void UIDGameUserSettings::SetToDefaults()
{
	Super::SetToDefaults();
	
//~ Begin Session
	DefaultSessionSettings = FIDSessionSettings();
//~ End Session

//~ Begin Resolution
	double RealAspectRatio = (double)DesiredScreenWidth / (double)DesiredScreenHeight;

	if (FMath::IsNearlyEqual(RealAspectRatio, 1.0 / 1.0, 0.1))
	{
		AspectRatio = EAspectRatioType::Square;
	}
	else if (FMath::IsNearlyEqual(RealAspectRatio, 4.0 / 3.0, 0.1))
	{
		AspectRatio = EAspectRatioType::FourThree;
	}
	else if (FMath::IsNearlyEqual(RealAspectRatio, 16.0 / 9.0, 0.1))
	{
		AspectRatio = EAspectRatioType::SixteenNine;
	}
	else if (FMath::IsNearlyEqual(RealAspectRatio, 16.0 / 10.0, 0.1))
	{
		AspectRatio = EAspectRatioType::SixteenTen;
	}
	else
	{
		DesiredScreenWidth = 1280;
		DesiredScreenHeight = 720;

		AspectRatio = EAspectRatioType::SixteenNine;
	}
//~ End Resolution

//~ Begin Audio
	MasterVolume = 1.0f;
	GameVolume = 1.0f;
	MusicVolume = 1.0f;
	UIVolume = 1.0f;
	MediaVolume = 1.0f;
	VOIPVolume = 1.0f;
//~ End Audio
}

void UIDGameUserSettings::ApplyNonResolutionSettings()
{
	Super::ApplyNonResolutionSettings();

	//ApplyAudioSettings(UGameInstanceSubsystem::GetGameInstance());
}

void UIDGameUserSettings::ApplyAudioSettings(const UObject* InWorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(InWorldContextObject, EGetWorldErrorMode::LogAndReturnNull);

	if (World == nullptr)
	{
		UE_LOG(LogIDGameUserSettings, Error, TEXT("UIDGameUserSettings::ApplyAudioSettings() World == nullptr"));
		return;
	}
	if (FAudioDeviceHandle AudioDevice = World->GetAudioDevice())
	{
		AudioDevice->SetSoundMixClassOverride(MasterSoundMix, MasterSoundClass, MasterVolume, 1.0f, 1.0f, false);
		AudioDevice->SetSoundMixClassOverride(MasterSoundMix, GameSoundClass, GameVolume, 1.0f, 1.0f, false);
		AudioDevice->SetSoundMixClassOverride(MasterSoundMix, MusicSoundClass, MusicVolume, 1.0f, 1.0f, false);
		AudioDevice->SetSoundMixClassOverride(MasterSoundMix, UISoundClass, UIVolume, 1.0f, 1.0f, false);
		AudioDevice->SetSoundMixClassOverride(MasterSoundMix, MediaSoundClass, MediaVolume, 1.0f, 1.0f, false);
	}
}

void UIDGameUserSettings::TrySetFromName(const FName& InSetting, const FString& InValue)
{
	if (InSetting == TEXT("AspectRatio"))
	{
		if (InValue == TEXT("1x1"))
		{
			SetAspectRatio(EAspectRatioType::Square);
		}
		else if (InValue == TEXT("4x3"))
		{
			SetAspectRatio(EAspectRatioType::FourThree);
		}
		else if (InValue == TEXT("16x9"))
		{
			SetAspectRatio(EAspectRatioType::SixteenNine);
		}
		else if (InValue == TEXT("16x10"))
		{
			SetAspectRatio(EAspectRatioType::SixteenTen);
		}
	}
	else if (InSetting == TEXT("Resolution"))
	{
		TArray<FString> ParsedData;

		InValue.ParseIntoArray(ParsedData, TEXT("x"));

		if (ParsedData.Num() == 2)
		{
			int32 ParsedWidth = FCString::Atoi(*ParsedData[0]);
			int32 ParsedHeght = FCString::Atoi(*ParsedData[1]);

			SetScreenResolution({ ParsedWidth, ParsedHeght });
		}
	}
	else if (InSetting == TEXT("Window"))
	{
		if (InValue == TEXT("Full"))
		{
			SetFullscreenMode(EWindowMode::Fullscreen);
		}
		else if (InValue == TEXT("WinFull"))
		{
			SetFullscreenMode(EWindowMode::WindowedFullscreen);
		}
		else if (InValue == TEXT("Win"))
		{
			SetFullscreenMode(EWindowMode::Windowed);
		}
	}
	else if (InSetting == TEXT("Framerate"))
	{
		float ParsedFrameRateLimit = FCString::Atof(*InValue);

		SetFrameRateLimit(ParsedFrameRateLimit);
	}
	else if (InSetting == TEXT("VSync"))
	{
		SetVSyncEnabled(InValue == TEXT("1"));
	}
	else if (InSetting == TEXT("Overall"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetOverallScalabilityLevel(ParsedValue);
	}
	else if (InSetting == TEXT("Distance"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetViewDistanceQuality(ParsedValue);
	}
	else if (InSetting == TEXT("Shadow"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetShadowQuality(ParsedValue);
	}
	else if (InSetting == TEXT("GI"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetGlobalIlluminationQuality(ParsedValue);
	}
	else if (InSetting == TEXT("Reflection"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetReflectionQuality(ParsedValue);
	}
	else if (InSetting == TEXT("AA"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetAntiAliasingQuality(ParsedValue);
	}
	else if (InSetting == TEXT("Texture"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetTextureQuality(ParsedValue);
	}
	else if (InSetting == TEXT("FX"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetVisualEffectQuality(ParsedValue);
	}
	else if (InSetting == TEXT("PP"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetPostProcessingQuality(ParsedValue);
	}
	else if (InSetting == TEXT("Foliage"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetFoliageQuality(ParsedValue);
	}
	else if (InSetting == TEXT("Shading"))
	{
		int32 ParsedValue = FCString::Atoi(*InValue);

		SetShadingQuality(ParsedValue);
	}
	OnSetFromName.Broadcast();
}
//~ End General

//~ Begin Resolution
void UIDGameUserSettings::GetDesktopResolutionInverted(double& OutX, double& OutY)
{
	FIntPoint DesktopResolution = GetDesktopResolution();

	OutX = 1.0 / (double)DesktopResolution.X;
	OutY = 1.0 / (double)DesktopResolution.Y;
}

EAspectRatioType UIDGameUserSettings::GetAspectRatio() const
{
	return AspectRatio;
}

void UIDGameUserSettings::SetAspectRatio(EAspectRatioType InAspectRatio)
{
	AspectRatio = InAspectRatio;

	SetScreenResolution(GetResolutionArray()[0]);
}

TArray<FIntPoint> UIDGameUserSettings::GetResolutionArray() const
{
	TArray<FIntPoint> OutArray;

	switch (AspectRatio)
	{
		case EAspectRatioType::Square:
		{
			OutArray = {
				{ 400, 400 },
				{ 600, 600 },
				{ 800, 800 },
				{ 1000, 1000 },
				{ 1200, 1200 },
				{ 1400, 1400 }
			};
			
			break;
		}
		case EAspectRatioType::FourThree:
		{
			OutArray = {
				{ 640, 480 },
				{ 800, 600 },
				{ 960, 720 },
				{ 1024, 768 },
				{ 1280, 960 },
				{ 1400, 1050 },
				{ 1440, 1080 },
				{ 1600, 1200 },
				{ 1856, 1392 },
				{ 1920, 1440 },
				{ 2048, 1536 }
			};
			
			break;
		}
		case EAspectRatioType::SixteenNine:
		{
			OutArray = {
				{ 1024, 576 },
				{ 1152, 648 },
				{ 1280, 720 },
				{ 1366, 768 },
				{ 1600, 900 },
				{ 1920, 1080 },
				{ 2560, 1440 },
				{ 3840, 2160 }
			};
			
			break;
		}
		case EAspectRatioType::SixteenTen:
		{
			OutArray = {
				{1280, 800},
				{1440, 900},
				{1680, 1050},
				{1920, 1200},
				{2560, 1600}
			};
			
			break;
		}
	}
	return OutArray;
}
//~ End Resolution

//~ Begin Audio
void UIDGameUserSettings::SetMasterVolume(float InVolume)
{
	MasterVolume = InVolume;
}

void UIDGameUserSettings::SetGameVolume(float InVolume)
{
	GameVolume = InVolume;
}

void UIDGameUserSettings::SetMusicVolume(float InVolume)
{
	MusicVolume = InVolume;
}

void UIDGameUserSettings::SetUIVolume(float InVolume)
{
	UIVolume = InVolume;
}

void UIDGameUserSettings::SetMediaVolume(float InVolume)
{
	MediaVolume = InVolume;
}

void UIDGameUserSettings::SetVOIPVolume(float InVolume)
{
	VOIPVolume = InVolume;
}
//~ End Audio
