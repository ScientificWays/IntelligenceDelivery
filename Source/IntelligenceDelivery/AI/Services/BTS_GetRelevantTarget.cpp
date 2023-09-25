// Scientific Ways

#include "AI/Services/BTS_GetRelevantTarget.h"

#include "AI/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"
#include "AI/Filters/AITargetFilter_Base.h"

#include "GAS/IDGameplayTags.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"

UBTS_GetRelevantTarget::UBTS_GetRelevantTarget()
{
	NodeName = TEXT("Get Relevant Enemy");

	bUseSightSense = true;
	bUseHearingSense = false;
	bUseDamageSense = false;

	OutRelevantTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutRelevantTargetKey), AActor::StaticClass());
	OutRelevantTargetKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutRelevantTargetKey));
}

//~ Begin Editor
#if WITH_EDITOR
void UBTS_GetRelevantTarget::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();
		const EPropertyChangeType::Type& ChangeType = InPropertyChangedEvent.ChangeType;

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, TargetFilterArray) && ChangeType == EPropertyChangeType::ArrayAdd)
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
void UBTS_GetRelevantTarget::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		OutRelevantTargetKey.ResolveSelectedKey(*BlackboardData);
	}
}

void UBTS_GetRelevantTarget::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = IDAIController->GetPawn())
			{
				if (UIDAIPerceptionComponent* PerceptionComponent = Cast<UIDAIPerceptionComponent>(IDAIController->GetPerceptionComponent()))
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
					for (TObjectPtr<UAITargetFilter_Base> SampleFilter : TargetFilterArray)
					{
						SampleFilter->FilterActors(PerceivedActorArray);
					}
					AActor* TargetEnemyActor = PerceivedActorArray.Num() > 0 ? PerceivedActorArray[0] : nullptr;

					if (IDAIController->CrowdManager)
					{
						if (APawn* TargetEnemyPawn = Cast<APawn>(TargetEnemyActor))
						{
							IDAIController->CrowdManager->TryUpdateCrowdTeamContactData(OwnerPawn, TargetEnemyPawn);
						}
					}
					if (OutRelevantTargetKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
					{
						if (TargetEnemyActor)
						{
							BlackboardComponent->SetValueAsVector(OutRelevantTargetKey.SelectedKeyName, TargetEnemyActor->GetActorLocation());
						}
						else
						{
							BlackboardComponent->ClearValue(OutRelevantTargetKey.SelectedKeyName);
						}
					}
					else
					{
						BlackboardComponent->SetValueAsObject(OutRelevantTargetKey.SelectedKeyName, TargetEnemyActor);
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
//~ End Servince
