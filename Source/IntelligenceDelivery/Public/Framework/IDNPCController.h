// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/AI/IDAIController.h"

#include "IDNPCController.generated.h"

class UCrowdFollowingComponent;
class UCrowdManager;
struct FAIGridPoint;

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDNPCController : public AIDAIController
{
	GENERATED_BODY()

public:

	AIDNPCController();

//~ Begin Info
public:
	const FTeamIdentity& GetTeamIdentity() const override; // IControllerInterface
//~ End Info
};
