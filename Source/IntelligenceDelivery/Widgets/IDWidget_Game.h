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

	UFUNCTION(Category = "Extra", BlueprintImplementableEvent, BlueprintCallable)
	void SetExtraWidget(EExtraWidgetType InType);
//~ End Extra
};
