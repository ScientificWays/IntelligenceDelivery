// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/Volumes/IDTriggerVolume_Base.h"

#include "TriggerVolume_Cooldown.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ATriggerVolume_Cooldown : public AIDTriggerVolume_Base
{
	GENERATED_BODY()
	
public:

	ATriggerVolume_Cooldown();
	
//~ Begin Initialize
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Trigger
public:
	
	UFUNCTION(Category = "Trigger", BlueprintCallable)
	bool IsOnCooldown() const { return bOnCooldown; }
	
	UPROPERTY(Category = "Trigger", EditAnywhere, BlueprintReadWrite)
	float TriggerCooldown;
	
	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On Cooldown Expired"))
	FDefaultEventSignature OnCooldownExpiredDelegate;

protected:
	virtual void NotifyActorBeginOverlap(AActor* InOtherActor) override; // AActor
	void OnCooldownExpired();
	
	UPROPERTY()
	bool bOnCooldown;
	
	FTimerHandle CooldownHandle;
//~ End Trigger
};
