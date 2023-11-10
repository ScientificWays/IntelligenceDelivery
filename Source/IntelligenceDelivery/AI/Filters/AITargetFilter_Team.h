// Scientific Ways

#pragma once

#include "CoreMinimal.h"

#include "AI/Filters/AITargetFilter_Base.h"

#include "AITargetFilter_Team.generated.h"

/**
 *
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetFilter_Team : public UAITargetFilter_Base
{
	GENERATED_BODY()

public:

	UAITargetFilter_Team();
	
//~ Begin Filter
public:
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) override; // UAITargetFilter_Base
	virtual void FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const override; // UAITargetFilter_Base
	FORCEINLINE FGenericTeamId GetReferenceTeamId(UBlackboardComponent* InBlackboardComponent) const;
//~ End Filter

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName ReferenceTeamName;

	// Can be team Name or Object with team
	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector ReferenceTeamKey;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bFilterEnemies;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bFilterNeutrals;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bFilterFriendlies;
//~ End Settings
};
