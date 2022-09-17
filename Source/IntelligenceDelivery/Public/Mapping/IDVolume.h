// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDVolume.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDVolume : public AVolume
{
	GENERATED_BODY()

public:	

	AIDVolume();

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Area
public:

	UFUNCTION(Category = MapActorBase, BlueprintCallable)
	virtual bool IsActorInside(AActor* InActor) const;
//~ End Area

//~ Begin Base
public:

	UFUNCTION(Category = MapActorBase, BlueprintCallable)
	bool IsEnabled() const { return bEnabled; }

protected:
	virtual void OnEnable() { bEnabled = true; }
	virtual void OnDisable() { bEnabled = false; }

	UPROPERTY(Category = MapActorBase, EditInstanceOnly)
	bool bEnabled;
//~ End Base
};
