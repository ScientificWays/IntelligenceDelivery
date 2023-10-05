// Scientific Ways

#include "AI/Services/BTS_GetRandomReachablePointInRadius.h"

#include "AI/Tasks/BTT_GetRandomReachablePointInRadius.h"

UBTS_GetRandomReachablePointInRadius::UBTS_GetRandomReachablePointInRadius()
{
	NodeName = TEXT("Get Random Reachable Point in Radius");

	CenterKey.AllowNoneAsValue(true);
	CenterKey.AllowNoneAsValue(true);
	CenterKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, CenterKey));
	CenterKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, CenterKey), AActor::StaticClass());

	RadiusKey.AllowNoneAsValue(true);
	RadiusKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, RadiusKey));

	Radius = 500.0f;

	OutLocationKey.AllowNoneAsValue(true);
	OutLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutLocationKey));
}

//~ Begin Service
FString UBTS_GetRandomReachablePointInRadius::GetStaticDescription() const // UBTNode
{
	FString ActionDescription = Super::GetStaticDescription();
	FString CenterDescription = TEXT("(invalid)");
	FString RadiusDescription = TEXT("(invalid)");

	if (!CenterKey.IsNone())
	{
		CenterDescription = CenterKey.SelectedKeyName.ToString();
	}
	if (RadiusKey.IsSet())
	{
		RadiusDescription = RadiusKey.SelectedKeyName.ToString();
	}
	else
	{
		RadiusDescription = FString::Printf(TEXT("%.1f"), Radius);
	}
	return FString::Printf(TEXT("%s;\nCenter: %s Radius: %s"), *ActionDescription, *CenterDescription, *RadiusDescription);
}

void UBTS_GetRandomReachablePointInRadius::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		CenterKey.ResolveSelectedKey(*BlackboardData);
		RadiusKey.ResolveSelectedKey(*BlackboardData);
		OutLocationKey.ResolveSelectedKey(*BlackboardData);
	}
}

void UBTS_GetRandomReachablePointInRadius::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) // UBTAuxiliaryNode
{
	UBTT_GetRandomReachablePointInRadius::Common_Execute(*this, InOwnerTree, InNodeMemory, CenterKey, RadiusKey, Radius, OutLocationKey);
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaTime);
}
//~ End Service
