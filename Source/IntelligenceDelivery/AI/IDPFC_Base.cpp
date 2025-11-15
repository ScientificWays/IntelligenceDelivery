// Scientific Ways

#include "AI/IDPFC_Base.h"

#include "Gameplay/Characters/IDCMC_Base.h"

UIDPFC_Base::UIDPFC_Base()
{
	
}

//~ Begin Movement
void UIDPFC_Base::SetNavMovementInterface(INavMovementInterface* InNavMoveInterface) // UPathFollowingComponent
{
	Super::SetNavMovementInterface(InNavMoveInterface);

	BaseCMC = Cast<UIDCMC_Base>(MovementComp);
}

void UIDPFC_Base::FollowPathSegment(float InDeltaTime) // UPathFollowingComponent
{
	if (BaseCMC && BaseCMC->IsOnLadder())
	{
		const FVector LadderVelocity = BaseCMC->GetCurrentLadderMovementVelocityForAI(InDeltaTime);
		BaseCMC->RequestDirectMove(LadderVelocity, false);

		UpdateMoveFocus();
	}
	else
	{
		Super::FollowPathSegment(InDeltaTime);
	}
}

void UIDPFC_Base::OnMoveBlockedBy(const FHitResult& InBlockingHit) // IPathFollowingAgentInterface
{
	Super::OnMoveBlockedBy(InBlockingHit);


}
//~ End Movement

//~ Begin Links
void UIDPFC_Base::StartUsingCustomLink(INavLinkCustomInterface* InCustomNavLink, const FVector& InDestinationPoint) // UPathFollowingComponent
{
	Super::StartUsingCustomLink(InCustomNavLink, InDestinationPoint);

	
}

void UIDPFC_Base::FinishUsingCustomLink(INavLinkCustomInterface* InCustomNavLink) // UPathFollowingComponent
{
	Super::FinishUsingCustomLink(InCustomNavLink);


}
//~ End Links
