// Scientific Ways

#include "AI/Decorators/BTD_CheckDistance.h"

#include "AI/IDAIFunctionLibrary.h"

UBTD_CheckDistance::UBTD_CheckDistance()
{
	NodeName = TEXT("Check Distance");

	FromTargetKey.AllowNoneAsValue(false);
	FromTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey));
	FromTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey), AActor::StaticClass());

	ToTargetKey.AllowNoneAsValue(false);
	ToTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ToTargetKey));
	ToTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ToTargetKey), AActor::StaticClass());

	MinDistance = 500.0f;

	MinDistanceKey.AllowNoneAsValue(true);
	MinDistanceKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, MinDistanceKey));
}

//~ Begin Decorator
void UBTD_CheckDistance::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		FromTargetKey.ResolveSelectedKey(*BlackboardData);
		ToTargetKey.ResolveSelectedKey(*BlackboardData);
		MinDistanceKey.ResolveSelectedKey(*BlackboardData);
	}
}

bool UBTD_CheckDistance::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	AAIController* OwnerController = InOwnerTree.GetAIOwner();
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		float SampleSquaredDistance = UIDAIFunctionLibrary::GetDistanceBetweenTwoBlackboardKeys(BlackboardComponent, FromTargetKey, ToTargetKey, true, false);
		return SampleSquaredDistance > FMath::Square(MinDistanceKey.IsSet() ? BlackboardComponent->GetValueAsFloat(MinDistanceKey.SelectedKeyName) : MinDistance);
	}
	return false;
}
//~ End Decorator
