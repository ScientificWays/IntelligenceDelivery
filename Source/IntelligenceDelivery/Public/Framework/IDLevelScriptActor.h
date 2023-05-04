// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "Gameplay/Types_Gameplay.h"

#include "IDLevelScriptActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDLevelScriptActor : public ALevelScriptActor
{
	GENERATED_BODY()

//~ Begin Events
public:

	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "PostInitMappingActors"))
	void K2_PostInitMappingActors();
	
	//UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnPhaseChanged"))
	//void K2_OnPhaseChanged(const FName& FromPhase, const FName& ToPhase);

	UFUNCTION(Category = "Events", BlueprintImplementableEvent, meta = (DisplayName = "OnPlayerCharacterSpawn"))
	void K2_OnPlayerCharacterSpawn(class APlayableCharacter* InPlayerCharacter);
//~ End Events
	
//~ Begin CharacterSkin
public:

	UFUNCTION(Category = "CharacterSkin", BlueprintImplementableEvent, meta = (DisplayName = "GetCharacterSkinType"))
	ECharacterSkinType K2_GetCharacterSkinType(class AIDCharacter_Base* InCharacter);
//~ End CharacterSkin
};
