// Scientific Ways

#include "AI/IDNavLinkCustomComponent.h"

UIDNavLinkCustomComponent::UIDNavLinkCustomComponent()
{
	
}

//~ Begin Update
void UIDNavLinkCustomComponent::BP_SetLinkData(const FVector& InRelativeStart, const FVector& InRelativeEnd, ENavLinkDirection::Type InDirection)
{
	if (HasBegunPlay())
	{
		SetLinkData(InRelativeStart, InRelativeEnd, InDirection);
	}
	else
	{
		LinkRelativeStart = InRelativeStart;
		LinkRelativeEnd = InRelativeEnd;
		LinkDirection = InDirection;
	}
}

void UIDNavLinkCustomComponent::SetMoveFinishedLink(FOnMoveFinishedLink const& InDelegate)
{
	OnMoveFinishedLink = InDelegate;
}

bool UIDNavLinkCustomComponent::OnLinkMoveStarted(UObject* InPathingAgent, const FVector& InDestinationPoint) // INavLinkCustomInterface
{
	return Super::OnLinkMoveStarted(InPathingAgent, InDestinationPoint);


}

void UIDNavLinkCustomComponent::OnLinkMoveFinished(UObject* InPathingAgent) // INavLinkCustomInterface
{
	Super::OnLinkMoveFinished(InPathingAgent);

	if (OnMoveFinishedLink.IsBound())
	{
		OnMoveFinishedLink.Execute(this, InPathingAgent);
	}
}
//~ End Update

//~ Begin Filter
void UIDNavLinkCustomComponent::SetLinkFilter(FLinkFilter const& InDelegate)
{
	LinkFilter = InDelegate;
}

bool UIDNavLinkCustomComponent::IsLinkPathfindingAllowed(const UObject* InQuerier) const // INavLinkCustomInterface
{
	if (LinkFilter.IsBound())
	{
		return LinkFilter.Execute(this, InQuerier);
	}
	else
	{
		return Super::IsLinkPathfindingAllowed(InQuerier);
	}
}
//~ End Filter
