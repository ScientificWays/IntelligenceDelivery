// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "Gameplay/Types_Gameplay.h"

#include "ItemHintWidget.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UItemHintWidget : public UUserWidget
{
	GENERATED_BODY()

//~ Begin Initialize
public:

	UFUNCTION(Category = "Initialize", BlueprintImplementableEvent)
	void SetItem(const FInventoryItem& InItem);
//~ End Initialize
};
