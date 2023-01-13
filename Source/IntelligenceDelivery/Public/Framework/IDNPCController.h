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

//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	const bool IsEnemy(AController* InController) const override; // ITeamInterface
//~ End Team
};
