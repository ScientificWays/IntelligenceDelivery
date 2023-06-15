// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/IDAIController.h"

#include "IDAIController_Building.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDAIController_Building : public AIDAIController
{
	GENERATED_BODY()

public:

	AIDAIController_Building();
	
//~ Begin Info
public:
	const FTeamIdentity& GetTeamIdentity() const override; // IControllerInterface
//~ End Info
	
//~ Begin Pawn
protected:
	virtual void OnPossess(APawn* InPawn) override; // AController
	virtual void OnUnPossess() override; // AController
//~ End Pawn

};
