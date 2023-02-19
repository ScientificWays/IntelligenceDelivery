// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDTripmine.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDTripmine : public AActor
{
	GENERATED_BODY()
	
public:	

	AIDTripmine();
	
//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Mesh
protected:

	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> TripmineMesh;
//~ End Mesh

//~ Begin Beam
public:
	
	UFUNCTION(Category = Beam, BlueprintCallable)
	void SetBeamLength(float InLength);
	
	UFUNCTION(Category = Beam, BlueprintCallable)
	void SetBeamWidth(float InWidth);
	
	UFUNCTION(Category = Beam, BlueprintCallable)
	void SetBeamLengthFromTrace(float InMaxLength);
	
protected:
	
	UFUNCTION()
	void UpdateBeam();

	UPROPERTY(Category = Beam, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> BeamAttachmentComponent;

	UPROPERTY(Category = Beam, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> BeamCollisionComponent;

	UPROPERTY(Category = Beam, EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UNiagaraComponent> BeamFXComponent;

	UPROPERTY(Category = Beam, EditAnywhere, BlueprintReadOnly)
	float BeamLength;

	UPROPERTY(Category = Beam, EditAnywhere, BlueprintReadOnly)
	float BeamWidth;

	UPROPERTY(Category = Beam, EditAnywhere, BlueprintReadOnly)
	float BeamActivateDelay;

	FTimerHandle BeamActivateDelayHandle;
//~ End Beam
};
