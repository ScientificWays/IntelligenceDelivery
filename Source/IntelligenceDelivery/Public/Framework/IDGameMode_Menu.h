// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDGameMode_Menu.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDGameMode_Menu : public AGameModeBase
{
	GENERATED_BODY()

public:

	AIDGameMode_Menu();

//~ Begin Initialize
protected:
	virtual void InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) override; // AGameModeBase
	virtual void PostInitializeComponents() override; // AActor
	virtual void PostLogin(APlayerController* InPlayerController) override; // AGameModeBase
//~ End Initialize

//~ Begin Spawning
protected:
	void HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) override; // AGameModeBase
//~ End Spawning

//~ Begin Lobby
public:
	virtual void HandlePlayerJoinLobby(class AIDPlayerController_Menu* InPlayerController);
	virtual void OnPlayerJoinTeam(class AIDPlayerState* InIDPlayerState, const struct FTeamIdentity& InTeamIdentity);
	virtual void OnPlayerLeaveTeam(class AIDPlayerState* InIDPlayerState, const struct FTeamIdentity& InTeamIdentity);
//~ End Lobby

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	class AIDGameState_Menu* IDGameState_Menu;
//~ Begin Cached
};
