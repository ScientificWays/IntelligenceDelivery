// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Lobby.h"

#include "Assets/IDDataAsset_Base.h"

#include "GameModeDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UGameModeDataAsset : public UIDDataAsset_Base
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
	const FLobbyTeamData& GetLobbyTeamData(const FName& InTeamName) const;
	
	UPROPERTY(Category = "Teams", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FLobbyTeamData> TeamDataArray;
//~ End Teams
	
//~ Begin Classes
public:

	UPROPERTY(Category = "Classes", BlueprintReadOnly, EditDefaultsOnly, meta = (AssetBundles = "Game"))
	TSoftClassPtr<class AIDGameMode> GameModeAsset;
//~ End Classes
};
