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

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "HandlePreGameSetup"))
	void K2_HandlePreGameSetup();
//~ End Initialize
	
//~ Begin Requests
public:

	UFUNCTION(Category = "Requests", BlueprintCallable, BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "HandleCustomRequest (IDLevelScriptActor)", AutoCreateRefTerm = "InRequestType"))
	int32 K2_HandleCustomRequest(const FName& InRequestType, UObject* InOptionalObject = nullptr);
//~ End Requests

//~ Begin Events
public:
	
	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseStarted"))
	void K2_OnPhaseStarted(const FName& InPhase);

	UFUNCTION(Category = "Phases", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseEnded"))
	void K2_OnPhaseEnded(const FName& InPhase);
	
	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterSpawn"))
	void K2_OnPlayerCharacterSpawn(class APlayerCharacter* InPlayerCharacter);
//~ End Events

//~ Begin Skin
public:

	UFUNCTION(Category = "Skin", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetCharacterSkinType"))
	ECharacterSkinType K2_GetCharacterSkinType(class AIDCharacter_Base* InCharacter);
//~ End Skin

//~ Begin Cached
public:
	void SetIDGameMode(class AIDGameMode* InIDGameMode) { IDGameMode = InIDGameMode; }
	void SetIDGameState(class AIDGameState* InIDGameState) { IDGameState = InIDGameState; }
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class AIDGameMode> IDGameMode;

	UPROPERTY(Category = "Cached", BlueprintReadOnly, Transient)
	TObjectPtr<class AIDGameState> IDGameState;
//~ Begin Cached
};
