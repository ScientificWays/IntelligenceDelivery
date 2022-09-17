// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "EQC_BestNinjaTarget.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UEQC_BestNinjaTarget : public UEnvQueryContext
{
	GENERATED_BODY()

public:

	virtual void ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const override;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FName BestTargetActorKeyName = "BestTargetActorKey";

};
