// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Widgets/IDWidget_GameCommon.h"

#include "IDWidget_HUD.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_HUD : public UIDWidget_GameCommon
{
	GENERATED_BODY()

//~ Begin Visibility
public:

	UFUNCTION(Category = "Visibility", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "SetHUDVisibility"))
	void K2_SetHUDVisibility(const bool bVisible);
//~ End Visibility
};
