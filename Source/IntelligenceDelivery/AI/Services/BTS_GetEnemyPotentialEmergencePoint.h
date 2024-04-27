// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "BTS_GetEnemyPotentialEmergencePoint.generated.h"

/** If IDCrowdManager has acceptable last seen enemy loation, then this servece return this loacation
*   Else service will return random enemy emergence point (from some corner mainly)
*/
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetEnemyPotentialEmergencePoint : public UBTService
{
	GENERATED_BODY()
	
public:

	UBTS_GetEnemyPotentialEmergencePoint();

	UPROPERTY()
	class UIDCrowdManager* IDCrowdManager;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bEyeLocation = true;

	UPROPERTY(Category = "Settings", EditAnywhere)
	float AcceptableLastSeenEnemyLocationAge = 15.0f;

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutEnemyPotentialEmergencePointKey;

	UPROPERTY(Category = "Debug", EditAnywhere)
	bool bDrawDebug = false;

	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
};
