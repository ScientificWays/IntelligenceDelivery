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
	
//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
	virtual void Destroyed() override; // AActor
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Mesh
protected:

	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> LandmineMesh;
//~ End Mesh

//~ Begin Trigger
public:
	
	UFUNCTION(Category = Trigger, BlueprintCallable)
	void SetTriggerRadius(float InRadius);
	
	UFUNCTION(Category = Trigger, BlueprintCallable)
	void SetTriggerDelay(float InDelay);
	
	UFUNCTION(Category = Trigger, BlueprintCallable)
	void ForceDetonate();
	
protected:
	
	UFUNCTION(Category = Trigger, BlueprintImplementableEvent, meta = (DisplayName = "CanDetonateFrom"))
	bool K2_CanDetonateFrom(AActor* InActor, UPrimitiveComponent* InComponent);
	
	UFUNCTION(Category = Trigger, BlueprintImplementableEvent, meta = (DisplayName = "OnBeginDetonate"))
	void K2_OnBeginDetonate();
	
	UFUNCTION(Category = Trigger, BlueprintImplementableEvent, meta = (DisplayName = "OnCancelDetonate"))
	void K2_OnCancelDetonate();
	
	UFUNCTION(Category = Trigger, BlueprintImplementableEvent, meta = (DisplayName = "OnDetonate"))
	void K2_OnDetonate();
	
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult);
	
	UFUNCTION()
	void OnTriggerEndOverlap(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex);
	
	UPROPERTY(Category = Trigger, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USphereComponent> TriggerCollision;

	UPROPERTY(Category = Trigger, EditAnywhere, BlueprintReadOnly)
	float TriggerDelay;
	
	UPROPERTY(Category = Trigger, BlueprintReadOnly)
	TSet<AActor*> TriggerCurrentOverlapSet;

	UPROPERTY(Category = Trigger, EditAnywhere, BlueprintReadOnly)
	float InitialActivateDelay;

	FTimerHandle TriggerDelayHandle;
	FTimerHandle InitialActivateDelayHandle;
//~ End Trigger
};
