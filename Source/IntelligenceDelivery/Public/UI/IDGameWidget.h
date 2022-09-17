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

public:

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetExtraWidget(EExtraWidgetType InType);
};
