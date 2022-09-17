// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDSplineComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDSplineComponent : public USplineComponent
{
	GENERATED_BODY()
	
//~ Begin Update
public:
#if WITH_EDITOR
	FSimpleDelegate OnUpdateDelegate;
#endif // WITH_EDITOR

protected:
	void UpdateSpline() override; // USplineComponent
//~ End Update
};
