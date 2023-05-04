// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "Gameplay/Types_Gameplay.h"

#include "IDHUDWidget.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDHUDWidget : public UUserWidget
{
	GENERATED_BODY()

//~ Begin Visibility
public:

	UFUNCTION(Category = "Visibility", BlueprintImplementableEvent, BlueprintCallable)
	void SetHUDVisibility(const bool bVisible);
//~ End Visibility
};
