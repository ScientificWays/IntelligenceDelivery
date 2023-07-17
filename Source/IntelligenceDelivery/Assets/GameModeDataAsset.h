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

	UPROPERTY(Category = "Lobby", BlueprintReadOnly, EditDefaultsOnly, meta = (ClampMin = "1", ClampMax = "128"))
	int32 MaxPlayerNum = 1;
	
	UPROPERTY(Category = "Lobby", BlueprintReadOnly, EditDefaultsOnly)
	bool bAllowSpectators = true;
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
