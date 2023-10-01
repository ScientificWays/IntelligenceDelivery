// Scientific Ways

#include "AI/IDAIFunctionLibrary.h"

#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "GAS/IDASC_Character.h"

#include "Framework/IDPlayerController.h"

#include "Perception/AIPerceptionListenerInterface.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"

AActor* UIDAIFunctionLibrary::GetNearestHumanPlayer(AActor* InOwnerActor, const TArray<FUniqueSlot>& InPlayerSlotArray)
{
	float MinDistance = MAX_FLT;

	AActor* NearestTeammate = nullptr;

	for (int32 i = 0; i < InPlayerSlotArray.Num(); i++)
	{
		if (InPlayerSlotArray[i].PlayerCharacter && InPlayerSlotArray[i].PlayerCharacter->IsPlayerControlled())
		{
			const auto Teammate = InPlayerSlotArray[i].PlayerCharacter;

			float CurrentDistance = InOwnerActor->GetDistanceTo(Teammate);

			if (CurrentDistance < MinDistance)
			{
				MinDistance = CurrentDistance;
				NearestTeammate = Teammate;
			}
		}
	}
	return NearestTeammate;
}

int32 UIDAIFunctionLibrary::GetActorObserversNumFromActorArray(const AActor* InActor, const TArray<AActor*>& InActorArray)
{
	int32 OutObserversNum = 0;
	const FAISenseID SenseId = UAISense::GetSenseID(UAISense_Sight::StaticClass());

	for (const AActor* SampleActor : InActorArray)
	{
		if (const IAIPerceptionListenerInterface* SampleListener = Cast<IAIPerceptionListenerInterface>(SampleActor))
		{
			UAIPerceptionComponent* PerceptionComponent = const_cast<IAIPerceptionListenerInterface*>(SampleListener)->GetPerceptionComponent();
			check(PerceptionComponent);

			if (PerceptionComponent->HasActiveStimulus(*InActor, SenseId))
			{
				++OutObserversNum;
			}
		}
	}
	return OutObserversNum;
}

//~ Begin Blackboard
float UIDAIFunctionLibrary::GetDistanceBetweenTwoBlackboardKeys(const UBlackboardComponent* InBlackboard, const FBlackboardKeySelector& InA, const FBlackboardKeySelector& InB, const bool bInSquared, const bool bInHorizontal)
{
	FVector LocationA = FAISystem::InvalidLocation;
	FVector LocationB = FAISystem::InvalidLocation;

	if (InA.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
	{
		LocationA = InBlackboard->GetValueAsVector(InA.SelectedKeyName);
	}
	else if (AActor* ActorA = Cast<AActor>(InBlackboard->GetValueAsObject(InA.SelectedKeyName)))
	{
		LocationA = ActorA->GetActorLocation();
	}
	if (InB.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
	{
		LocationB = InBlackboard->GetValueAsVector(InB.SelectedKeyName);
	}
	else if (AActor* ActorB = Cast<AActor>(InBlackboard->GetValueAsObject(InB.SelectedKeyName)))
	{
		LocationB = ActorB->GetActorLocation();
	}
	FVector D = LocationB - LocationA;

	if (bInSquared)
	{
		return bInHorizontal ? D.SizeSquared2D() : D.SizeSquared();
	}
	else
	{
		return bInHorizontal ? D.Size2D() : D.Size();
	}
}
//~ End Blackboard
