// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDLevelScriptActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDLevelScriptActor : public ALevelScriptActor
{
	GENERATED_BODY()

public:

	AIDLevelScriptActor();
	
//~ Begin Initialize
public:

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "HandlePreGameSetup (Persistent Level)"))
	void K2_HandlePreGameSetup_PersistentLevel(class AIDGameMode* InIDGameMode, class AIDGameState* InIDGameState);
	
protected:
	virtual void PreInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Requests
public:

	UFUNCTION(Category = "Requests", BlueprintCallable, BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "HandleCustomRequest (IDLevelScriptActor)", AutoCreateRefTerm = "InRequestType"))
	int32 K2_HandleCustomRequest(const FName& InRequestType, UObject* InOptionalObject = nullptr);
//~ End Requests

//~ Begin Events
public:

	// Call order: Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseStarted"))
	void K2_OnPhaseStarted(const FName& InPhase);

	// Call order: Ended->Started, AIDGameMode->AIDLevelScriptActor->AIDGameState
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseEnded"))
	void K2_OnPhaseEnded(const FName& InPhase);
	
	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterSpawn"))
	void K2_OnPlayerCharacterSpawn(class APlayerCharacter* InPlayerCharacter);
//~ End Events

//~ Begin Levels
public:

	UFUNCTION(Category = "Levels", BlueprintCallable, meta = (WorldContext = "InWCO", DisplayName = "LoadStreamLevelArraySync (by Object Reference)"))
	void LoadStreamLevelArraySync(const UObject* InWCO, const TArray<TSoftObjectPtr<UWorld>>& InLevelArray, bool bInMakeVisibleAfterLoad = true);

	UFUNCTION(Category = "Levels", BlueprintCallable, meta = (WorldContext = "InWCO", DisplayName = "UnLoadStreamLevelArraySync (by Object Reference)"))
	void UnLoadStreamLevelArraySync(const UObject* InWCO, const TArray<TSoftObjectPtr<UWorld>>& InLevelArray);
//~ End Levels
};
