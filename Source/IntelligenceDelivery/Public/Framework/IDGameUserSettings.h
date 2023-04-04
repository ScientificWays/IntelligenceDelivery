// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/DelegateTypes.h"
#include "Framework/FrameworkTypes.h"

#include "IDGameUserSettings.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class INTELLIGENCEDELIVERY_API UIDGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:

	UIDGameUserSettings();
	
//~ Begin General
public:
	virtual void SetToDefaults() override; // UGameUserSettings
	virtual void ApplyNonResolutionSettings() override; // UGameUserSettings
	
	UFUNCTION(Category = "General", BlueprintCallable, BlueprintPure)
	static UIDGameUserSettings* GetIDGameUserSettings();

	UFUNCTION(Category = "General", BlueprintCallable)
	void ApplyAudioSettings();

	UFUNCTION(Category = "General", BlueprintCallable, meta = (AutoCreateRefTerm = "InSetting, InValue"))
	void TrySetFromName(const FName& InSetting, const FString& InValue);
	
	UPROPERTY(Category = "General", BlueprintAssignable)
	FDefaultEventSignature OnSetFromName;
//~ End General

//~ Begin Lobby
public:
	
	UFUNCTION(Category = "Lobby", BlueprintCallable, meta = (GetByRef))
	const FLobbySettings& GetLobbyCreateSettings() const { return LobbyCreateSettings; }

	UFUNCTION(Category = "Lobby", BlueprintCallable)
	void SetLobbyCreateSettings(const FLobbySettings& InSettings) { LobbyCreateSettings = InSettings; }

protected:

	UPROPERTY(Config)
	FLobbySettings LobbyCreateSettings;
//~ End Lobby

//~ Begin Resolution
public:

	UFUNCTION(Category = "Resolution", BlueprintCallable, BlueprintPure)
	void GetDesktopResolutionInverted(double& OutX, double& OutY);
	
	UFUNCTION(Category = "Resolution", BlueprintCallable)
	EAspectRatioType GetAspectRatio() const;
	
	UFUNCTION(Category = "Resolution", BlueprintCallable)
	void SetAspectRatio(EAspectRatioType InAspectRatio);
	
	UFUNCTION(Category = "Resolution", BlueprintCallable)
	TArray<FIntPoint> GetResolutionArray() const;
	
protected:

	UPROPERTY(Config)
	EAspectRatioType AspectRatio;
//~ End Resolution

//~ Begin Audio
public:

	UFUNCTION(Category = "Audio", BlueprintCallable, BlueprintPure)
	float GetMasterVolume() { return MasterVolume; }
	
	UFUNCTION(Category = "Audio", BlueprintCallable, BlueprintPure)
	float GetGameVolume() { return GameVolume; }
	
	UFUNCTION(Category = "Audio", BlueprintCallable, BlueprintPure)
	float GetMusicVolume() { return MusicVolume; }
	
	UFUNCTION(Category = "Audio", BlueprintCallable, BlueprintPure)
	float GetUIVolume() { return UIVolume; }
	
	UFUNCTION(Category = "Audio", BlueprintCallable, BlueprintPure)
	float GetMediaVolume() { return MediaVolume; }
	
	UFUNCTION(Category = "Audio", BlueprintCallable, BlueprintPure)
	float GetVOIPVolume() { return VOIPVolume; }
	
	UFUNCTION(Category = "Audio", BlueprintCallable)
	void SetMasterVolume(float InVolume);

	UFUNCTION(Category = Resolution, BlueprintCallable)
	void SetGameVolume(float InVolume);

	UFUNCTION(Category = "Audio", BlueprintCallable)
	void SetMusicVolume(float InVolume);

	UFUNCTION(Category = "Audio", BlueprintCallable)
	void SetUIVolume(float InVolume);

	UFUNCTION(Category = "Audio", BlueprintCallable)
	void SetMediaVolume(float InVolume);
	
	UFUNCTION(Category = "Audio", BlueprintCallable)
	void SetVOIPVolume(float InVolume);

protected:
	
	UPROPERTY(Category = "Audio", EditDefaultsOnly, BlueprintReadOnly)
	class USoundMix* MasterSoundMix;

	UPROPERTY(Category = "Audio", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class USoundClass> MasterSoundClass;

	UPROPERTY(Category = "Audio", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class USoundClass> GameSoundClass;

	UPROPERTY(Category = "Audio", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class USoundClass> MusicSoundClass;

	UPROPERTY(Category = "Audio", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class USoundClass> UISoundClass;

	UPROPERTY(Category = "Audio", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class USoundClass> MediaSoundClass;
	
	UPROPERTY(Category = "Audio", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class USoundClass> VOIPSoundClass;

	UPROPERTY(Config)
	float MasterVolume;

	UPROPERTY(Config)
	float GameVolume;

	UPROPERTY(Config)
	float MusicVolume;

	UPROPERTY(Config)
	float UIVolume;

	UPROPERTY(Config)
	float MediaVolume;

	UPROPERTY(Config)
	float VOIPVolume;
//~ End Audio
};
