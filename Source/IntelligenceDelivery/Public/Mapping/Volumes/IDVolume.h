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

	UFUNCTION(Category = "Common", BlueprintCallable)
	virtual bool IsActorInside(AActor* InActor) const;
//~ End Area

//~ Begin Base
public:

	UFUNCTION(Category = "Common", BlueprintCallable)
	bool IsEnabled() const { return bEnabled; }

protected:
	virtual void OnEnable() { bEnabled = true; }
	virtual void OnDisable() { bEnabled = false; }

	UPROPERTY(Category = "Common", EditInstanceOnly)
	bool bEnabled;
//~ End Base
};
