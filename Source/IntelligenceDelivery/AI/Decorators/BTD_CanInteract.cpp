// Scientific Ways

#include "AI/Decorators/BTD_CanInteract.h"

#include "AI/Types_AI.h"

#include "Framework/IDGameState.h"

#include "Interfaces/InteractInterface.h"

UBTD_CanInteract::UBTD_CanInteract()
{
	NodeName = TEXT("Can Interact");

	INIT_DECORATOR_NODE_NOTIFY_FLAGS();

	SourceKey.AllowNoneAsValue(false);
	SourceKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, SourceKey), AActor::StaticClass());
	SourceKey.SelectedKeyName = FBlackboard::KeySelf;

	TargetKey.AllowNoneAsValue(false);
	TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, TargetKey), AActor::StaticClass());
	TargetKey.SelectedKeyName = FIDBlackboard::KeyInteractActor;

	bCheckDistance = true;
}

//~ Begin Decorator
FString UBTD_CanInteract::GetStaticDescription() const // UBTNode
{
	FString SourceDescription = SourceKey.IsSet() ? SourceKey.SelectedKeyName.ToString() : TEXT("(invalid)");
	FString TargetDescription = TargetKey.IsSet() ? TargetKey.SelectedKeyName.ToString() : TEXT("(invalid)");
	return FString::Printf(TEXT("Can %s interact with %s"), *SourceDescription, *TargetDescription);
}

void UBTD_CanInteract::InitializeFromAsset(UBehaviorTree& InTreeAsset) // UBTNode
{
	Super::InitializeFromAsset(InTreeAsset);

	if (UBlackboardData* BlackboardData = GetBlackboardAsset())
	{
		SourceKey.ResolveSelectedKey(*BlackboardData);
		TargetKey.ResolveSelectedKey(*BlackboardData);
	}
}

bool UBTD_CanInteract::CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const // UBTDecorator
{
	if (UBlackboardComponent* BlackboardComponent = InOwnerTree.GetBlackboardComponent())
	{
		if (TScriptInterface<IInteractInterface> Source = BlackboardComponent->GetValueAsObject(SourceKey.SelectedKeyName))
		{
			if (TScriptInterface<IInteractInterface> Target = BlackboardComponent->GetValueAsObject(TargetKey.SelectedKeyName))
			{
				if (bCheckDistance)
				{
					AIDGameState* IDGameState = Cast<AIDGameState>(UGameplayStatics::GetGameState(&InOwnerTree));
					check(IDGameState);
					const float InteractDistance = IDGameState->BP_GetInteractMaxDistance(Source) - 32.0f;

					FVector SourceLocation, TargetLocation;
					BlackboardComponent->GetLocationFromEntry(SourceKey.GetSelectedKeyID(), SourceLocation);
					BlackboardComponent->GetLocationFromEntry(TargetKey.GetSelectedKeyID(), TargetLocation);

					if ((TargetLocation - SourceLocation).SizeSquared() > FMath::Square(InteractDistance))
					{
						return false;
					}
				}
				float InteractDuration = 0.0f;
				return Target->CanReceiveInteractFrom(Source, InteractDuration);
			}
		}
	}
	return false;
}
//~ End Decorator
