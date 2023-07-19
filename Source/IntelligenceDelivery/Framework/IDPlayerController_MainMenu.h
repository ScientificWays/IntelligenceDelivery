// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "IDPlayerController_MainMenu.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController_MainMenu : public APlayerController
{
	GENERATED_BODY()

public:

	AIDPlayerController_MainMenu();
		
//~ Begin Replication
public:
	void NotifyGameStateReplicated();
	void NotifyPlayerStateReplicated();
//~ End Replication

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Travel
protected:
	virtual void PreClientTravel(const FString& InPendingURL, ETravelType InTravelType, bool bIsSeamlessTravel); // APlayerController
	virtual void ClientTravelInternal_Implementation(const FString& InURL, ETravelType InTravelType, bool bSeamless, FGuid InMapPackageGuid) override; // APlayerController
//~ End Travel

//~ Begin Player
public:
	UFUNCTION(Category = Player, BlueprintCallable)
	class UIDLocalPlayer* GetIDLocalPlayer() const { return IDLocalPlayer; }
protected:
	virtual void ReceivedPlayer() override; // APlayerController

	UPROPERTY(Transient)
	TObjectPtr<class UIDLocalPlayer> IDLocalPlayer;

	virtual void OnRep_PlayerState() override; // AController
//~ End Player

//~ Begin Widgets
public:
	
	UFUNCTION(Category = "Widgets", BlueprintCallable)
	void UpdateWidgetSetAsMenuSet(); // Called from game state begin play to ensure game state is initialized
//~ End Widgets

//~ Begin Team
public:

	UFUNCTION(Category = "Team", BlueprintCallable)
	const FTeamIdentity& GetTeamIdentity() const;

	UFUNCTION(Category = "Team", BlueprintCallable)
	bool TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
	
protected:
	
	UFUNCTION(Server, UnReliable)
	void Server_TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);

public:
	
	UFUNCTION(Category = "Team", BlueprintCallable)
	bool TrySelectClass(int32 InClassArrayIndex);
	
protected:
	
	UFUNCTION(Server, UnReliable)
	void ServerTrySelectClass(int32 InClassArrayIndex);
//~ End Team
	
//~ Begin Cached
public:

	//UPROPERTY(Category = "Cached", Transient, BlueprintReadOnly)
	//class UIDGameInstance* IDGameInstance;
//~ End Cached
};
