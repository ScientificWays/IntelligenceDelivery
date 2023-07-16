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
	
//~ Begin Editor
protected:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override;
#endif // WITH_EDITOR
//~ End Editor
	
//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Move
public:
	
	UPROPERTY(Category = "Move", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USplineComponent> SplineComponent;

	UPROPERTY(Category = "Properties | Move", EditAnywhere, BlueprintReadWrite)
	bool bUpdatePivotLocation;
	
	UPROPERTY(Category = "Properties | Move", EditAnywhere, BlueprintReadWrite)
	bool bUpdatePivotRotation;

protected:
	virtual void UpdatePivotTransform(const bool bSweep = false, FHitResult* OutSweepHitResult = nullptr) override; // AMeshMovable_Base
//~ End Move
};
