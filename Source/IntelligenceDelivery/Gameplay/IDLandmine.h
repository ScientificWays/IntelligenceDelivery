// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDLandmine.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDLandmine : public AActor
{
	GENERATED_BODY()
	
public:	

	AIDLandmine();
	
//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor
//~ End Initialize

//~ Begin Overlap
protected:
	virtual void NotifyActorBeginOverlap(AActor* InOtherActor) override; // AActor
	virtual void NotifyActorEndOverlap(AActor* InOtherActor) override; // AActor
//~ End Overlap

//~ Begin Mesh
protected:

	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> LandmineMesh;
//~ End Mesh

//~ Begin Trigger
public:
	
	UFUNCTION(Category = "Trigger", BlueprintCallable)
	void SetTriggerRadius(float InRadius);
	
	UFUNCTION(Category = "Trigger", BlueprintCallable)
	void SetTriggerDelay(float InDelay);
	
	UFUNCTION(Category = "Trigger", BlueprintCallable)
	void ForceDetonate();
	
protected:

	UFUNCTION(Category = "Trigger", BlueprintNativeEvent, meta = (DisplayName = "CanDetonateFrom"))
	bool BP_CanDetonateFrom(AActor* InActor);
	
	UFUNCTION(Category = "Trigger", BlueprintImplementableEvent, meta = (DisplayName = "OnBeginDetonate"))
	void BP_OnBeginDetonate();
	
	UFUNCTION(Category = "Trigger", BlueprintImplementableEvent, meta = (DisplayName = "OnCancelDetonate"))
	void BP_OnCancelDetonate();
	
	UFUNCTION(Category = "Trigger", BlueprintImplementableEvent, meta = (DisplayName = "OnDetonate"))
	void BP_OnDetonate();
	
	UPROPERTY(Category = "Trigger", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USphereComponent> TriggerCollision;

	UPROPERTY(Category = "Trigger", EditAnywhere, BlueprintReadOnly)
	float TriggerDelay;
	
	UPROPERTY(Category = "Trigger", BlueprintReadOnly)
	TSet<AActor*> TriggerCurrentOverlapSet;

	UPROPERTY(Category = "Trigger", EditAnywhere, BlueprintReadOnly)
	float InitialActivateDelay;

	bool bDetonated;
	FTimerHandle TriggerDelayHandle;
	FTimerHandle InitialActivateDelayHandle;
//~ End Trigger
};
