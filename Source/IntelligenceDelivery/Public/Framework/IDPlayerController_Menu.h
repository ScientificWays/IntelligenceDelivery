// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "IDPlayerController_Menu.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController_Menu : public APlayerController
{
	GENERATED_BODY()

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Player
public:
	UFUNCTION(Category = Player, BlueprintCallable)
	class UIDLocalPlayer* GetIDLocalPlayer() const { return IDLocalPlayer; }
protected:
	virtual void SetPlayer(UPlayer* InPlayer); // APlayerController

	UPROPERTY(Transient)
	TObjectPtr<class UIDLocalPlayer> IDLocalPlayer;
//~ End Player

//~ Begin Team
public:

	UFUNCTION(Category = Team, BlueprintCallable)
	const FTeamIdentity& GetTeamIdentity() const;

	UFUNCTION(Category = Team, BlueprintCallable)
	bool TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
	
protected:
	
	UFUNCTION(Server, Unreliable)
	void ServerTryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
//~ End Team
	
//~ Begin Cached
public:

	//UPROPERTY(Category = "Cached", Transient, BlueprintReadOnly)
	//class UIDGameInstance* IDGameInstance;
//~ End Cached
};
