// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDGameWidget.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDGameWidget : public UUserWidget
{
	GENERATED_BODY()
		
//~ Begin Extra
public:

	UFUNCTION(Category = "Extra", BlueprintImplementableEvent, BlueprintCallable)
	void SetExtraWidget(EExtraWidgetType InType);
//~ End Extra
};
