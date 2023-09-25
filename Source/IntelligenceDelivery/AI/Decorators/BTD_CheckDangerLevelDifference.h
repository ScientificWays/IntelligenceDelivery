// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CheckDangerLevelDifference.generated.h"

UENUM(BlueprintType)
enum class EDiifferenceType : uint8
{
	Negative  = 0u,
	Zero      = 1u,
	Positive  = 2u
};

/** Subtracts the enemy's danger level from the owner's danger level and check it for sign and equivalence to zero
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckDangerLevelDifference : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CheckDangerLevelDifference();

protected:

	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	EDiifferenceType SelectedDiifferenceType;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InEnemyActorKey;
};
