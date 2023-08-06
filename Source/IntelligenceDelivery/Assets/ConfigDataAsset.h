// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "Assets/IDDataAsset_Base.h"

#include "ConfigDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UConfigDataAsset : public UIDDataAsset_Base
{
	GENERATED_BODY()

public:

	UConfigDataAsset();
	
//~ Begin Info
public:
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	bool CanSupportGameMode(const FString& InGameModeName) const;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	EConfigType Type;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	TSet<FString> SupportedGameModesPrefixSet;
//~ End Info

//~ Begin Config
public:
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	bool HasValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	const FString& GetStringValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	int32 GetIntValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	float GetFloatValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InKey"))
	bool GetBoolValue(const FName& InKey) const;
	
	UFUNCTION(Category = "Config", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	void OverrideTeamData(const FName& InTeamName, int32& OutUniqueSlotNum, int32& OutMaxHumanPlayers) const;
	
protected:

	UPROPERTY(Category = "Config", BlueprintReadOnly, EditDefaultsOnly)
	TMap<FName, FString> KeyValuesMap;
//~ End Config
};
