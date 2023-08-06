// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Lobby.generated.h"

USTRUCT(BlueprintType)
struct FIDGameSettings
{
	GENERATED_BODY()

	UPROPERTY(Category = "GameMode", EditDefaultsOnly, BlueprintReadWrite)
	TObjectPtr<class UGameModeDataAsset> GameModeDataAsset = nullptr;
	
	UPROPERTY(Category = "Config", EditDefaultsOnly, BlueprintReadWrite)
	TObjectPtr<class UConfigDataAsset> ConfigDataAsset = nullptr;

	UPROPERTY(Category = "Map", EditDefaultsOnly, BlueprintReadWrite)
	TObjectPtr<class UMapDataAsset> MapDataAsset = nullptr;

	UPROPERTY(Category = "Modificator", EditDefaultsOnly, BlueprintReadWrite)
	bool bMarathon = false;

	bool HasAllAssets() const { return GameModeDataAsset && ConfigDataAsset && MapDataAsset; }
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

USTRUCT(BlueprintType)
struct FLobbySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = "Player", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> IDPlayerState = nullptr;

	bool IsEmptySlot() { return IDPlayerState == nullptr; }
};

USTRUCT(BlueprintType)
struct FLobbySlot_Unique : public FLobbySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = "Player", BlueprintReadOnly)
	TSubclassOf<class APlayerCharacter> PlayerCharacterClass = nullptr;
};

namespace FDefaultLobbySlot
{
	static const FLobbySlot None = FLobbySlot();
	static FLobbySlot NoneEditable = FLobbySlot();
}

USTRUCT(BlueprintType)
struct FLobbyTeamUniqueSlotClassData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Team", BlueprintReadOnly, EditDefaultsOnly)
	FName TeamName = NAME_None;

	UPROPERTY(Category = "Player", BlueprintReadOnly, EditDefaultsOnly)
	TArray<TSubclassOf<class APlayerCharacter>> PlayerCharacterClassArray = TArray<TSubclassOf<class APlayerCharacter>>();

	FLobbyTeamUniqueSlotClassData(const FName& InTeamName = FName()) : TeamName(InTeamName) {}
};

namespace FDefaultLobbyTeamUniqueSlotClassData
{
	static const FLobbyTeamUniqueSlotClassData None = FLobbyTeamUniqueSlotClassData();
	static FLobbyTeamUniqueSlotClassData NoneEditable = FLobbyTeamUniqueSlotClassData();
}

USTRUCT(BlueprintType)
struct FLobbyTeamSlotData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Team", BlueprintReadOnly)
	FName TeamName = NAME_None;
	
	UPROPERTY(Category = "Team", BlueprintReadOnly)
	TArray<FLobbySlot_Unique> UniqueSlotArray = TArray<FLobbySlot_Unique>();

	UPROPERTY(Category = "Team", BlueprintReadOnly)
	TArray<FLobbySlot> CommonSlotArray = TArray<FLobbySlot>();

	FLobbyTeamSlotData(const FName& InTeamName = FName(), const TArray<FLobbySlot_Unique>& InUniqueSlotArray = TArray<FLobbySlot_Unique>(), const TArray<FLobbySlot>& InCommonSlotArray = TArray<FLobbySlot>()) : TeamName(InTeamName), UniqueSlotArray(InUniqueSlotArray), CommonSlotArray(InCommonSlotArray) {}

	FLobbyTeamSlotData(const FName& InTeamName, int32 InUniqueSlotNum, int32 InCommonSlotNum) : TeamName(InTeamName)
	{
		check(InUniqueSlotNum >= 0);
		UniqueSlotArray.Init(FLobbySlot_Unique(), InUniqueSlotNum);

		check(InCommonSlotNum >= 0);
		CommonSlotArray.Init(FLobbySlot(), InCommonSlotNum);
	}
};

namespace FDefaultLobbyTeamSlotData
{
	static const FLobbyTeamSlotData None = FLobbyTeamSlotData();
	static FLobbyTeamSlotData NoneEditable = FLobbyTeamSlotData();
}

USTRUCT(BlueprintType)
struct FLobbyTeamData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FName TeamName = NAME_None;

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText();
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText Description = FText();
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UTexture2D> Image = nullptr;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FLinearColor PrimaryColor = FLinearColor::White;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FLinearColor SecondaryColor = FLinearColor::Gray;

	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 UniqueSlotNum = 0;
	
	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly)
	TArray<TSubclassOf<class APlayerCharacter>> UniqueSlotAllowedClassArray = TArray<TSubclassOf<class APlayerCharacter>>();
	
	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly)
	bool bAllowMultiplePlayersPerClass = false;

	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 MaxHumanPlayers = 4;
};

namespace FDefaultLobbyTeamData
{
	static const FLobbyTeamData None = FLobbyTeamData();
	static const TArray<FLobbyTeamData> EmptyArray = TArray<FLobbyTeamData>();
}
