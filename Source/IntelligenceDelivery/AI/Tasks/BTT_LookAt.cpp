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
	bClearAllFocuses = true;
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
			return SetFocalPoint(InOwnerTree, InNodeMemory);
		}
	}
	return EBTNodeResult::Failed;
}

//UE_DISABLE_OPTIMIZATION

EBTNodeResult::Type UBTT_LookAt::SetFocalPoint(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory)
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

			if (!BlackboardKey.IsSet())
			{
				FocusLocation += Offset.Vector() * 100.0f; // 100 cm should be enough in any case
			}
			else 
			{
				if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
				{
					FocusLocation = BlackboardComponent->GetValueAsVector(BlackboardKey.SelectedKeyName);
				}
				else /*if(BlackboardKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass())*/
				{
					if (bLookAtPawnViewLocation)
					{
						if (APawn* TargetPawn = Cast<APawn>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
						{
							FocusLocation = TargetPawn->GetPawnViewLocation();
						}
						else
						{
							return EBTNodeResult::Failed;
						}
					}
					else if (AActor* TargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
					{
						FocusLocation = TargetActor->GetActorLocation();
					}
					else
					{
						return EBTNodeResult::Failed;
					}
				}
				FocusLocation = OwnerViewLocation + Offset.RotateVector(FocusLocation - OwnerViewLocation);
			}
#if WITH_EDITORONLY_DATA
			if (bDrawDebug)
			{
				DrawDebugLine(GetWorld(), OwnerViewLocation, FocusLocation, FColor::Red, false, 2.0f, 0, 2.0f);
			}
#endif // WITH_EDITORONLY_DATA
			OwnerController->SetFocalPoint(FocusLocation, static_cast<EBTNodeResult::Type>(FocusPriority));
			return EBTNodeResult::Succeeded;
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task

//UE_ENABLE_OPTIMIZATION
