// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "IDPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	AIDPlayerState();

//~ Begin Initialize
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void PostInitializeComponents() override; // AActor
	virtual void ClientInitialize(AController* InController) override; // APlayerState
	virtual void CopyProperties(APlayerState* ToPlayerState) override; // APlayerState
	virtual void SwapProperties(AIDPlayerState* WithIDPlayerState);
	
	UFUNCTION()
	void OnPawnSetCallback(APlayerState* InPlayer, APawn* InNewPawn, APawn* InOldPawn);
//~ End Initialize

//~ Begin Pawn
public:

	UFUNCTION(Category = Pawn, BlueprintCallable)
	bool IsAlive() const;
	
	UFUNCTION(Category = Pawn, BlueprintCallable)
	class APlayableCharacter* GetPlayerCharacter() const;

	UFUNCTION(Category = Pawn, BlueprintCallable)
	const FTeamIdentity& GetTeamIdentity() const { return TeamIdentity; }
	
	UFUNCTION(Category = Pawn, BlueprintCallable)
	void SetTeamIdentity(const FTeamIdentity& InTeamIdentity);

	UFUNCTION(Category = Pawn, BlueprintCallable)
	TSubclassOf<class APlayableCharacter> GetLastRelevantCharacterClass() const;

	UFUNCTION(Category = Pawn, BlueprintCallable)
	void TrySetLastRelevantCharacterClassFromPawn(APawn* InPawn);

protected:

	UPROPERTY()
	TSubclassOf<class APlayableCharacter> LastRelevantCharacterClass;

	UPROPERTY(ReplicatedUsing = OnRep_TeamIdentity)
	FTeamIdentity TeamIdentity;

	UFUNCTION()
	virtual void OnRep_TeamIdentity();
//~ End Pawn
	
//~ Begin PopUp
public:

	UFUNCTION(Category = PopUp, BlueprintCallable)
	EPopUpInteract GetCurrentPopUpInteractState() const { return CurrentPopUpInteractState; }
	
	UFUNCTION(Category = PopUp, BlueprintCallable)
	void SetCurrentPopUpInteractState(EPopUpInteract InCurrentPopUpInteractState);
	
	UFUNCTION(Server, Unreliable)
	void ServerSetCurrentPopUpInteractState(EPopUpInteract InCurrentPopUpInteractState);

protected:

	UPROPERTY(ReplicatedUsing = OnRep_CurrentPopUpInteractState)
	EPopUpInteract CurrentPopUpInteractState;

	UFUNCTION()
	virtual void OnRep_CurrentPopUpInteractState();
//~ End PopUp
	
//~ Begin Stats
public:
	
	UFUNCTION(Category = Stats, BlueprintCallable)
	const TArray<FStatInfo>& GetPlayerStats() const { return PlayerStats; }
	
	UFUNCTION(Category = Stats, BlueprintCallable)
	FStatInfo& GetStatInfoRef(const FName& InStatType);

	UFUNCTION(Category = Stats, BlueprintCallable)
	void OverridePlayerStats(const TArray<FStatInfo>& InPlayerStats);

	UFUNCTION(Category = Stats, BlueprintCallable)
	void AddStatValue(const FName& InStatType, const float InValue);

protected:

	UPROPERTY(Replicated)
	TArray<FStatInfo> PlayerStats;
//~ End Stats
};
