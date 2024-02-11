// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "IDGameModeLobbyProxy.generated.h"

/**
 *	This actor is required for creating game mode's lobby tab widget as it holds
 *	widget's class and potentially replicated info to fill this widget with.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDGameModeLobbyProxy : public AActor
{
	GENERATED_BODY()

public:

	AIDGameModeLobbyProxy();

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor
//~ End Initialize

//~ Begin Widgets
public:

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	TSubclassOf<class UIDWidget_MenuCommon> GetWidgetClass() const { return WidgetClass; }

protected:

	UPROPERTY(Category = "Widgets", EditDefaultsOnly)
	TSubclassOf<class UIDWidget_MenuCommon> WidgetClass;
//~ Begin Widgets

//~ Begin SaveGame
public:

	/**
	 *	Use this to set your replicated save related properties server-side
	 *	so clients (and listen server) can use them to update game mode's tab widget.
	 *	This event wiil also be called if save slot became empty (e.g. clearing save game slot)
	 *	@param InSaveGameSlot			Save game slot, can be empty
	 *	@param InUserIndex				Save game slot's user index
	 *	@param InSaveGameObject			Save game data object, can be null
	 */
	UFUNCTION(Category = "SaveGame", BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "HandleServerSaveGameSlotChanged"))
	void BP_HandleServerSaveGameSlotChanged(const FString& InSaveGameSlot, const int32 InUserIndex, class UIDSaveGame_Base* InSaveGameObject);
//~ End SaveGame

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState_MainMenu> IDGameState_MainMenu;
//~ End Cached
};
