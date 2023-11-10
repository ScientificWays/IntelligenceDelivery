// Scientific Ways

#include "AI/Filters/AITargetFilter_Team.h"

#include "Interfaces/TeamInterface.h"

#include "BehaviorTree/Blackboard/BlackboardKeyType_Name.h"

UAITargetFilter_Team::UAITargetFilter_Team()
{
	Cost = EFilterCost::Low;

	ReferenceTeamName = NAME_None;

	ReferenceTeamKey.AllowNoneAsValue(true);
	ReferenceTeamKey.AddNameFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ReferenceTeamKey));
	ReferenceTeamKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, ReferenceTeamKey), UObject::StaticClass());
	ReferenceTeamKey.SelectedKeyName = FBlackboard::KeySelf;

	bFilterEnemies = false;
	bFilterNeutrals = true;
	bFilterFriendlies = true;
}

//~ Begin Filter
void UAITargetFilter_Team::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UAITargetFilter_Base
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = InTreeAsset.BlackboardAsset)
	{
		ReferenceTeamKey.ResolveSelectedKey(*BlackboardData);
	}
}

void UAITargetFilter_Team::FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const // UAITargetFilter_Base
{
	FGenericTeamId ReferenceTeamId = GetReferenceTeamId(InOwnerTree.GetBlackboardComponent());

	InOutActorArray.RemoveAllSwap([this, ReferenceTeamId](AActor* InActor)
	{
		if (IGenericTeamAgentInterface* SampleInterface = Cast<IGenericTeamAgentInterface>(InActor))
		{
			switch (FGenericTeamId::GetAttitude(ReferenceTeamId, SampleInterface->GetGenericTeamId()))
			{
				case ETeamAttitude::Friendly:
				{
					return bFilterFriendlies;
				}
				case ETeamAttitude::Neutral:
				{
					return bFilterNeutrals;
				}
				case ETeamAttitude::Hostile:
				{
					return bFilterEnemies;
				}
			}
		}
		return true;
	});
}

FGenericTeamId UAITargetFilter_Team::GetReferenceTeamId(UBlackboardComponent* InBlackboardComponent) const
{
	if (!ReferenceTeamName.IsNone())
	{
		return ITeamInterface::GetTeamId(ReferenceTeamName);
	}
	if (ReferenceTeamKey.SelectedKeyType == UBlackboardKeyType_Name::StaticClass())
	{
		return ITeamInterface::GetTeamId(InBlackboardComponent->GetValueAsName(ReferenceTeamKey.SelectedKeyName));
	}
	else if (IGenericTeamAgentInterface* ReferenceInterface = Cast<IGenericTeamAgentInterface>(InBlackboardComponent->GetValueAsObject(ReferenceTeamKey.SelectedKeyName)))
	{
		return ReferenceInterface->GetGenericTeamId();
	}
	else
	{
		return FGenericTeamId::NoTeam;
	}
}
//~ End Filter
