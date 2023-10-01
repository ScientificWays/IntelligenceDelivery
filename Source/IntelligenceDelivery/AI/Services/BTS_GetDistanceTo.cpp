// Scientific Ways

#include "AI/Services/BTS_GetDistanceTo.h"

#include "AI/IDAIFunctionLibrary.h"

UBTS_GetDistanceTo::UBTS_GetDistanceTo()
{
	NodeName = TEXT("Get Distance To");

	FromTargetKey.AllowNoneAsValue(false);
	FromTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey));
	FromTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey), AActor::StaticClass());

	ToTargetKey.AllowNoneAsValue(false);
	ToTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ToTargetKey));
	ToTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ToTargetKey), AActor::StaticClass());

	OutDistanceKey.AllowNoneAsValue(false);
	OutDistanceKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutDistanceKey));

	bGetSquaredDistance = false;
	bGetHorizontalDistance = false;
}

//~ Begin Service
void UBTS_GetDistanceTo::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		FromTargetKey.ResolveSelectedKey(*BlackboardData);
		ToTargetKey.ResolveSelectedKey(*BlackboardData);
		OutDistanceKey.ResolveSelectedKey(*BlackboardData);
	}
}

void UBTS_GetDistanceTo::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent();

	if (BlackboardComponent)
	{
		float SampleDistance = UIDAIFunctionLibrary::GetDistanceBetweenTwoBlackboardKeys(BlackboardComponent, FromTargetKey, ToTargetKey, bGetSquaredDistance, bGetHorizontalDistance);
		BlackboardComponent->SetValueAsFloat(OutDistanceKey.SelectedKeyName, SampleDistance);
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
//~ End Service
