// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "SafeZoneActor.generated.h"

/**
* 
*/
UCLASS()
class INTELLIGENCEDELIVERY_API ASafeZoneActor : public AActor
{
	GENERATED_BODY()
	
public:	

	ASafeZoneActor();

	void Initialize(const bool bNextSafeZone);

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	USceneComponent* SafeZoneCurrentRootComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	USceneComponent* SafeZoneNextRootComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	UBoxComponent* SafeZoneAreaTrigger;

};
