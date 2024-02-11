// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"
#include "Framework/Types_Delegates.h"

#include "Interfaces/TeamInterface.h"

#include "IDPlayerController_Base.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController_Base : public APlayerController, public ITeamInterface
{
	GENERATED_BODY()

public:

	AIDPlayerController_Base();
		
//~ Begin Replication
//~ End Replication

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
	virtual void NotifyLoadedWorld(FName InWorldPackageName, bool bInFinalDest) override; // APlayerController
//~ End Initialize
	
//~ Begin Travel
protected:
	virtual void PreClientTravel(const FString& InPendingURL, ETravelType InTravelType, bool bIsSeamlessTravel); // APlayerController
	virtual void ClientTravelInternal_Implementation(const FString& InURL, ETravelType InTravelType, bool bSeamless, FGuid InMapPackageGuid) override; // APlayerController
//~ End Travel

//~ Begin Player
public:

	UFUNCTION(Category = "Player", BlueprintCallable)
	class UIDLocalPlayer* GetIDLocalPlayer() const { return IDLocalPlayer; }

protected:
	virtual bool CanRestartPlayer() override; // APlayerController
	virtual void ReceivedPlayer() override; // APlayerController

	UPROPERTY(Transient)
	TObjectPtr<class UIDLocalPlayer> IDLocalPlayer;
//~ End Player

//~ Begin Team
public:
	virtual const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) override; // ITeamInderface
	
	UFUNCTION(Category = "Team", BlueprintCallable)
	bool TryJoinTeam_Request(const FTeamIdentity& InNewTeamIdentity);

	UPROPERTY(Category = "Team", BlueprintAssignable)
	FTrySignature OnTryJoinTeam;

protected:

	UFUNCTION(Server, UnReliable)
	void Server_TryJoinTeam(const FTeamIdentity& InNewTeamIdentity);
//~ End Team

//~ Begin Widgets
public:

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	bool IsUsingMainMenuWidgetSet() { return bUseMainMenuWidgetSet; }

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	void TryUpdateWidgetSet();

protected:

	/**
	 *	Called after TryUpdateWidgetSet() successfully updated IDLocalPlayer's widget set.
	 *	This means everything required for widgets to initialize properly (Player State, Game State, etc) is ready.
	 */
	UFUNCTION(Category = "Mood", BlueprintImplementableEvent, meta = (DisplayName = "OnWidgetSetUpdated"))
	void BP_OnWidgetSetUpdated(const bool bInUsingMainMenuWidgetSet);

	UPROPERTY(Category = "Widgets", BlueprintReadOnly, EditDefaultsOnly)
	bool bUseMainMenuWidgetSet;
//~ End Widgets
};
