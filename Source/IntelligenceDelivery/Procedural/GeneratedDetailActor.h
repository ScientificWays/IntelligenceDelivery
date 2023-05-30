// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Architect.h"

#include "GeneratedDetailActor.generated.h"

/**
* 
*/
UCLASS()
class INTELLIGENCEDELIVERY_API AGeneratedDetailActor : public AActor
{
	GENERATED_BODY()
	
public:	

	AGeneratedDetailActor();

	UFUNCTION(BlueprintCallable)
	void Interact(UPrimitiveComponent* InInteractComponent)
	{
		OnInteract(InInteractComponent);

		InteractDelegate.Broadcast();
	}

	UFUNCTION(BlueprintCallable)
	void Activate()
	{
		OnActivate();

		ActivatedDelegate.Broadcast();
	}

	UFUNCTION(BlueprintCallable)
	void Deactivate()
	{
		OnDeactivate();

		DeactivatedDelegate.Broadcast();
	}

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	FVector GetForceFieldOffset(const bool bUpper);

	FProceduralEventSignature InteractDelegate;

	FProceduralEventSignature ActivatedDelegate;

	FProceduralEventSignature DeactivatedDelegate;

protected:

	UFUNCTION(BlueprintImplementableEvent)
	void OnInteract(UPrimitiveComponent* InInteractComponent);

	UFUNCTION(BlueprintImplementableEvent)
	void OnActivate();

	UFUNCTION(BlueprintImplementableEvent)
	void OnDeactivate();
};
