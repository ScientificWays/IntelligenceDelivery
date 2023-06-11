// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Lobby.h"
#include "Framework/Types_Delegates.h"

#include "IDGameUserSettings.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogIDGameUserSettings, Log, All);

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

	UFUNCTION(Category = "General", BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	void ApplyAudioSettings(const UObject* InWorldContextObject);
	
	UFUNCTION(Category = "General", BlueprintCallable, meta = (AutoCreateRefTerm = "InSetting, InValue"))
	void TrySetFromName(const FName& InSetting, const FString& InValue);
	
	UPROPERTY(Category = "General", BlueprintAssignable)
	FDefaultEventSignature OnSetFromName;
//~ End General

//~ Begin Session
public:
	
	UFUNCTION(Category = "Session", BlueprintCallable)
	const FIDSessionSettings& GetDefaultSessionSettings() const { return DefaultSessionSettings; }
	
protected:

	UPROPERTY(Config)
	FIDSessionSettings DefaultSessionSettings;
//~ End Session

//~ Begin Progress
/*public:
	
	UFUNCTION(Category = "Progress", BlueprintCallable)
	const TSet<FName>& GetCompletedMapSet() { return CompletedMapSet; }
	
	UFUNCTION(Category = "Progress", BlueprintCallable)
	void AddToCompletedMapSet(const FName& InMapName) { CompletedMapSet.Add(InMapName); }
	
	UFUNCTION(Category = "Progress", BlueprintCallable)
	void RemoveFromCompletedMapSet(const FName& InMapName) { CompletedMapSet.Remove(InMapName); }
	
	UFUNCTION(Category = "Progress", BlueprintCallable)
	void ResetCompletedMapSet() { CompletedMapSet.Reset(); }
	
	UFUNCTION(Category = "Progress", BlueprintCallable)
	void SaveCompletedMapSet();

protected:

	UPROPERTY(Config)
	TSet<FName> CompletedMapSet;*/
//~ End Progress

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
	
	UPROPERTY(Category = "Audio", BlueprintReadOnly, EditDefaultsOnly)
	class USoundMix* MasterSoundMix;

	UPROPERTY(Category = "Audio", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<class USoundClass> MasterSoundClass;

	UPROPERTY(Category = "Audio", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<class USoundClass> GameSoundClass;

	UPROPERTY(Category = "Audio", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<class USoundClass> MusicSoundClass;

	UPROPERTY(Category = "Audio", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<class USoundClass> UISoundClass;

	UPROPERTY(Category = "Audio", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<class USoundClass> MediaSoundClass;
	
	UPROPERTY(Category = "Audio", BlueprintReadOnly, EditDefaultsOnly)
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
