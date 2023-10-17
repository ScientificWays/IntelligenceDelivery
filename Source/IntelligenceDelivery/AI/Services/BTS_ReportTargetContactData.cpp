// Scientific Ways

#include "AI/Services/BTS_ReportTargetContactData.h"

#include "AI/IDCrowdManager.h"

#include "AI/Filters/AITargetFilter_Base.h"

#include "GAS/IDGameplayTags.h"

UBTS_ReportTargetContactData::UBTS_ReportTargetContactData()
{
	NodeName = TEXT("Report Target contact data");


}

//~ Begin Editor
#if WITH_EDITOR
void UBTS_ReportTargetContactData::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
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
void UBTS_ReportTargetContactData::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		for (const TObjectPtr<UAITargetFilter_Base>& SampleFilter : TargetFilterArray)
		{
			SampleFilter->InitializeFromAsset(InTreeAsset);
		}
	}
}

void UBTS_ReportTargetContactData::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) // UBTAuxiliaryNode
{
	AAIController* OwnerController = InOwnerTree.GetAIOwner();
	UNavigationSystemV1* NavigationSystem = UNavigationSystemV1::GetNavigationSystem(this);
	
	if (OwnerController && NavigationSystem)
	{
		APawn* OwnerPawn = OwnerController->GetPawn();
		UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent();
		UIDCrowdManager* IDCrowdManager = Cast<UIDCrowdManager>(NavigationSystem->GetCrowdManager());

		if (OwnerPawn && BlackboardComponent && IDCrowdManager)
		{
			if (UAIPerceptionComponent* PerceptionComponent = OwnerController->GetPerceptionComponent())
			{
				TArray<AActor*> PerceivedActorArray;

				TArray<AActor*> SightSenseActors;
				PerceptionComponent->GetCurrentlyPerceivedActors(UAISense_Sight::StaticClass(), SightSenseActors);
				PerceivedActorArray.Append(SightSenseActors);
				
				TArray<AActor*> HearingSenseActors;
				PerceptionComponent->GetCurrentlyPerceivedActors(UAISense_Hearing::StaticClass(), HearingSenseActors);
				PerceivedActorArray.Append(HearingSenseActors);
				
				TArray<AActor*> DamageSenseActors;
				PerceptionComponent->GetCurrentlyPerceivedActors(UAISense_Damage::StaticClass(), DamageSenseActors);
				PerceivedActorArray.Append(DamageSenseActors);
				
				for (const TObjectPtr<UAITargetFilter_Base>& SampleFilter : TargetFilterArray)
				{
					SampleFilter->FilterActors(InOwnerTree, PerceivedActorArray);
				}
				for (AActor* PerceivedActor : PerceivedActorArray)
				{
					if (APawn* PerceivedPawn = Cast<APawn>(PerceivedActor))
					{
						IDCrowdManager->TryUpdateCrowdTeamContactData(OwnerPawn, PerceivedPawn);
					}
				}
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaSeconds);
}
//~ End Service
