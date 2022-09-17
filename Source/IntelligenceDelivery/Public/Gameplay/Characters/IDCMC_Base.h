// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDCMC_Base.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCMC_Base : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:

	UIDCMC_Base();
	
//~ Begin Tick
protected:
	void TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) override; // UActorComponent
//~ End Tick

//~ Begin Repulsion
protected:
	void ApplyRepulsionForce(float InDeltaTime) override; // UCharacterMovementComponent

	UPROPERTY(Category = Repulsion, EditDefaultsOnly, BlueprintReadWrite)
	float RepulsionCharacterScale;
//~ End Repulsion
};
