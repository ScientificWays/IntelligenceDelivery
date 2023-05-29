// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Widgets/IDWidget_GameCommon.h"

#include "IDWidget_ItemHint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_ItemHint : public UIDWidget_GameCommon
{
	GENERATED_BODY()

//~ Begin Initialize
public:

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent)
	void SetItem(const FInventoryItem& InItem);
//~ End Initialize
};
