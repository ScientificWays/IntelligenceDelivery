// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "EQC_NearestEnemy.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UEQC_NearestEnemy : public UEnvQueryContext
{
	GENERATED_BODY()
	
public:

	virtual void ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const override;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Keys")
	FName LastSeenEnemyActorKeyName = "LastSeenEnemyActorKey";

};
