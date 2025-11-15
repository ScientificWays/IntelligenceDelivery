// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDPFC_Base.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDPFC_Base : public UCrowdFollowingComponent
{
	GENERATED_BODY()
	
public:

	UIDPFC_Base();
	
//~ Begin Movement
protected:
	virtual void SetNavMovementInterface(INavMovementInterface* InNavMoveInterface) override; // UPathFollowingComponent
	virtual void FollowPathSegment(float InDeltaTime) override; // UPathFollowingComponent
	virtual void OnMoveBlockedBy(const FHitResult& InBlockingHit) override; // IPathFollowingAgentInterface
//~ End Movement

//~ Begin Links
protected:
	virtual void StartUsingCustomLink(INavLinkCustomInterface* InCustomNavLink, const FVector& InDestinationPoint) override; // UPathFollowingComponent
	virtual void FinishUsingCustomLink(INavLinkCustomInterface* InCustomNavLink) override; // UPathFollowingComponent
//~ End Links

//~ Begin Cached
protected:

	UPROPERTY()
	TObjectPtr<class UIDCMC_Base> BaseCMC;
//~ End Cached
};
