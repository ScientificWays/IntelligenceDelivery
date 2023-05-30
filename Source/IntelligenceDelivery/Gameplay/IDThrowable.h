// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDThrowable.generated.h"

/**
*
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDThrowable : public AActor
{
	GENERATED_BODY()

public:

	AIDThrowable();
	
//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Mesh
protected:

	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> ThrowableMesh;
//~ End Mesh

//~ Begin Movement
protected:

	UFUNCTION()
	void OnMeshHit(UPrimitiveComponent* InHitComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComp, FVector InNormalImpulse, const FHitResult& InHitResult);

	UPROPERTY(Category = Movement, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(Category = Movement, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<URotatingMovementComponent> RotatingMovement;
//~ Begin Movement
};
