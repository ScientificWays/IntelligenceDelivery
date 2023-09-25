// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "EQC_TargetActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UEQC_TargetActor : public UEnvQueryContext
{
	GENERATED_BODY()

//~ Begin Context
public:
	virtual void ProvideContext(FEnvQueryInstance& InQueryInstance, FEnvQueryContextData& InContextData) const override;
//~ End Context

//~ Begin Keys
protected:

	UPROPERTY(Category = "Keys", EditAnywhere, BlueprintReadWrite)
	FName TargetActorKeyName = FName(TEXT("TargetActor"));
//~ End Keys
};
