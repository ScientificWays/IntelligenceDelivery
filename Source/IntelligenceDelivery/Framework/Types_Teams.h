// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GenericTeamAgentInterface.h"

#include "Types_Teams.generated.h"

namespace FDefaultTeamNames
{
	const FName None = NAME_None;
	const FName Neutrals = FName(TEXT("Neutrals"));
	const FName Agents = FName(TEXT("Agents"));
	const FName Interceptors = FName(TEXT("Interceptors"));
	const FName Spectators = FName(TEXT("Spectators"));
}

USTRUCT(BlueprintType)
struct FTeamIdentity
{
	GENERATED_BODY()

	UPROPERTY(Category = "Team", EditAnywhere, BlueprintReadWrite)
	FName TeamName = NAME_None;

	UPROPERTY(Category = "UniqueSlot", EditAnywhere, BlueprintReadWrite)
	int32 UniqueSlotIndex = INDEX_NONE;

	FTeamIdentity(const FName& InTeamName = NAME_None, int32 InUniqueSlotIndex = INDEX_NONE) : TeamName(InTeamName), UniqueSlotIndex(InUniqueSlotIndex) {}

	FString ToString() const { return FString::Printf(TEXT("[%s, %i]"), *TeamName.ToString(), UniqueSlotIndex); }

	bool operator==(const FTeamIdentity& InOther) const { return TeamName == InOther.TeamName && UniqueSlotIndex == InOther.UniqueSlotIndex; }
	bool operator!=(const FTeamIdentity& InOther) const { return !operator==(InOther); }

	operator const FName&() const { return TeamName; }

	static const FTeamIdentity None;
	static const FTeamIdentity Spectators;
};

USTRUCT(BlueprintType)
struct FUniqueSlot
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TSubclassOf<class APlayerCharacter> PlayerCharacterClass = nullptr;

	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TObjectPtr<class APlayerCharacter> PlayerCharacter = nullptr;
	
	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> PlayerState = nullptr;

	//UPROPERTY(Category = "UniqueSlot"/*, NotReplicated*/, BlueprintReadOnly)
	//TObjectPtr<class AIDPlayerController> PlayerController = nullptr;

	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> BotPlayerState = nullptr;

	static const FUniqueSlot Invalid;
};

USTRUCT(BlueprintType)
struct FTeamData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Info", BlueprintReadOnly)
	FName TeamName = NAME_None;
	
	UPROPERTY(Category = "Players", BlueprintReadOnly)
	TArray<FUniqueSlot> UniqueSlotArray = TArray<FUniqueSlot>();
	
	UPROPERTY(Category = "Score", BlueprintReadOnly)
	int32 TeamScore = 0;

	FTeamData(const FName& InTeamName = NAME_None, int32 InUniqueSlotNum = 0, int32 InTeamScore = 0)
		: TeamName(InTeamName), TeamScore(InTeamScore)
	{
		UniqueSlotArray.Init(FUniqueSlot(), InUniqueSlotNum);
	}

	static const FTeamData None;
	static FTeamData NoneEditable;
};

USTRUCT(BlueprintType)
struct FTeamUniqueSlotClassOverrideData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Player", BlueprintReadOnly, EditDefaultsOnly)
	TMap<int32, TSubclassOf<class APlayerCharacter>> IndexClassMap = TMap<int32, TSubclassOf<class APlayerCharacter>>();

	static const FTeamUniqueSlotClassOverrideData None;
};
