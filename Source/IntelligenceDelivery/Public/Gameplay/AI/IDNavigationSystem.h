// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDNavigationSystem.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDNavigationSystem : public UNavigationSystemV1
{
	GENERATED_BODY()

public:

	void UpdateNavigationBoundsForSquare(class AAreaSquareBase* InAreaSquare, FNavigationBoundsUpdateRequest::Type InRequestType);

	bool GetPolysInBox(const FBox& InSearchBox, TArray<FNavPoly>& OutPolyArray, FSharedConstNavQueryFilter InFilter = nullptr, const UObject* InOwner = nullptr) const;
	
};
