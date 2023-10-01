// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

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

	UFUNCTION(Category = "Sight", BlueprintCallable)
	static int32 GetActorObserversNumFromActorArray(const AActor* InActor, const TArray<AActor*>& InActorArray);

//~ Begin Blackboard
public:

	UFUNCTION(Category = "Blackboard", BlueprintCallable)
	static float GetDistanceBetweenTwoBlackboardKeys(const UBlackboardComponent* InBlackboard, const FBlackboardKeySelector& InA, const FBlackboardKeySelector& InB, const bool bInSquared = true, const bool bInHorizontal = false);
//~ End Blackboard
};
