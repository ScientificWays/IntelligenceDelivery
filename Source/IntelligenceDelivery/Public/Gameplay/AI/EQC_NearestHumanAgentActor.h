// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "EQC_NearestHumanAgentActor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UEQC_NearestHumanAgentActor : public UEnvQueryContext
{
	GENERATED_BODY()

public:

	UEQC_NearestHumanAgentActor();

protected:

	virtual void ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FName NearestHumanAgentActorKeyName = "NearestHumanAgentActorKey";
};
