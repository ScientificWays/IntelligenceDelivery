// Scientific Ways


#include "Gameplay/AI/EQContexts/EQC_NearestEnemy.h"

#include "Blueprint/AIBlueprintHelperLibrary.h"

void UEQC_NearestEnemy::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	AActor* QueryOwner = Cast<AActor>(QueryInstance.Owner.Get());

	UBlackboardComponent* BlackboardComponent = UAIBlueprintHelperLibrary::GetBlackboard(QueryOwner);
	if (!BlackboardComponent) return;

	AActor* NearestEnemyActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(LastSeenEnemyActorKeyName));

	UEnvQueryItemType_Actor::SetContextHelper(ContextData, NearestEnemyActor);
}