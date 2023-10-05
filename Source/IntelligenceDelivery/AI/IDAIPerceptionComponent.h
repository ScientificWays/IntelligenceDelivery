// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "IDAIPerceptionComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAIPerceptionComponent : public UAIPerceptionComponent
{
	GENERATED_BODY()
	
public:

	UIDAIPerceptionComponent();
	
	//void GetDesiredPerceivedActors(TArray<AActor*>& OutActorArray, FIDAIPerceptionParams& InIDAIPerceptionParams);

	//AActor* GetNearestDesiredPerceivedActor(FIDAIPerceptionParams& InIDAIPerceptionParams);
};
