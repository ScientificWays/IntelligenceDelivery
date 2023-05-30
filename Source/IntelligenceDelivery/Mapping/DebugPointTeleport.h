// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "DebugPointTeleport.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ADebugPointTeleport : public AMappingActor_Base
{
	GENERATED_BODY()

public:

	ADebugPointTeleport();

	UFUNCTION(BlueprintCallable)
	const FName& GetTeleportDebugLabel() const
	{
		return TeleportDebugLabel;
	}
protected:

	UPROPERTY(Category = "Properties", EditInstanceOnly)
	FName TeleportDebugLabel;
};
