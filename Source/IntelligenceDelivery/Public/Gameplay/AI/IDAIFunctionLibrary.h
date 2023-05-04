// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "IDAIFunctionLibrary.generated.h"

/**
* 
*/
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAIFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	static AActor* GetNearestHumanPlayer(AActor* InOwnerActor, const TArray<FUniqueSlot>& InPlayerSlotArray);

	/** Get number of sight sense owners from InWatchersSlotArray, which perceived InActor*/
	static uint32 GetNumberOfWatchers(AActor* InActor, const TArray<FUniqueSlot>& InWatchersSlotArray);
	

	static AActor* GetLeastVisibleActorFrom(const TArray<FUniqueSlot>& InPlayerSlotArray, TArray<FGameplayTag>& InIgnoreActorsWithTagsArray);

};
