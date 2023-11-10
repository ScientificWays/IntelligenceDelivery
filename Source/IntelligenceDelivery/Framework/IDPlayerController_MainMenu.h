// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"
#include "Framework/Types_Delegates.h"

#include "Framework/IDPlayerController_Base.h"

#include "IDPlayerController_MainMenu.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDPlayerController_MainMenu : public AIDPlayerController_Base
{
	GENERATED_BODY()

public:

	AIDPlayerController_MainMenu();
		
//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin ClassSelect
public:
	
	UFUNCTION(Category = "ClassSelect", BlueprintCallable)
	bool TrySelectUniqueSlotClass_Request(int32 InClassArrayIndex);
	
protected:
	
	UFUNCTION(Server, UnReliable)
	void Server_TrySelectUniqueSlotClass(int32 InClassArrayIndex);
//~ End ClassSelect
};
