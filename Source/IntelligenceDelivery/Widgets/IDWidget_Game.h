// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Widgets/IDWidget_GameCommon.h"

#include "IDWidget_Game.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_Game : public UIDWidget_GameCommon
{
	GENERATED_BODY()
		
//~ Begin Extra
public:

	UFUNCTION(Category = "Extra", BlueprintImplementableEvent, BlueprintCallable, BlueprintCosmetic, meta = (DisplayName = "SetExtraWidget"))
	void K2_SetExtraWidget(EExtraWidgetType InType);
//~ End Extra

//~ Begin Events
public:

	UFUNCTION(Category = "Events", BlueprintImplementableEvent, BlueprintCallable, BlueprintCosmetic, meta = (DisplayName = "ShowPawnDiedMessage"))
	void K2_ShowPawnDiedMessage(TSubclassOf<APawn> InDiedPawnClass, TSubclassOf<UDamageType> InLastHitByDamageType, class AIDPlayerState* InDiedPlayerState, APawn* InInstigatorPawn);
	
	UFUNCTION(Category = "Events", BlueprintImplementableEvent, BlueprintCallable, BlueprintCosmetic, meta = (DisplayName = "ShowPlayerCharacterIncappedMessage"))
	void K2_ShowPlayerCharacterIncappedMessage(class APlayerCharacter* InPlayerCharacter, TSubclassOf<UDamageType> InLastHitByDamageType, APawn* InInstigatorPawn);
	
	UFUNCTION(Category = "Events", BlueprintImplementableEvent, BlueprintCallable, BlueprintCosmetic, meta = (DisplayName = "ShowPlayerCharacterRevivedMessage"))
	void K2_ShowPlayerCharacterRevivedMessage(class APlayerCharacter* InRevivedPlayerCharacter, class APlayerCharacter* InInstigatorPlayerCharacter);
//~ End Events
		
//~ Begin Chat
public:

	UFUNCTION(Category = "Chat", BlueprintImplementableEvent, BlueprintCallable, BlueprintCosmetic, meta = (DisplayName = "OpenChat"))
	void K2_OpenChat(const bool bTeamMode);
//~ End Chat
};
