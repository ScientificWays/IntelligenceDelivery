// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/AI/IDAIController.h"

#include "IDAIController_NPC.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDAIController_NPC : public AIDAIController
{
	GENERATED_BODY()

public:

	AIDAIController_NPC();
	
//~ Begin Info
public:
	const FTeamIdentity& GetTeamIdentity() const override; // IControllerInterface
//~ End Info
};
