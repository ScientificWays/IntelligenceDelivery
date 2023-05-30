// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/Volumes/IDVolume.h"

#include "SafeAreaVolume.generated.h"

//DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FAreaSafeSignature, AActor, OnBeginCursorOver, AActor*, TouchedActor);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ASafeAreaVolume : public AIDVolume
{
	GENERATED_BODY()

public:

	ASafeAreaVolume();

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

	UPROPERTY(Category = "Properties", EditInstanceOnly, meta = (ClampMin = "0", EditCondition = "!bGameEnd"))
	int32 StartOfStageIndex;

	UPROPERTY(Category = "Properties", EditInstanceOnly)
	bool bGameEnd;
};
