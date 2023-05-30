// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MeshMovable_Base.h"

#include "MeshMovable_Rotate.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMeshMovable_Rotate : public AMeshMovable_Base
{
	GENERATED_BODY()
	
public:	

	AMeshMovable_Rotate();
	
//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Move
public:

	UFUNCTION(Category = "Move", BlueprintCallable)
	void SetDeltaRotation(const FRotator& InRotation);
	
	UPROPERTY(Category = "Move", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> PivotComponent;

protected:
	virtual EMoveDirection GetInteractStartMoveDirection() override; // AMeshMovable_Base
	virtual void UpdateMeshTransform(const bool bSweep = false, FHitResult* OutSweepHitResult = nullptr) override; // AMeshMovable_Base

	UPROPERTY(Category = "Properties|Move", EditAnywhere, BlueprintReadOnly)
	FRotator DeltaRotation;

	//FQuat InitialQuat;
	//FQuat DeltaQuat;
//~ End Move
};
