// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "IDLocalPlayer.generated.h"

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
	
//~ Begin UI
public:
	
	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDWidget_Menu* GetMenuWidget() const { return MenuWidget; }

	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDWidget_Lobby* GetLobbyWidget() const { return LobbyWidget; }

	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDWidget_Game* GetGameWidget() const { return GameWidget; }
	
	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDWidget_HUD* GetHUDWidget() const { return HUDWidget; }
	
	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void UpdateWidgetSet(const bool bGameSet);
	
	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void CreateMenuWidget();
	
	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void RemoveMenuWidget();

	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void CreateLobbyWidget();
	
	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void RemoveLobbyWidget();

	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void CreateGameWidget();
	
	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void RemoveGameWidget();

	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void CreateHUDWidget();
	
	UFUNCTION(Category = "UI", BlueprintCallable, BlueprintCosmetic)
	void RemoveHUDWidget();
	
	UPROPERTY(Category = "UI", BlueprintAssignable)
	FDefaultEventSignature OnMenuWidgetOpen;
	
	UPROPERTY(Category = "UI", BlueprintAssignable)
	FDefaultEventSignature OnMenuWidgetClose;

	UPROPERTY(Category = "GameMode", BlueprintAssignable)
	FDefaultEventSignature PostCreateGameUI;

	UPROPERTY(Category = "GameMode", BlueprintAssignable)
	FDefaultEventSignature PostCreateMainMenuUI;
	
protected:
	template<class T>
	T* CreateWidgetObject(const TSubclassOf<T>& InClass);

	UPROPERTY(Category = "UI", EditDefaultsOnly)
	TSubclassOf<class UIDWidget_Menu> MenuWidgetClass;
	
	UPROPERTY(Category = "UI", EditDefaultsOnly)
	TSubclassOf<class UIDWidget_Lobby> LobbyWidgetClass;

	UPROPERTY(Category = "UI", EditDefaultsOnly)
	TSubclassOf<class UIDWidget_Game> GameWidgetClass;
	
	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDWidget_Menu> MenuWidget;
	
	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDWidget_Lobby> LobbyWidget;
	
	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDWidget_Game> GameWidget;

	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDWidget_HUD> HUDWidget;
//~ End UI
	
//~ Begin Input
public:
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	const TMap<FName, FKey> GetPlayerMappedInputs() { return PlayerMappedInputs; }
	
	UFUNCTION(Category = "Input", BlueprintCallable, meta = (AutoCreateRefTerm = "InName, InKey"))
	void AddPlayerMappedInput(const FName& InName, const FKey& InKey);
	
	UFUNCTION(Category = "Input", BlueprintCallable, meta = (AutoCreateRefTerm = "InName"))
	void RemovePlayerMappedInput(const FName& InName);
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	void RemoveAllPlayerMappedInputs();
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	bool LoadPlayerMappedInputs();
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	bool SavePlayerMappedInputs();
	
	UFUNCTION(Category = "Input", BlueprintCallable)
	bool ApplyPlayerMappedInputs();

protected:
	
	UPROPERTY()
	TMap<FName, FKey> PlayerMappedInputs;
	
	UPROPERTY(Category = "Input", EditDefaultsOnly, BlueprintReadOnly)
	FString PlayerMappedInputsSlotName;
//~ End Input

//~ Begin Cached
protected:
	
	UPROPERTY()
	TObjectPtr<class UIDGameInstance> IDGameInstance;
//~ End Cached
};
