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

/** Pass if value from InNumberToCheckKey <ComparisonOperatorType> than ConditionalValue
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckNumber : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CheckNumber();

protected:

	bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory) const override;

	UPROPERTY(Category = "Settings", EditAnywhere)
	float ConditionalValue = 0.0f;

	UPROPERTY(Category = "Settings", EditAnywhere)
	EComparisonOperatorType ComparisonOperatorType;

	UPROPERTY(Category = "Input keys", EditAnywhere)
	FBlackboardKeySelector InNumberToCheckKey;
};
