// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDSaveGame_Base.generated.h"

USTRUCT(BlueprintType)
struct FPlayerTeamPreferences
{
	GENERATED_BODY()

	UPROPERTY(Category = "Team", EditDefaultsOnly, BlueprintReadWrite)
	FUniqueNetIdRepl UniqueNetId = FUniqueNetIdRepl();

	UPROPERTY(Category = "Team", EditDefaultsOnly, BlueprintReadWrite)
	FName LastTeamName = NAME_None;

	UPROPERTY(Category = "Team", EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<class APlayerCharacter> LastUniqueSlotPlayerCharacterClass;

	FORCEINLINE bool operator==(const FPlayerTeamPreferences& InOther) const { return UniqueNetId == InOther.UniqueNetId; }
	FORCEINLINE bool operator!=(const FPlayerTeamPreferences& InOther) const { return !(*this == InOther); }
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDSaveGame_Base : public USaveGame
{
	GENERATED_BODY()

public:

	UIDSaveGame_Base();
	
//~ Begin Seed
public:

	UPROPERTY(Category = "Seed", BlueprintReadWrite, EditDefaultsOnly)
	int32 SessionSeed;
//~ End Seed

//~ Begin Preferences
public:

	UFUNCTION(Category = "Preferences", BlueprintCallable)
	bool TryGetPlayerTeamPreferencesData(const FUniqueNetIdRepl& InUniqueNetId, FPlayerTeamPreferences& OutPreferences) const;

	UFUNCTION(Category = "Preferences", BlueprintCallable)
	void UpdatePlayerTeamPreferencesData(class AIDPlayerState* InPlayerState);

protected:

	UPROPERTY(Category = "Preferences", BlueprintReadWrite, EditDefaultsOnly)
	TArray<FPlayerTeamPreferences> PlayerTeamPreferencesArray;
//~ End Preferences
};
