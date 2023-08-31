// Scientific Ways


#include "AI/BTServises/BTS_GetDistanceBetweenKeys.h"

UBTS_GetDistanceBetweenKeys::UBTS_GetDistanceBetweenKeys()
{
	NodeName = TEXT("Get distance between keys");

	InFirstKey.AllowNoneAsValue(true);

	InSecondKey.AllowNoneAsValue(true);

	OutDistanceKey.AllowNoneAsValue(true);
}

void UBTS_GetDistanceBetweenKeys::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (AAIController* OwnerController = InOwnerComp.GetAIOwner())
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent())
		{
			FVector FirstLocation(0);

			switch (FirstKeyType)
			{
				case ELocationContextType::Actor: 
				{
					if (AActor* FirstActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(InFirstKey.SelectedKeyName)))
					{
						FirstLocation = FirstActor->GetActorLocation();
					}
				}
				break;

				case ELocationContextType::Location:
				{
					FirstLocation = OwnerBlackboardComponent->GetValueAsVector(InFirstKey.SelectedKeyName);
				}
				break;

				default: break;
			}
			FVector SecondLocation(0);

			switch (SecondKeyType)
			{
				case ELocationContextType::Actor:
				{
					if (AActor* SecondActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(InSecondKey.SelectedKeyName)))
					{
						SecondLocation = SecondActor->GetActorLocation();
					}
				}
				break;

				case ELocationContextType::Location:
				{
					SecondLocation = OwnerBlackboardComponent->GetValueAsVector(InSecondKey.SelectedKeyName);
				}
				break;

				default: break;
			}
			float OutDistance = (FirstLocation - SecondLocation).Size();

			OwnerBlackboardComponent->SetValueAsFloat(OutDistanceKey.SelectedKeyName, OutDistance);
		}
	}
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
