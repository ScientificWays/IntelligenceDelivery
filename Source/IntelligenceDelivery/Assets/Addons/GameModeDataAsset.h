// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Assets/Addons/AddonDataAsset.h"

#include "GameModeDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FTeamDefinition
{
	GENERATED_BODY()

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FName TeamName = NAME_None;

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText();

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText Description = FText();

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	TSoftObjectPtr<UTexture2D> Image = nullptr;

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FLinearColor PrimaryColor = FLinearColor::White;

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FLinearColor SecondaryColor = FLinearColor::Gray;

	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 UniqueSlotNum = 0;

	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly)
	TArray<TSoftClassPtr<class APlayerCharacter>> UniqueSlotAllowedClassArray = {};

	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly)
	bool bAllowMultiplePlayersPerUniqueSlotClass = false;

	UPROPERTY(Category = "Players", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 MaxHumanPlayers = 4;

	static const FTeamDefinition None;
	static const TArray<FTeamDefinition> EmptyArray;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UGameModeDataAsset : public UAddonDataAsset
{
	GENERATED_BODY()

public:

	UGameModeDataAsset();

//~ Begin Editor
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& InContext) const override; // UObject
#endif
//~ End Editor

//~ Begin Lobby
public:

	// Including spectators
	UPROPERTY(Category = "Lobby", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1", ClampMax = "128"))
	int32 MaxPlayers = 10;
//~ End Lobby
	
//~ Begin Teams
public:

	UFUNCTION(Category = "Teams", BlueprintCallable, meta = (AutoCreateRefTerm = "InTeamName"))
	const FTeamDefinition& GetTeamDefinition(const FName& InTeamName) const;
	
	UPROPERTY(Category = "Teams", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FTeamDefinition> TeamDefinitionArray;
//~ End Teams

//~ Begin GameMode
public:

	UPROPERTY(Category = "GameMode", BlueprintReadOnly, EditDefaultsOnly, meta = (AssetBundles = "Game"))
	TSoftClassPtr<class AIDGameMode> GameModeClassAsset;
//~ End GameMode

//~ Begin SaveGame
public:

	UPROPERTY(Category = "SaveGame", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bSaveSystemEnabled", AssetBundles = "Game"))
	TSoftClassPtr<class UIDSaveGame_Base> SaveGameClass;

	UPROPERTY(Category = "SaveGame", BlueprintReadOnly, EditDefaultsOnly, meta = (EditCondition = "bSaveSystemEnabled", AssetBundles = "Game"))
	TSoftClassPtr<class AIDGameModeLobbyProxy> LobbyProxyActorClass;
//~ End SaveGame
};
