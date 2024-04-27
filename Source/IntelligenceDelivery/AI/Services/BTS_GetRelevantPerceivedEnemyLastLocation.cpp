// Scientific Ways

#include "AI/Services/BTS_GetRelevantPerceivedEnemyLastLocation.h"

#include "AI/CrowdManager/IDCrowdManager.h"
#include "AI/IDAIController.h"
#include "AI/IDAIPerceptionComponent.h"

#include "GAS/IDGameplayTags.h"

UBTS_GetRelevantPerceivedEnemyLastLocation::UBTS_GetRelevantPerceivedEnemyLastLocation()
{
	IDCrowdManager = Cast<UIDCrowdManager>(UCrowdManager::GetCurrent(this));

	NodeName = TEXT("Get relevant last seen enemy location");
	bNotifyOnSearch = true;

	IgnoreActorsWithTags.Add(FIDGameplayTags::State_Dead);
	IgnoreActorsWithTags.Add(FIDGameplayTags::State_Ghost);
	IgnoreActorsWithTags.Add(FIDGameplayTags::State_Invisible);
	IgnoreActorsWithTags.Add(FIDGameplayTags::Cheat_NoTarget);

	OutRelevantEnemyLocationKey.AllowNoneAsValue(true);
	OutRelevantEnemyLocationAgeKey.AllowNoneAsValue(true);
}

void UBTS_GetRelevantPerceivedEnemyLastLocation::OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree) // UBTNode
{
	Super::OnInstanceCreated(InOwnerTree);


}

void UBTS_GetRelevantPerceivedEnemyLastLocation::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds) // UBTNode
{
	if (AIDAIController* IDAIController = Cast<AIDAIController>(InOwnerComp.GetAIOwner()))
	{
		if (UBlackboardComponent* BlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			FVector OutLocation;

			float LocationAge = NULL;

			IDCrowdManager->TryGetRelevantPerceivedEnemyLastLocation(IDAIController->GetPawn(), OutLocation, LocationAge);

			OutLocation += (bEyeLocation ? FVector(0.0f, 0.0f, IDAIController->GetPawn()->BaseEyeHeight) : FVector::ZeroVector);

			BlackboardComponent->SetValueAsVector(OutRelevantEnemyLocationKey.SelectedKeyName, OutLocation);

			BlackboardComponent->SetValueAsFloat(OutRelevantEnemyLocationAgeKey.SelectedKeyName, LocationAge);
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}