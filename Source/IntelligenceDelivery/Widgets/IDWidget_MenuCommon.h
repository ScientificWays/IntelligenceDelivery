// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDWidget_MenuCommon.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_MenuCommon : public UUserWidget
{
	GENERATED_BODY()
		
//~ Begin Initialize
protected:
	virtual void NativeOnInitialized() override; // UUserWidget
	
	UFUNCTION()
	void UpdateAsGameWidget();

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, BlueprintCosmetic, meta = (DisplayName = "UpdateAsGameWidget"))
	void K2_UpdateAsGameWidget();

	UFUNCTION()
	void UpdateAsMainMenuWidget();
	
	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, BlueprintCosmetic, meta = (DisplayName = "UpdateAsMainMenuWidget"))
	void K2_UpdateAsMainMenuWidget();
	
	UPROPERTY(Category = "Initialize", BlueprintReadOnly)
	bool bInMainMenu;

	FScriptDelegate UpdateAsGameWidgetDelegate;
	FScriptDelegate UpdateAsMainMenuWidgetDelegate;
//~ End Initialize

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDGameInstance> IDGameInstance;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState_MainMenu> IDGameState_MainMenu;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDLocalPlayer> OwnerIDLocalPlayer;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerController> OwnerIDPlayerController;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerController_MainMenu> OwnerIDPlayerController_MainMenu;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> OwnerIDPlayerState;
//~ End Cached
};
