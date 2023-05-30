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
	
//~ Begin Lobby
public:
	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1", ClampMax = "128"))
	int32 MaxPlayerNum = 1;
	
	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly)
	bool bAllowSpectators = true;
//~ End Lobby
	
//~ Begin Teams
public:
	UPROPERTY(Category = "Teams", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FLobbyTeamData> TeamDataArray;
//~ End Teams
	
//~ Begin Classes
public:

	UPROPERTY(Category = "Classes", EditDefaultsOnly, BlueprintReadOnly, meta = (AssetBundles = "Game"))
	TSoftClassPtr<class AIDGameMode> GameModeAsset;
//~ End Classes
};
