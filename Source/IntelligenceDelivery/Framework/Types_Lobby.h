// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Lobby.generated.h"

USTRUCT(BlueprintType)
struct FIDGameSettings
{
	GENERATED_BODY()

	UPROPERTY(Category = "GameMode", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const class UGameModeDataAsset> GameModeDataAsset = nullptr;
	
	UPROPERTY(Category = "SaveGame", BlueprintReadOnly)
	TObjectPtr<const class UMapDataAsset> MapDataAsset = nullptr;

	UPROPERTY(Category = "SaveGame", EditDefaultsOnly, BlueprintReadOnly)
	FString SaveGameSlot = FString();

	UPROPERTY(Category = "SaveGame", EditDefaultsOnly, BlueprintReadOnly)
	int32 SaveGameUserIndex = 0;

	bool HasAllAssets() const { return GameModeDataAsset && MapDataAsset; }
};

USTRUCT(BlueprintType)
struct FIDSessionSettings
{
	GENERATED_BODY()

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bShouldAdvertise = true;
	
	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bAllowJoinInProgress = true;
	
	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bIsLANMatch = false;

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bIsDedicated = false;

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bUsesStats = true;
	
	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bAllowInvites = true;

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bUsesPresence = true;

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bAllowJoinViaPresence = true;

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bAllowJoinViaPresenceFriendsOnly = false;
	
	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bAntiCheatProtected = true;

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bUseLobbiesIfAvailable = true;

	UPROPERTY(Category = "Session", EditDefaultsOnly, BlueprintReadWrite)
	bool bUseLobbiesVoiceChatIfAvailable = true;
};
