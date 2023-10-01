// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "Interfaces/PercentageInterface.h"

#include "PathNode.generated.h"

/**
 *  These actors are used to calculate path progress for gamemodes like Delivery
 */
UCLASS()
class INTELLIGENCEDELIVERY_API APathNode : public AMappingActor_Base, public IPercentageInterface
{
	GENERATED_BODY()
	
public:	

	APathNode(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize
	
//~ Begin Properties
public:
	virtual float K2_GetPercentageMin_Implementation() const override { return PathPercentage; } // IPercentageInterface
	virtual float K2_GetPercentageMax_Implementation() const override { return PathPercentage; } // IPercentageInterface
	
	//UFUNCTION(Category = "Properties", BlueprintCallable)
	//float GetPathFraction() const { return PathFraction; }

protected:
	
	UPROPERTY(Category = "Properties", EditInstanceOnly, meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float PathPercentage;
	
	//UPROPERTY(Category = "Properties", EditInstanceOnly, meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	//float PathFraction;
//~ End Properties
};
