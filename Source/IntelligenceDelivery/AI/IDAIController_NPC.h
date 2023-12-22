// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/IDAIController_Character.h"

#include "IDAIController_NPC.generated.h"

/**
 *	Use this controller as base for NPC.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDAIController_NPC : public AIDAIController_Character
{
	GENERATED_BODY()

public:

	AIDAIController_NPC();
	
};
