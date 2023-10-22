// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "Interfaces/TeamInterface.h"

#include "IDPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerState : public APlayerState, public ITeamInterface
{
	GENERATED_BODY()

public:

	AIDPlayerState();
	
//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication
	
//~ Begin Initialize
protected:
	virtual void ClientInitialize(AController* InController) override; // APlayerState
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor
//~ End Initialize

//~ Begin General
public:

	UFUNCTION(Category = "General", BlueprintCallable)
	bool IsLocalPlayerState() const;
	
protected:
	virtual void CopyProperties(APlayerState* ToPlayerState) override; // APlayerState
	virtual void SwapProperties(AIDPlayerState* WithIDPlayerState);
//~ End General
	
//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const { return TeamIdentity; } // ITeamInterface
	
	UFUNCTION(Category = "Team", BlueprintCallable)
	void SetTeamIdentity(const FTeamIdentity& InTeamIdentity);
	
protected:
	void OnSetTeamIdentity();

	UPROPERTY(ReplicatedUsing = "OnRep_TeamIdentity")
	FTeamIdentity TeamIdentity;

	UFUNCTION()
	virtual void OnRep_TeamIdentity();
//~ End Team

//~ Begin Pawn
public:

	UFUNCTION(Category = "Pawn", BlueprintCallable)
	bool IsAlive() const;

	UFUNCTION(Category = "Pawn", BlueprintCallable)
	bool IsInGhostMode() const;
	
	UFUNCTION(Category = "Pawn", BlueprintCallable)
	class APlayerCharacter* GetPlayerCharacter() const;

	UFUNCTION(Category = "Pawn", BlueprintCallable)
	TSubclassOf<class APlayerCharacter> GetLastRelevantCharacterClass() const;

	UFUNCTION(Category = "Pawn", BlueprintCallable)
	void TrySetLastRelevantCharacterClassFromPawn(APawn* InPawn);
	
protected:

	UFUNCTION()
	void OnPawnSetCallback(APlayerState* InPlayerState, APawn* InNewPawn, APawn* InOldPawn);

	UPROPERTY(Transient)
	TSubclassOf<class APlayerCharacter> LastRelevantCharacterClass;
//~ End Pawn
	
//~ Begin PopUp
public:

	UFUNCTION(Category = "PopUp", BlueprintCallable)
	EPopUpInteract GetCurrentPopUpInteractState() const { return CurrentPopUpInteractState; }
	
	UFUNCTION(Category = "PopUp", BlueprintCallable)
	void SetCurrentPopUpInteractState(EPopUpInteract InCurrentPopUpInteractState);
	
	UFUNCTION(Server, UnReliable)
	void Server_SetCurrentPopUpInteractState(EPopUpInteract InCurrentPopUpInteractState);

protected:

	UPROPERTY(ReplicatedUsing = "OnRep_CurrentPopUpInteractState")
	EPopUpInteract CurrentPopUpInteractState;

	UFUNCTION()
	virtual void OnRep_CurrentPopUpInteractState();
//~ End PopUp
	
//~ Begin Stats
public:

	UFUNCTION(Category = "Stats", BlueprintCallable)
	bool IsStatsWidgetActive() const { return bStatsWidgetActive; }

	/**
	 *	Stats widget calls it by itself
	 *	Calls IDWidgetSubsystem's OnPlayerStatsWidgetActiveStateChanged delegate
	 *	@param	bInActive			New bStatsWidgetActive state
	 */
	UFUNCTION(Category = "Stats", BlueprintCallable)
	void Local_SetStatsWidgetActive(bool bInActive);

	UFUNCTION(Category = Stats, BlueprintCallable)
	const TArray<FStatInfo>& GetPlayerStats() const { return PlayerStats; }
	
	UFUNCTION(Category = Stats, BlueprintCallable)
	FStatInfo& GetStatInfoRef(const FName& InStatType);

	UFUNCTION(Category = Stats, BlueprintCallable)
	void OverridePlayerStats(const TArray<FStatInfo>& InPlayerStats);

	UFUNCTION(Category = Stats, BlueprintCallable)
	void AddStatValue(const FName& InStatType, const float InValue);

protected:

	UPROPERTY()
	bool bStatsWidgetActive;

	UPROPERTY(Replicated)
	TArray<FStatInfo> PlayerStats;
//~ End Stats

//~ Begin Chat
public:
	
	UFUNCTION(Category = "Chat", BlueprintCallable, BlueprintCosmetic)
	bool TrySendChatMessage(const FString& InMessageString, const bool bTeamOnly);
	
protected:
	
	UFUNCTION(Server, UnReliable)
	void Server_TrySendChatMessage(const FString& InMessageString, const bool bTeamOnly);
//~ End Chat
};
