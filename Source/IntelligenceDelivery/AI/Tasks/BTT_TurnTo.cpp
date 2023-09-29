// Scientific Ways

#include "AI/Tasks/BTT_TurnTo.h"

#include "AI/IDAIController.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Rotator.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"

UBTT_TurnTo::UBTT_TurnTo()
{
	NodeName = "Turn To";
	bNotifyTick = true;

	BlackboardKey.AllowNoneAsValue(true);
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey));
	BlackboardKey.AddRotatorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey));
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, BlackboardKey), AActor::StaticClass());

	Offset = FRotator::ZeroRotator;
	ConstantSpeed = -1.0f;
	GoalTolerance = 1.0f;
	bClearAllFocuses = true;
	bTargetAsRotation = false;
	bTurnToTargetViewLocation = true;
	TargetRotationUpdateRate = -1.0f;
	bStopWhenGoalReached = true;

#if WITH_EDITORONLY_DATA
	bDrawDebug = false;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Task
uint16 UBTT_TurnTo::GetInstanceMemorySize() const // UBTNode
{
	return sizeof(FThisTaskMemory);
}

FString UBTT_TurnTo::GetStaticDescription() const // UBTNode
{
	FString ActionDescription = bTargetAsRotation ? TEXT("RelativeTo") : TEXT("TurnTo");
	FString TargetDescription = TEXT("Owner");
	FString OffsetDescription = TEXT("");
	FString DelayDescription = TEXT("Immediately");

	if (BlackboardKey.IsSet())
	{
		TargetDescription = BlackboardKey.SelectedKeyName.ToString();
	}
	if (!Offset.IsNearlyZero(1e-3f))
	{
		OffsetDescription = FString::Printf(TEXT(" (with offset [P: %s, Y: %s, R: %s])"), *FString::SanitizeFloat(Offset.Pitch), *FString::SanitizeFloat(Offset.Yaw), *FString::SanitizeFloat(Offset.Roll));
	}
	if (ConstantSpeed > 0.0f)
	{
		DelayDescription = FString::Printf(TEXT("Speed: %s"), *FString::SanitizeFloat(ConstantSpeed));
	}
	return FString::Printf(TEXT("%s: %s%s\n%s"), *ActionDescription, *TargetDescription, *OffsetDescription, *DelayDescription);
}

void UBTT_TurnTo::DescribeRuntimeValues(const UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, EBTDescriptionVerbosity::Type InVerbosity, TArray<FString>& OutValues) const // UBTNode
{
	Super::DescribeRuntimeValues(InOwnerTree, InNodeMemory, InVerbosity, OutValues);

	const AAIController* OwnerController = InOwnerTree.GetAIOwner();
	const UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		FRotator CurrentRotation = OwnerController->GetControlRotation();

		FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
		FRotator Delta = (ThisNodeMemory->TargetRotation - CurrentRotation).GetNormalized();

		OutValues.Add(FString::Printf(TEXT("Delta: [P: %s, Y: %s, R: %s]"), *FString::SanitizeFloat(Delta.Pitch), *FString::SanitizeFloat(Delta.Yaw), *FString::SanitizeFloat(Delta.Roll)));
	}
}

EBTNodeResult::Type UBTT_TurnTo::ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) // UBTTaskNode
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
			FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
			ThisNodeMemory->UpdateTimeLeft = TargetRotationUpdateRate;

			UpdateTargetRotation(InOwnerTree, InNodeMemory);

			if (bStopWhenGoalReached && ThisNodeMemory->TargetRotation.Equals(OwnerController->GetControlRotation(), GoalTolerance))
			{
				return EBTNodeResult::Succeeded;
			}
			if (ConstantSpeed > 0.0f)
			{
				return EBTNodeResult::InProgress;
			}
			else
			{
				OwnerPawn->FaceRotation(ThisNodeMemory->TargetRotation);
				return EBTNodeResult::Succeeded;
			}
		}
	}
	return EBTNodeResult::Failed;
}

