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

public:

	UIDWidget_HUD();

//~ Begin Visibility
public:

	UFUNCTION(Category = "Visibility", BlueprintCallable, BlueprintNativeEvent, BlueprintCosmetic, meta = (DisplayName = "Update HUD Visibility"))
	void BP_UpdateHUDVisibility(const bool bInNewVisible);
//~ End Visibility
};
