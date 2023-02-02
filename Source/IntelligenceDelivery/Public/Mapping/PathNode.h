// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/IDLevelActor.h"

#include "PathNode.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API APathNode : public AIDLevelActor
{
	GENERATED_BODY()
	
public:	

	APathNode(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize
	
//~ Begin Editor
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin MapActor
public:

	UFUNCTION(Category = "MapActor", BlueprintCallable)
	float GetPathPercentage() const { return PathPercentage; }
	
	UFUNCTION(Category = "MapActor", BlueprintCallable)
	float GetPathFraction() const { return PathFraction; }

protected:
	
	UPROPERTY(Category = "MapActor", EditInstanceOnly, meta = (ClampMin = "0.0", ClampMax = "100.0", UIMin = "0.0", UIMax = "100.0"))
	float PathPercentage;
	
	UPROPERTY(Category = "MapActor", EditInstanceOnly, meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float PathFraction;
//~ End MapActor
};
