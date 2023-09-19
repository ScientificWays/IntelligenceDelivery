// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "IDLocalPlayer.generated.h"

enum
{
	ZOrder_HUD = 0,
	ZOrder_Game = 1,
	ZOrder_Lobby = 2,
	ZOrder_Menu = 3
};

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class INTELLIGENCEDELIVERY_API UIDLocalPlayer : public ULocalPlayer
{
	GENERATED_BODY()

public:

	UIDLocalPlayer();

//~ Begin Initialize
protected:
	virtual void PlayerAdded(UGameViewportClient* InViewportClient, int32 InControllerID) override; // Initialize
	virtual void PlayerAdded(UGameViewportClient* InViewportClient, FPlatformUserId InUserId) override; // Initialize
	virtual bool SpawnPlayActor(const FString& URL, FString& OutError, UWorld* InWorld) override; // Initialize
	virtual void PostPlayerAdded();
//~ End Initialize
	
//~ Begin Widgets
public:
	
	UFUNCTION(Category = "Widgets", BlueprintCallable)
	class UIDWidget_Menu* GetMenuWidget() const { return MenuWidget; }

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	class UIDWidget_Lobby* GetLobbyWidget() const { return LobbyWidget; }

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	class UIDWidget_Game* GetGameWidget() const { return GameWidget; }
	
	UFUNCTION(Category = "Widgets", BlueprintCallable)
	class UIDWidget_HUD* GetHUDWidget() const { return HUDWidget; }
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	bool IsGameWidgetSetActive() const;
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void UpdateWidgetSet(const bool bGameSet);
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void CreateMenuWidget();
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void RemoveMenuWidget();

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void CreateLobbyWidget();
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void RemoveLobbyWidget();

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void CreateGameWidget();
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void RemoveGameWidget();

	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void CreateHUDWidget();
	
	UFUNCTION(Category = "Widgets", BlueprintCallable, BlueprintCosmetic)
	void RemoveHUDWidget();
	
	UPROPERTY(Category = "Widgets", BlueprintAssignable)
	FDefaultEventSignature OnMenuWidgetOpen;
	
	UPROPERTY(Category = "Widgets", BlueprintAssignable)
	FDefaultEventSignature OnMenuWidgetClose;

	UPROPERTY(Category = "GameMode", BlueprintAssignable)
	FDefaultEventSignature PostCreateGameWidgets;

	UPROPERTY(Category = "GameMode", BlueprintAssignable)
	FDefaultEventSignature PostCreateMainMenuWidgets;
	
protected:
	template<class T>
	T* CreateWidgetObject(const TSubclassOf<T>& InClass);

	UPROPERTY()
	bool bGameWidgetSetActive;

	UPROPERTY(Category = "UI", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDWidget_Menu> MenuWidgetClass;
	
	UPROPERTY(Category = "UI", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDWidget_Lobby> LobbyWidgetClass;

	UPROPERTY(Category = "UI", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDWidget_Game> GameWidgetClass;
	
	UPROPERTY(Transient)
	TObjectPtr<class UIDWidget_Menu> MenuWidget;
	
	UPROPERTY(Transient)
	TObjectPtr<class UIDWidget_Lobby> LobbyWidget;
	
	UPROPERTY(Transient)
	TObjectPtr<class UIDWidget_Game> GameWidget;

	UPROPERTY(Transient)
	TObjectPtr<class UIDWidget_HUD> HUDWidget;
//~ End Widgets
	
//~ Begin Input
public:
	class UIDInputUserSettings* GetInputSettings() { return InputSettings; }
	const TSet<UInputMappingContext*>& GetMappableInputContextSet() const { return MappableInputContextSet; }

	UFUNCTION(Category = "Input", BlueprintCallable)
	void GetMappableInputMappings(TArray<FEnhancedActionKeyMapping>& OutMappings) const;
	
	UFUNCTION(Category = "Input", BlueprintCallable, meta = (AutoCreateRefTerm = "InName"))
	FKey GetPlayerMappedInputKey(const FName& InName, int32 InIndex) const;
	
	UFUNCTION(Category = "Input", BlueprintCallable, meta = (AutoCreateRefTerm = "InName, InKey"))
	void AddPlayerMappedInput(const FName& InName, const FKey& InKey);
	
	UFUNCTION(Category = "Input", BlueprintCallable, meta = (AutoCreateRefTerm = "InName"))
	void RemovePlayerMappedInput(const FName& InName);
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	void RemoveAllInputSettings();
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	void LoadInputSettings();
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	void SaveInputSettings();
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	void ApplyInputSettings();

protected:
	
	UPROPERTY(Category = "Input", BlueprintReadOnly)
	TObjectPtr<class UIDInputUserSettings> InputSettings;

	UPROPERTY(Category = "Input", BlueprintReadOnly, EditDefaultsOnly)
	TSet<UInputMappingContext*> MappableInputContextSet;
//~ End Input

//~ Begin Cached
protected:
	
	UPROPERTY()
	TObjectPtr<class UIDGameInstance> IDGameInstance;
//~ End Cached
};
