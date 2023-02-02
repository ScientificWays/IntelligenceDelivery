// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/IDVolume.h"

#include "MapAreaSafe.generated.h"

//DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FAreaSafeSignature, AActor, OnBeginCursorOver, AActor*, TouchedActor);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapAreaSafe : public AIDVolume
{
	GENERATED_BODY()

public:

	AMapAreaSafe();

	UFUNCTION(BlueprintCallable)
	int32 GetStartOfStageIndex() const
	{
		return StartOfStageIndex;
	}

	UFUNCTION(BlueprintCallable)
	bool IsGameEndArea() const
	{
		return bGameEnd;
	}

protected:

	//~ Begin AActor Interface
	void PostInitializeComponents() override;
	//~ End AActor Interface

	UPROPERTY(EditInstanceOnly, Category = "MapActor", meta = (ClampMin = "0", EditCondition = "!bGameEnd"))
	int32 StartOfStageIndex;

	UPROPERTY(EditInstanceOnly, Category = "MapActor")
	bool bGameEnd;
};
