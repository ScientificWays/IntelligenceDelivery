// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName TeamName = NAME_None;

	UPROPERTY(BlueprintReadWrite)
	int32 UniqueSlotIndex = INDEX_NONE;

	FTeamIdentity(const FName& InTeamName = FName(), int32 InUniqueSlotIndex = INDEX_NONE) : TeamName(InTeamName), UniqueSlotIndex(InUniqueSlotIndex) {}
	
	FString ToString() const { return FString::Printf(TEXT("[%s, %i]"), *TeamName.ToString(), UniqueSlotIndex); }

	bool operator==(const FTeamIdentity& InTeamIdentity) const { return TeamName == InTeamIdentity.TeamName && UniqueSlotIndex == InTeamIdentity.UniqueSlotIndex; }
	bool operator!=(const FTeamIdentity& InTeamIdentity) const { return !operator==(InTeamIdentity); }
};

namespace FDefaultTeamIdentity
{
	const FTeamIdentity None = FTeamIdentity(FDefaultTeamNames::None, INDEX_NONE);
	const FTeamIdentity Spectators = FTeamIdentity(FDefaultTeamNames::Spectators, INDEX_NONE);
}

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
};

namespace FDefaultUniqueSlot
{
	const FUniqueSlot Invalid = FUniqueSlot();
}

USTRUCT(BlueprintType)
struct FTeamData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Info", BlueprintReadOnly)
	FName TeamName = NAME_None;
	
	UPROPERTY(Category = "Players", BlueprintReadOnly)
	TArray<FUniqueSlot> UniqueSlotArray = TArray<FUniqueSlot>();
	
	UPROPERTY(Category = "Players", BlueprintReadOnly)
	int32 MaxHumanPlayers = 0;
	
	UPROPERTY(Category = "Score", BlueprintReadOnly)
	int32 TeamScore = 0;

	FTeamData(const FName& InTeamName = FName(), int32 InUniqueSlotNum = 0, int32 InMaxHumanPlayers = INDEX_NONE, int32 InTeamScore = 0) : TeamName(InTeamName), MaxHumanPlayers(InMaxHumanPlayers), TeamScore(InTeamScore)
	{
		UniqueSlotArray.Init(FUniqueSlot(), InUniqueSlotNum);
	}
};

namespace FDefaultTeamData
{
	static const FTeamData None = FTeamData();
	static FTeamData NoneEditable = FTeamData();
}
