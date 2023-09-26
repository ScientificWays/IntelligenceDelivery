// Scientific Ways

#include "AI/Services/BTS_GetPerceptionTarget.h"

//#include "AI/IDCrowdManager.h"
//#include "AI/IDAIController.h"
#include "AI/Filters/AITargetFilter_Base.h"

#include "GAS/IDGameplayTags.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"

UBTS_GetPerceptionTarget::UBTS_GetPerceptionTarget()
{
	NodeName = TEXT("Get Perception Target");

	bUseSightSense = true;
	bUseHearingSense = false;
	bUseDamageSense = false;

	OutRelevantTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutRelevantTargetKey));
	OutRelevantTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutRelevantTargetKey), AActor::StaticClass());
}

//~ Begin Editor
#if WITH_EDITOR
void UBTS_GetPerceptionTarget::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();
		const EPropertyChangeType::Type& ChangeType = InPropertyChangedEvent.ChangeType;

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, TargetFilterArray) && ChangeType == EPropertyChangeType::ValueSet)
		{
			TargetFilterArray.Sort([](const TObjectPtr<UAITargetFilter_Base>& InA, const TObjectPtr<UAITargetFilter_Base>& InB)
			{
				return InA && InB && InA->GetCostValue() < InB->GetCostValue();
			});
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Service
void UBTS_GetPerceptionTarget::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		OutRelevantTargetKey.ResolveSelectedKey(*BlackboardData);

		for (const TObjectPtr<UAITargetFilter_Base>& SampleFilter : TargetFilterArray)
		{
			SampleFilter->InitializeFromAsset(InTreeAsset);
		}
	}
}

void UBTS_GetPerceptionTarget::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	//if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	if (AAIController* OwnerController = InOwnerTree.GetAIOwner())
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UAIPerceptionComponent* PerceptionComponent = OwnerController->GetPerceptionComponent())
				{
					TArray<AActor*> PerceivedActorArray;

					if (bUseSightSense)
					{
						TArray<AActor*> SightSenseActors;
						PerceptionComponent->GetCurrentlyPerceivedActors(UAISense_Sight::StaticClass(), SightSenseActors);
						PerceivedActorArray.Append(SightSenseActors);
					}
					if (bUseHearingSense)
					{
						TArray<AActor*> HearingSenseActors;
						PerceptionComponent->GetCurrentlyPerceivedActors(UAISense_Hearing::StaticClass(), HearingSenseActors);
						PerceivedActorArray.Append(HearingSenseActors);
					}
					if (bUseDamageSense)
					{
						TArray<AActor*> DamageSenseActors;
						PerceptionComponent->GetCurrentlyPerceivedActors(UAISense_Damage::StaticClass(), DamageSenseActors);
						PerceivedActorArray.Append(DamageSenseActors);
					}
					for (const TObjectPtr<UAITargetFilter_Base>& SampleFilter : TargetFilterArray)
					{
						SampleFilter->FilterActors(InOwnerTree, PerceivedActorArray);
					}
					AActor* TargetActor = PerceivedActorArray.Num() > 0 ? PerceivedActorArray[0] : nullptr;

					/*if (OwnerController->CrowdManager)
					{
						if (APawn* TargetEnemyPawn = Cast<APawn>(TargetActor))
						{
							OwnerController->CrowdManager->TryUpdateCrowdTeamContactData(OwnerPawn, TargetEnemyPawn);
						}
					}*/
					if (OutRelevantTargetKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
					{
						if (TargetActor)
						{
							BlackboardComponent->SetValueAsVector(OutRelevantTargetKey.SelectedKeyName, TargetActor->GetActorLocation());
						}
						else
						{
							BlackboardComponent->ClearValue(OutRelevantTargetKey.SelectedKeyName);
						}
					}
					else
					{
						BlackboardComponent->SetValueAsObject(OutRelevantTargetKey.SelectedKeyName, TargetActor);
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
//~ End Servince
