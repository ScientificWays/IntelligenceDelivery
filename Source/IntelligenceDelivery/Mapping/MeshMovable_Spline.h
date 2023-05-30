// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MeshMovable_Base.h"

#include "MeshMovable_Spline.generated.h"

/**
 *
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMeshMovable_Spline : public AMeshMovable_Base
{
	GENERATED_BODY()
	
public:	

	AMeshMovable_Spline();
	
//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Move
public:
	
	UPROPERTY(Category = "Move", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USplineComponent> SplineComponent;

protected:
	virtual void UpdateMeshTransform(const bool bSweep = false, FHitResult* OutSweepHitResult = nullptr) override; // AMeshMovable_Base
//~ End Move
};
