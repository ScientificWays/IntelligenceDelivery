// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "UserSettings/EnhancedInputUserSettings.h"

#include "IDInputUserSettings.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDInputUserSettings : public UEnhancedInputUserSettings
{
	GENERATED_BODY()

//~ Begin Initialize
protected:
	virtual void Initialize(ULocalPlayer* InLocalPlayer) override; // UEnhancedInputUserSettings
//~ End Initialize
};
