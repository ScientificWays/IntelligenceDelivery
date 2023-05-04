// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Lobby.generated.h"

UENUM(BlueprintType)
enum class ELobbyType : uint8
{
	None,
	SingleplayerNew,
	MultiplayerNew,
	MultiplayerFind
};

USTRUCT(BlueprintType)
struct FLobbySettings
{
	GENERATED_BODY()

	UPROPERTY(Category = "GameMode", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class UGameModeDataAsset> GameModeDataAsset;

	UPROPERTY(Category = "Map", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class UMapDataAsset> MapDataAsset;

	UPROPERTY(Category = "Config", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class UConfigDataAsset> ConfigDataAsset;

	UPROPERTY(Category = "Modificator", EditDefaultsOnly, BlueprintReadOnly)
	bool bMarathon;
};

USTRUCT(BlueprintType)
struct FLobbySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = "Player", BlueprintReadOnly)
	class AIDPlayerState* IDPlayerState;

	bool IsEmpty() { return IDPlayerState == nullptr; }
};

USTRUCT(BlueprintType)
struct FLobbyUniqueSlot : public FLobbySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = "Player", BlueprintReadOnly)
	TSubclassOf<class APlayableCharacter> PlayerCharacterClass;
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
		
	UPROPERTY(Category = "Team", EditDefaultsOnly, BlueprintReadOnly)
	FName TeamName;

	UPROPERTY(Category = "Player", EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<class APlayableCharacter>> PlayerCharacterClassArray;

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
	FName TeamName;

	UPROPERTY(Category = "Team", BlueprintReadOnly)
	TArray<FLobbyUniqueSlot> UniqueSlotArray;

	UPROPERTY(Category = "Team", BlueprintReadOnly)
	TArray<FLobbySlot> CommonSlotArray;

	FLobbyTeamSlotData(const FName& InTeamName = FName(), const TArray<FLobbyUniqueSlot>& InUniqueSlotArray = TArray<FLobbyUniqueSlot>(), const TArray<FLobbySlot>& InCommonSlotArray = TArray<FLobbySlot>()) : TeamName(InTeamName), UniqueSlotArray(InUniqueSlotArray), CommonSlotArray(InCommonSlotArray) {}

	FLobbyTeamSlotData(const FName& InTeamName, int32 InUniqueSlotNum, int32 InCommonSlotNum) : TeamName(InTeamName)
	{
		check(InUniqueSlotNum >= 0);

		UniqueSlotArray.Init(FLobbyUniqueSlot(), InUniqueSlotNum);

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
		
	UPROPERTY(Category = "Team", EditDefaultsOnly, BlueprintReadOnly)
	FName TeamName;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
	
	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> Icon;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 UniqueSlotNum;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<class APlayableCharacter>> UniqueSlotAllowedClassArray;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 MaxHumanPlayers;
};

namespace FDefaultLobbyTeamData
{
	static const FLobbyTeamData None = FLobbyTeamData();
}
