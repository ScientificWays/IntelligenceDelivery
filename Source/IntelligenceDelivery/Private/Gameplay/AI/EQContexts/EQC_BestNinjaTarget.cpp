// Scientific Ways


#include "Gameplay/AI/EQContexts/EQC_BestNinjaTarget.h"

#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

void UEQC_BestNinjaTarget::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	AActor* QueryOwner = Cast<AActor>(QueryInstance.Owner.Get());

	UBlackboardComponent* BlackboardComponent = UAIBlueprintHelperLibrary::GetBlackboard(QueryOwner);
	if (!BlackboardComponent) return;

	AActor* BestTargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(BestTargetActorKeyName));

	UEnvQueryItemType_Actor::SetContextHelper(ContextData, BestTargetActor);
}