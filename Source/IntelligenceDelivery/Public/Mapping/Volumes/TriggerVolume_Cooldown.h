// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/DelegateTypes.h"
//#include "Framework/FrameworkTypes.h"

#include "TriggerVolume_Cooldown.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ATriggerVolume_Cooldown : public ATriggerVolume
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
	
	UPROPERTY(Category = Trigger, EditAnywhere, BlueprintReadWrite)
	float TriggerCooldown;
	
	UPROPERTY(Category = Trigger, BlueprintAssignable, meta = (DisplayName = "On Cooldown Expired"))
	FDefaultEventSignature OnCooldownExpiredDelegate;

protected:
	void OnCooldownExpired();

	UFUNCTION()
	void OnOverlapCallback(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult);

	FScriptDelegate OverlapDelegate;

	FTimerHandle CooldownHandle;
//~ End Trigger
};
