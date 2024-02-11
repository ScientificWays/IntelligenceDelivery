// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDWidget_ItemHint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_ItemHint : public UUserWidget
{
	GENERATED_BODY()

//~ Begin Initialize
public:

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent, BlueprintCosmetic, meta = (DisplayName = "SetPickupData"))
	void BP_SetPickupData(const struct FItemPickupData& InPickupData);
//~ End Initialize
};
