// Scientific Ways


#include "AI/Decorators/BTD_CheckNumber.h"

UBTD_CheckNumber::UBTD_CheckNumber()
{
	NodeName = TEXT("Check number");

	InNumberToCheckKey.AllowNoneAsValue(true);
}

bool UBTD_CheckNumber::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			float NumberToCheck = BlackboardComponent->GetValueAsFloat(InNumberToCheckKey.SelectedKeyName);

			switch (ComparisonOperatorType)
			{
				case EComparisonOperatorType::Less: return NumberToCheck < ConditionalValue; break;

				case EComparisonOperatorType::LessOrEqual: return NumberToCheck <= ConditionalValue; break;

				case EComparisonOperatorType::Equal: return NumberToCheck == ConditionalValue; break;

				case EComparisonOperatorType::GreaterOrEqual: return NumberToCheck >= ConditionalValue; break;

				case EComparisonOperatorType::Greater: return NumberToCheck > ConditionalValue; break;

				default: break;
			}
		}
	}
	return false;
}
