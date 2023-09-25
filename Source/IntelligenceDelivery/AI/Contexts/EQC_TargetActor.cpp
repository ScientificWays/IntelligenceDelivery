// Scientific Ways


#include "AI/Contexts/EQC_TargetActor.h"

#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

void UEQC_TargetActor::ProvideContext(FEnvQueryInstance& InQueryInstance, FEnvQueryContextData& InContextData) const
{
	AActor* QueryOwner = Cast<AActor>(InQueryInstance.Owner.Get());

	if (UBlackboardComponent* BlackboardComponent = UAIBlueprintHelperLibrary::GetBlackboard(QueryOwner))
	{
		checkf(BlackboardComponent->GetKeyID(TargetActorKeyName) != FBlackboard::InvalidKey, TEXT("UEQC_TargetActor::ProvideContext() TargetActor key not found in Blackboard!"));
		AActor* TargetActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(TargetActorKeyName));
		UEnvQueryItemType_Actor::SetContextHelper(InContextData, TargetActor);
	}
}