// Scientific Ways

#include "AI/Tasks/BTT_FindRandomReachablePointInRadius.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"

UBTT_FindRandomReachablePointInRadius::UBTT_FindRandomReachablePointInRadius()
{
	NodeName = TEXT("Find random reachable point in radius");

	CenterKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, CenterKey), AActor::StaticClass());
	CenterKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, CenterKey));

	Radius = 500.0f;

	OutLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutLocationKey));
}

//~ Begin Task
void UBTT_FindRandomReachablePointInRadius::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		CenterKey.ResolveSelectedKey(*BlackboardData);
		OutLocationKey.ResolveSelectedKey(*BlackboardData);
	}
}

EBTNodeResult::Type UBTT_FindRandomReachablePointInRadius::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTask
{
	if (!CenterKey.IsSet())
	{
		UE_LOG(LogBehaviorTree, Warning, TEXT("%s CenterKey was not set! Task failed."), *GetName());
		return EBTNodeResult::Failed;
	}
	if (!OutLocationKey.IsSet())
	{
		UE_LOG(LogBehaviorTree, Warning, TEXT("%s OutLocationKey was not set! Task failed."), *GetName());
		return EBTNodeResult::Failed;
	}
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UNavigationSystemV1* NavSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem()))
				{
					FVector CenterLocation = FVector::ZeroVector;

					if (CenterKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
					{
						CenterLocation = BlackboardComponent->GetValueAsVector(CenterKey.SelectedKeyName);
					}
					else if (AActor* CenterActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(CenterKey.SelectedKeyName)))
					{
						CenterLocation = CenterActor->GetActorLocation();
					}
					FNavLocation NavPoint;
					NavSystem->GetRandomReachablePointInRadius(CenterLocation, Radius, NavPoint);
					BlackboardComponent->SetValueAsVector(OutLocationKey.SelectedKeyName, NavPoint.Location);
				}
			}
		}
	}
	return EBTNodeResult::Succeeded;
}
//~ End Task
