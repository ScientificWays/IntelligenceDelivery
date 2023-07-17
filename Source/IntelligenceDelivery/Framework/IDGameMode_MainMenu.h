// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDGameMode_MainMenu.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDGameMode_MainMenu : public AGameModeBase
{
	GENERATED_BODY()

public:

	AIDGameMode_MainMenu();

//~ Begin Initialize
protected:
	virtual void InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) override; // AGameModeBase
	virtual void PostInitializeComponents() override; // AActor
	virtual void PostLogin(APlayerController* InPlayerController) override; // AGameModeBase
	AActor* ChoosePlayerStart_Implementation(AController* InController) override; // AGameModeBase
//~ End Initialize

//~ Begin Travel
public:
	virtual void ProcessServerTravel(const FString& InURL, bool bAbsolute = false) override; // AGameModeBase
//~ End Travel

//~ Begin Spawning
protected:
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) override; // AGameModeBase
//~ End Spawning

//~ Begin Lobby
public:
	virtual void HandlePlayerJoinLobby(class AIDPlayerController_MainMenu* InPlayerController);
	virtual void OnPlayerJoinTeam(class AIDPlayerState* InIDPlayerState, const struct FTeamIdentity& InTeamIdentity);
	virtual void OnPlayerLeaveTeam(class AIDPlayerState* InIDPlayerState, const struct FTeamIdentity& InTeamIdentity);
//~ End Lobby

//~ Begin ClassSelect
	virtual void SetUniqueSlotSelectedClass(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex);
//~ End ClassSelect

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class UIDGameInstance> IDGameInstance;

	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class AIDGameState_MainMenu> IDGameState_MainMenu;
//~ Begin Cached
};
