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

//~ Begin Chat
public:

	UFUNCTION(Category = "Chat", BlueprintImplementableEvent, BlueprintCallable, BlueprintCosmetic, meta = (DisplayName = "OpenChat"))
	void K2_OpenChat(const bool bTeamMode);
//~ End Chat

//~ Begin ScreenMessages
public:

	UFUNCTION(Category = "ScreenMessages", BlueprintImplementableEvent, BlueprintCallable, BlueprintCosmetic, meta = (DisplayName = "ShowScreenMessage", AutoCreateRefTerm = "InMessageText"))
	void K2_ShowScreenMessage(const FText& InMessageText, UTexture2D* InOverrideIcon, USoundBase* InOverrideSound);
//~ End ScreenMessages
};
