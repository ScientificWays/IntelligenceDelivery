// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDPlayerInput.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDPlayerInput : public UEnhancedPlayerInput
{
	GENERATED_BODY()

public:

	UIDPlayerInput();

//~ Begin Initialize
protected:
	virtual void PostInitProperties() override; // UObject
//~ End Initialize
};
