// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Widgets/IDWidget_MenuCommon.h"

#include "IDWidget_Menu.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidget_Menu : public UIDWidget_MenuCommon
{
	GENERATED_BODY()
	
//~ Begin Party
public:

	UFUNCTION(Category = "Party", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "TogglePartyUserInfo"))
	void BP_TogglePartyUserInfo(const FVector2D& InPosition, const FUniqueNetIdRepl& InUniqueNetId);

	UFUNCTION(Category = "Party", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "TogglePartyCreate"))
	void BP_TogglePartyCreate(const bool bEnable);
//~ End Party
};
