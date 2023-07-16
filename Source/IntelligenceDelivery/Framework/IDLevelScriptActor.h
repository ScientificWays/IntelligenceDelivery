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

//~ Begin Events
public:

	//UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "PostInitMappingActors"))
	//void K2_PostInitMappingActors();
	
	//UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseChanged"))
	//void K2_OnPhaseChanged(const FName& FromPhase, const FName& ToPhase);

	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterSpawn"))
	void K2_OnPlayerCharacterSpawn(class APlayerCharacter* InPlayerCharacter);
//~ End Events

//~ Begin Phases
public:

	UFUNCTION(Category = "Phases", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanEndPhase", AutoCreateRefTerm = "InPhase"))
	bool K2_CanEndPhase(const FName& InPhase) const;
//~ End Phases
	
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
