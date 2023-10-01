// Scientific Ways

#include "AI/Tasks/BTT_LookAt.h"

#include "AI/IDAIController.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

UBTT_LookAt::UBTT_LookAt()
{
	NodeName = "Look At";

	BlackboardKey.AllowNoneAsValue(true);
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey));
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());

	FocusPriority = EIDAIFocusPriority::Gameplay;
	bClearAllFocuses = false;
	Offset = FRotator::ZeroRotator;
	bLookAtPawnViewLocation = false;

#if WITH_EDITORONLY_DATA
	bDrawDebug = false;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Task
FString UBTT_LookAt::GetStaticDescription() const // UBTNode
{
	FString ActionDescription = Super::GetStaticDescription();
	FString TargetDescription = TEXT("invalid target");
	FString OffsetDescription = TEXT("");

	if (BlackboardKey.IsSet())
	{
		TargetDescription = BlackboardKey.SelectedKeyName.ToString();
	}
	if (!Offset.IsNearlyZero())
	{
		OffsetDescription = FString::Printf(TEXT(" (with offset [P: %s, Y: %s, R: %s])"), *FString::SanitizeFloat(Offset.Pitch), *FString::SanitizeFloat(Offset.Yaw), *FString::SanitizeFloat(Offset.Roll));
	}
	return FString::Printf(TEXT("%s: %s%s"), *ActionDescription, *TargetDescription, *OffsetDescription);
}

EBTNodeResult::Type UBTT_LookAt::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTaskNode
{
	AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner());
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			if (bClearAllFocuses)
			{
				OwnerController->ClearAllFocuses();
			}
#if WITH_EDITORONLY_DATA
			return Common_SetFocalPoint(*this, InOwnerTree, InNodeMemory, BlackboardKey, FocusPriority, bClearAllFocuses, Offset, bLookAtPawnViewLocation, bDrawDebug);
#else
			return Common_SetFocalPoint(*this, InOwnerTree, InNodeMemory, BlackboardKey, FocusPriority, bClearAllFocuses, Offset, bLookAtPawnViewLocation);
#endif // WITH_EDITORONLY_DATA
		}
	}
	return EBTNodeResult::Failed;
}

//UE_DISABLE_OPTIMIZATION

EBTNodeResult::Type UBTT_LookAt::Common_SetFocalPoint(UBTNode& InNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const FBlackboardKeySelector& InBlackboardKey, const EIDAIFocusPriority InFocusPriority, const bool bInClearAllFocuses, const FRotator& InOffset, const bool bInLookAtPawnViewLocation, const bool bInDrawDebug)
{
	AAIController* OwnerController = InOwnerTree.GetAIOwner();
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();
			FRotator OwnerViewRotation = OwnerController->GetControlRotation();

			FVector FocusLocation = OwnerViewLocation;

			if (!InBlackboardKey.IsSet())
			{
				FocusLocation += InOffset.Vector() * 100.0f; // 100 cm should be enough in any case
			}
			else 
			{
				if (InBlackboardKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
				{
					FocusLocation = BlackboardComponent->GetValueAsVector(InBlackboardKey.SelectedKeyName);
				}
				else /*if(InBlackboardKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass())*/
				{
					if (bInLookAtPawnViewLocation)
					{
						if (APawn* TargetPawn = Cast<APawn>(BlackboardComponent->GetValueAsObject(InBlackboardKey.SelectedKeyName)))
						{
							FocusLocation = TargetPawn->GetPawnViewLocation();
						}
						else
						{
							return EBTNodeResult::Failed;
						}
					}
					else if (AActor* TargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(InBlackboardKey.SelectedKeyName)))
					{
						FocusLocation = TargetActor->GetActorLocation();
					}
					else
					{
						return EBTNodeResult::Failed;
					}
				}
				FocusLocation = OwnerViewLocation + InOffset.RotateVector(FocusLocation - OwnerViewLocation);
			}
#if WITH_EDITORONLY_DATA
			if (bInDrawDebug)
			{
				DrawDebugLine(InNode.GetWorld(), OwnerViewLocation, FocusLocation, FColor::Red, false, 2.0f, 0, 2.0f);
			}
#endif // WITH_EDITORONLY_DATA
			OwnerController->SetFocalPoint(FocusLocation, static_cast<EBTNodeResult::Type>(InFocusPriority));
			return EBTNodeResult::Succeeded;
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task

//UE_ENABLE_OPTIMIZATION