void UBTT_TurnTo::TickTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) // UBTTaskNode
{
	if (TargetRotationUpdateRate > 0.0f)
	{
		FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);

		if (ThisNodeMemory->UpdateTimeLeft > InDeltaTime)
		{
			ThisNodeMemory->UpdateTimeLeft -= InDeltaTime;
		}
		else
		{
			if (UpdateTargetRotation(InOwnerTree, InNodeMemory))
			{
				ThisNodeMemory->UpdateTimeLeft = TargetRotationUpdateRate;
			}
			else
			{
				FinishLatentTask(InOwnerTree, EBTNodeResult::Failed);
				return;
			}
		}
	}
	EBTNodeResult::Type TickResult = UpdateCurrentRotation(InOwnerTree, InNodeMemory, InDeltaTime);

	if (TickResult != EBTNodeResult::InProgress)
	{
		FinishLatentTask(InOwnerTree, TickResult);
	}
}

//UE_DISABLE_OPTIMIZATION

bool UBTT_TurnTo::UpdateTargetRotation(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory)
{
	AAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner());
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);

			if (bTargetAsRotation)
			{
				FRotator InitialRotation = FRotator::ZeroRotator;

				if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Rotator::StaticClass())
				{
					InitialRotation = BlackboardComponent->GetValueAsRotator(BlackboardKey.SelectedKeyName);
				}
				else if (APawn* TargetPawn = Cast<APawn>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
				{
					InitialRotation = TargetPawn->GetControlRotation();
				}
				else if (AActor* TargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
				{
					InitialRotation = TargetActor->GetActorRotation();
				}
				else
				{
					InitialRotation = OwnerController->GetControlRotation();
				}
				ThisNodeMemory->TargetRotation = FRotator(FQuat(Offset) * FQuat(InitialRotation));
			}
			else
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();
				FVector TargetLocation = FAISystem::InvalidLocation;

				if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
				{
					TargetLocation = BlackboardComponent->GetValueAsVector(BlackboardKey.SelectedKeyName);
				}
				else if (APawn* TargetPawn = Cast<APawn>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
				{
					TargetLocation = bTurnToTargetViewLocation ? TargetPawn->GetPawnViewLocation() : TargetPawn->GetActorLocation();
				}
				else if (AActor* TargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
				{
					TargetLocation = TargetActor->GetActorLocation();
				}
				else
				{
					return false;
				}
				ThisNodeMemory->TargetRotation = Offset.RotateVector(TargetLocation - OwnerViewLocation).ToOrientationRotator();
			}
			return true;
		}
	}
	return false;
}

EBTNodeResult::Type UBTT_TurnTo::UpdateCurrentRotation(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime)
{
	AAIController* OwnerController = InOwnerTree.GetAIOwner();
	UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();

	if (OwnerController && BlackboardComponent)
	{
		if (APawn* OwnerPawn = OwnerController->GetPawn())
		{
			FRotator CurrentRotation = OwnerController->GetControlRotation();

			FThisTaskMemory* ThisNodeMemory = CastInstanceNodeMemory<FThisTaskMemory>(InNodeMemory);
			FRotator Delta = (ThisNodeMemory->TargetRotation - CurrentRotation).GetNormalized();

			const float D = ConstantSpeed * InDeltaTime;
			Delta.Pitch = FMath::Clamp(Delta.Pitch, -D, D);
			Delta.Yaw = FMath::Clamp(Delta.Yaw, -D, D);
			Delta.Roll = FMath::Clamp(Delta.Roll, -D, D);

			FRotator NewRotation = (CurrentRotation + Delta).GetNormalized();
			OwnerPawn->FaceRotation(NewRotation);

#if WITH_EDITORONLY_DATA
			if (bDrawDebug)
			{
				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();
				DrawDebugLine(GetWorld(), OwnerViewLocation, OwnerViewLocation + NewRotation.Vector() * 500.0f, FColor::Red, false, InDeltaTime * 3);
				DrawDebugLine(GetWorld(), OwnerViewLocation, OwnerViewLocation + ThisNodeMemory->TargetRotation.Vector() * 500.0f, FColor::Blue, false, InDeltaTime * 3, 0, 1.0f);
			}
#endif // WITH_EDITORONLY_DATA
			return (bStopWhenGoalReached && NewRotation.Equals(ThisNodeMemory->TargetRotation, GoalTolerance)) ? EBTNodeResult::Succeeded : EBTNodeResult::InProgress;
		}
	}
	return EBTNodeResult::Failed;
}
//~ End Task

//UE_ENABLE_OPTIMIZATION
