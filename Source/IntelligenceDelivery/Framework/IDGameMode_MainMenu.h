// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/IDGameMode_Base.h"

#include "IDGameMode_MainMenu.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDGameMode_MainMenu : public AIDGameMode_Base
{
	GENERATED_BODY()

public:

	AIDGameMode_MainMenu();

//~ Begin Initialize
protected:
	virtual void InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) override; // AGameModeBase
	virtual void PostInitializeComponents() override; // AActor
	AActor* ChoosePlayerStart_Implementation(AController* InController) override; // AGameModeBase
//~ End Initialize

//~ Begin Lobby
public:
	void UpdateLobbyProxyActorSaveGameData(class AIDGameModeLobbyProxy* InLobbyProxyActor);

	UFUNCTION(Category = "Lobby", BlueprintCallable)
	bool GetForceOpenLobbyWidget() const { return bForceOpenLobbyWidget; }

protected:
	bool bForceOpenLobbyWidget;
//~ End Lobby

//~ Begin SaveGame
protected:
	virtual void HandleSaveGameSlotChanged(const FString& InSaveGameSlot, const int32 InUserIndex, USaveGame* InSaveGameObject) override; // AIDGameMode_Base
//~ End SaveGame

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class AIDGameState_MainMenu> IDGameState_MainMenu;
//~ Begin Cached
};
