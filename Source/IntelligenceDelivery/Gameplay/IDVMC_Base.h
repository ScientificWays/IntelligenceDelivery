// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"
#include "Framework/Types_Delegates.h"

#include "ChaosWheeledVehicleMovementComponent.h"

#include "IDVMC_Base.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDVMC_Base : public UChaosWheeledVehicleMovementComponent
{
	GENERATED_BODY()

public:

	UIDVMC_Base();
	
//~ Begin Initialize
protected:
	virtual void OnRegister() override; // UActorComponent
	virtual void BeginPlay() override; // UActorComponent
//~ End Initialize
	
//~ Begin Tick
protected:
	virtual void TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) override; // UActorComponent
//~ End Tick
	
//~ Begin Input
public:
	virtual void SetDriverInput_Replicated(float InForwardValue, float InRightValue);
	virtual void SetHandbrakeInput_Replicated(bool bInEnabled);
protected:
	
	UFUNCTION(Server, Reliable)
	void Server_SetDriverInput(float InForwardValue, float InRightValue);
	
	UFUNCTION(Server, Reliable)
	void Server_SetHandbrakeInput(bool bInEnabled);

	float DriverInputForwardValue;
	float DriverInputRightValue;
//~ End Input

//~ Begin Cached
protected:

	UPROPERTY()
	TObjectPtr<class AIDVehicle> IDVehicleOwner;
//~ End Cached
};
