// Scientific Ways

#include "Gameplay/AI/EQContexts/EQC_NearestHumanAgentActor.h"

UEQC_NearestHumanAgentActor::UEQC_NearestHumanAgentActor() {}

void UEQC_NearestHumanAgentActor::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	if (AActor* QueryOwner = Cast<AActor>(QueryInstance.Owner.Get()))
	{
		if (UBlackboardComponent* BlackboardComponent = UAIBlueprintHelperLibrary::GetBlackboard(QueryOwner))
		{
			AActor* NearestHumanAgentActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(NearestHumanAgentActorKeyName));

			UEnvQueryItemType_Actor::SetContextHelper(ContextData, NearestHumanAgentActor);
		}
	}
}
