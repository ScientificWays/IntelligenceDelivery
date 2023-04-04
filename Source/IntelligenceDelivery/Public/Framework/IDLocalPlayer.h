// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/DelegateTypes.h"
#include "Framework/FrameworkTypes.h"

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
//~ End Initialize
	
//~ Begin UI
public:
	
	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDMenuWidget* GetMenuWidget() const { return MenuWidget; }

	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDLobbyWidget* GetLobbyWidget() const { return LobbyWidget; }

	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDGameWidget* GetGameWidget() const { return GameWidget; }
	
	UFUNCTION(Category = "UI", BlueprintCallable)
	class UIDHUDWidget* GetHUDWidget() const { return HUDWidget; }
	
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
	
protected:
	template<class T>
	T* CreateWidgetObject(const TSubclassOf<T>& InClass);

	UPROPERTY(Category = "UI", EditDefaultsOnly)
	TSubclassOf<class UIDMenuWidget> MenuWidgetClass;
	
	UPROPERTY(Category = "UI", EditDefaultsOnly)
	TSubclassOf<class UIDLobbyWidget> LobbyWidgetClass;

	UPROPERTY(Category = "UI", EditDefaultsOnly)
	TSubclassOf<class UIDGameWidget> GameWidgetClass;
	
	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDMenuWidget> MenuWidget;
	
	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDLobbyWidget> LobbyWidget;
	
	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDGameWidget> GameWidget;

	UPROPERTY(Category = "UI", Transient, BlueprintReadOnly)
	TObjectPtr<class UIDHUDWidget> HUDWidget;
//~ End UI

//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDGameInstance> IDGameInstance;
//~ End Cached
};
