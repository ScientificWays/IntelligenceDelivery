// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Widgets/IDWidget_MenuCommon.h"

#include "IDWidget_Lobby.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_Lobby : public UIDWidget_MenuCommon
{
	GENERATED_BODY()
		
//~ Begin ClassSelect
public:
	
	UFUNCTION(Category = "ClassSelect", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "ToggleClassSelect"))
	void K2_ToggleClassSelect(const bool bEnable);
//~ End ClassSelect
};
