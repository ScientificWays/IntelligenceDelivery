// Scientific Ways

#include "AI/Decorators/BTD_CheckOcclusion.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"

UBTD_CheckOcclusion::UBTD_CheckOcclusion()
{
	NodeName = TEXT("Check occlusion");

	Distance = 500.0f;

	FromTargetKey.AllowNoneAsValue(true);
	FromTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey));
	FromTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey), AActor::StaticClass());

	ToTargetKey.AllowNoneAsValue(true);
	ToTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey));
	ToTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, FromTargetKey), AActor::StaticClass());

	TraceChannel = TraceTypeQuery_Visibility;
	DrawDebugTraceType = EDrawDebugTrace::None;
}

//~ Begin Decorator
void UBTD_CheckOcclusion::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		FromTargetKey.ResolveSelectedKey(*BlackboardData);
		ToTargetKey.ResolveSelectedKey(*BlackboardData);
	}
}

bool UBTD_CheckOcclusion::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (!FromTargetKey.IsSet())
	{
		UE_LOG(LogBehaviorTree, Warning, TEXT("%s FromTargetKey was not set! Decorator will always fail."), *GetName());
		return false;
	}
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				FVector FromTargetLocation = FVector::ZeroVector;
				FRotator FromTargetRotation = FRotator::ZeroRotator;

				TArray<AActor*> ActorsToIgnore;;

				if (FromTargetKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
				{
					FromTargetLocation = BlackboardComponent->GetValueAsVector(FromTargetKey.SelectedKeyName);
				}
				else if (AActor* FromActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(FromTargetKey.SelectedKeyName)))
				{
					FromTargetLocation = FromActor->GetActorLocation();
					FromTargetRotation = FromActor->GetActorRotation();
					ActorsToIgnore.Add(FromActor);
				}
				else
				{
					return true;
				}
				FVector ToTargetLocation = FVector::ZeroVector;

				if (ToTargetKey.IsSet())
				{
					if (ToTargetKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
					{
						ToTargetLocation = BlackboardComponent->GetValueAsVector(ToTargetKey.SelectedKeyName);
					}
					else if (AActor* ToActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(ToTargetKey.SelectedKeyName)))
					{
						ToTargetLocation = ToActor->GetActorLocation();
						ActorsToIgnore.Add(ToActor);
					}
					else
					{
						return true;
					}
				}
				else
				{
					if (!FromTargetRotation.IsNearlyZero() && !RotationOffset.IsNearlyZero())
					{
						FQuat FromTargetQuat = FQuat(FromTargetRotation);
						FQuat OffsetQuat = FQuat(RotationOffset);

						FromTargetRotation = FRotator(FromTargetQuat * OffsetQuat);
					}
					ToTargetLocation = FromTargetLocation + FromTargetRotation.Vector() * Distance;

					FHitResult TraceHitResult;
					const bool bWasHit = UKismetSystemLibrary::LineTraceSingle(this, FromTargetLocation, ToTargetLocation, TraceChannel, false, ActorsToIgnore, DrawDebugTraceType, TraceHitResult, false, FLinearColor::Red, FLinearColor::Green, CheckRate);

					return bWasHit;
				}
			}
		}
	}
	return true;
}
//~ End Decorator
