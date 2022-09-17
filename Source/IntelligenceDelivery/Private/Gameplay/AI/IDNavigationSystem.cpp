// Scientific Ways

#include "Gameplay/AI/IDNavigationSystem.h"

#include "Procedural/AreaSquareBase.h"

void UIDNavigationSystem::UpdateNavigationBoundsForSquare(AAreaSquareBase* InAreaSquare, FNavigationBoundsUpdateRequest::Type InRequestType)
{
	if (!InAreaSquare || IsNavigationSystemStatic())
	{
		return;
	}
	FNavigationBoundsUpdateRequest UpdateRequest;

	UpdateRequest.NavBounds.UniqueID = InAreaSquare->GetUniqueID();

	UpdateRequest.NavBounds.AreaBox = InAreaSquare->GetSquareBounds();

	UpdateRequest.NavBounds.Level = InAreaSquare->GetLevel();

	UpdateRequest.NavBounds.SupportedAgents = FNavAgentSelector();

	UpdateRequest.UpdateRequest = InRequestType;

	AddNavigationBoundsUpdateRequest(UpdateRequest);
}

bool UIDNavigationSystem::GetPolysInBox(const FBox& InSearchBox, TArray<FNavPoly>& OutPolyArray, FSharedConstNavQueryFilter InFilter, const UObject* InOwner) const
{
	//SCOPE_CYCLE_COUNTER(STAT_Navigation_QueriesTimeSync);

	if (ARecastNavMesh* RecastNavData = Cast<ARecastNavMesh>(MainNavData))
	{
		return RecastNavData->GetPolysInBox(InSearchBox, OutPolyArray, InFilter, InOwner);
	}
	else
	{
		return false;
	}
}
