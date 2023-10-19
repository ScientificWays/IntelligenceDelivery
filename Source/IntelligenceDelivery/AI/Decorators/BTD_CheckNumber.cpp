// Scientific Ways


#include "AI/Decorators/BTD_CheckNumber.h"

UBTD_CheckNumber::UBTD_CheckNumber()
{
	NodeName = TEXT("Check number");

	InNumberKey.AllowNoneAsValue(true);

	InNumberKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, InNumberKey));
	InNumberKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, InNumberKey));

	ConditionalValueKey.AllowNoneAsValue(true);

	ConditionalValueKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ConditionalValueKey));
	ConditionalValueKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ConditionalValueKey));
}

bool UBTD_CheckNumber::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const
{
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			float Number = NULL;

			if (int32 IntValue = BlackboardComponent->GetValueAsInt(InNumberKey.SelectedKeyName))
			{
				Number = static_cast<float>(IntValue);
			}
			else Number = BlackboardComponent->GetValueAsFloat(InNumberKey.SelectedKeyName);

			float ConditionalNumber = ConditionalValue;

			if (bUseConditionalValueKey)
			{
				if (int32 IntConditionalValue = BlackboardComponent->GetValueAsInt(ConditionalValueKey.SelectedKeyName))
				{
					ConditionalNumber = static_cast<float>(IntConditionalValue);
				}
				else ConditionalNumber = BlackboardComponent->GetValueAsFloat(ConditionalValueKey.SelectedKeyName);
			}
			switch (ComparisonOperatorType)
			{
				case EComparisonOperatorType::Less: return Number < ConditionalValue; break;

				case EComparisonOperatorType::LessOrEqual: return Number <= ConditionalValue; break;

				case EComparisonOperatorType::Equal: return Number == ConditionalValue; break;

				case EComparisonOperatorType::GreaterOrEqual: return Number >= ConditionalValue; break;

				case EComparisonOperatorType::Greater: return Number > ConditionalValue; break;

				default: break;
			}
		}
	}
	return false;
}
