// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/Volumes/TriggerVolume_Team.h"

#include "TriggerVolume_SafeArea.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ATriggerVolume_SafeArea : public ATriggerVolume_Team
{
	GENERATED_BODY()

public:

	ATriggerVolume_SafeArea();
	
//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin SafeArea
public:

	UFUNCTION(BlueprintCallable)
	int32 GetStartOfStageIndex() const { return StartOfStageIndex; }

	UFUNCTION(BlueprintCallable)
	bool IsGameEndArea() const { return bGameEnd; }

protected:

	UPROPERTY(Category = "Properties | SafeArea", EditAnywhere, meta = (ClampMin = "0", EditCondition = "!bGameEnd"))
	int32 StartOfStageIndex;

	UPROPERTY(Category = "Properties | SafeArea", EditAnywhere)
	bool bGameEnd;
//~ End SafeArea
};
