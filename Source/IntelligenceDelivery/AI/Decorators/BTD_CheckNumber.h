// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CheckNumber.generated.h"

UENUM(BlueprintType)
enum class EComparisonOperatorType : uint8
{
	Less,
	LessOrEqual,
	Equal,
	GreaterOrEqual,
	Greater
};

/** Pass if value from InNumberKey <ComparisonOperatorType> than ConditionalValue
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckNumber : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CheckNumber();

protected:

	bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bUseConditionalValueKey = false;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseConditionalValueKey"))
	float ConditionalValue;

	UPROPERTY(Category = "Settings", EditAnywhere)
	EComparisonOperatorType ComparisonOperatorType;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InNumberKey; // int, float

	UPROPERTY(Category = "Input keys", EditAnywhere, meta = (EditCondition = "bUseConditionalValueKey"))
	FBlackboardKeySelector ConditionalValueKey; // int, float
};
