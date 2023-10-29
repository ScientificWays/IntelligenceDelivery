// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "Interfaces/TeamInterface.h"

#include "IDPlayerState.generated.h"

USTRUCT(BlueprintType)
struct FPlayerValidStatTypesData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Stats", BlueprintReadOnly, EditDefaultsOnly)
	TArray<FName> ValidStatsArray = TArray<FName>();
};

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

	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "ForOptionalSpecificTeam"))
	const FPlayerValidStatTypesData& GetValidStatTypesData(const FName& ForOptionalSpecificTeam = NAME_None) const;

	//UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "ForOptionalSpecificTeam"))
	//const FPlayerStatInfo& GetStatInfo(const FName& InStatType, const FName& ForOptionalSpecificTeam = NAME_None) const;

	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "ForOptionalSpecificTeam", KeyWords = "GetStats"))
	const TArray<FPlayerStatInfo>& GetStatInfoArray(const FName& ForOptionalSpecificTeam = NAME_None) const;

	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "ForOptionalSpecificTeam", KeyWords = "GetStats"))
	FPlayerPerTeamStatsData& GetOrAddStatsData(const FName& ForOptionalSpecificTeam = NAME_None);
	
	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "InStatType, ForOptionalSpecificTeam", KeyWords = "GetStatInfo"))
	FPlayerStatInfo& GetOrAddStatInfo(const FName& InStatType, const FName& ForOptionalSpecificTeam = NAME_None);

	UFUNCTION(Category = "Stats", BlueprintCallable)
	void OverrideStatsDataArray(const TArray<FPlayerPerTeamStatsData>& InStatsDataArray);

	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "InStatType, ForOptionalSpecificTeam"))
	void AddStatValue(const FName& InStatType, const float InValue, const FName& ForOptionalSpecificTeam = NAME_None);

	UFUNCTION(Category = "Stats", BlueprintCallable, meta = (AutoCreateRefTerm = "InStatType, ForOptionalSpecificTeam"))
	static AIDPlayerState* GetPlayerWithMostStat(TArray<AIDPlayerState*> InPlayerStateArray, const FName& InStatType, FPlayerStatInfo& OutStatInfo);

protected:

	UPROPERTY(Category = "Stats", EditDefaultsOnly)
	bool bUsePerTeamStats;

	UPROPERTY(Category = "Stats", EditDefaultsOnly)
	TMap<FName, FPlayerValidStatTypesData> PerTeamValidStatTypesDataMap;

	UPROPERTY()
	bool bStatsWidgetActive;

	UPROPERTY(ReplicatedUsing = "OnRep_StatsDataArray")
	TArray<FPlayerPerTeamStatsData> StatsDataArray;

	UFUNCTION()
	virtual void OnRep_StatsDataArray();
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
