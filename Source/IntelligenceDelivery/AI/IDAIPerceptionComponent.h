// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAIPerceptionComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAIPerceptionComponent : public UAIPerceptionComponent
{
	GENERATED_BODY()
	
public:

	UIDAIPerceptionComponent();
	
//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // UActorComponent
//~ End Initialize

//~ Begin Perception
public:

	UFUNCTION(Category = "Perception", BlueprintCallable)
	bool HasAnyCurrentlyPerceivedActors(TSubclassOf<UAISense> InFilterSense = nullptr) const;
//~ End Perception
	
//~ Begin Services
public:
	void RegisterGetPerceptionTargetService(class UBTS_GetPerceptionTarget& InNode, UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory);
	void UnRegisterGetPerceptionTargetService(uint8* InNodeMemory);
protected:

	struct FPerceptionTargetServiceData
	{
		class UBTS_GetPerceptionTarget* Node;
		UBehaviorTreeComponent* OwnerTree;
		uint8* NodeMemory;

		FORCEINLINE bool operator==(const FPerceptionTargetServiceData& InOther) const { return NodeMemory == InOther.NodeMemory; }
		FORCEINLINE bool operator!=(const FPerceptionTargetServiceData& InOther) const { return !(*this == InOther); }
	};
	TArray<FPerceptionTargetServiceData> PerceptionTargetServiceDataArray;
//~ End Services

//~ Begin Update
protected:

	UFUNCTION()
	void OnPerceptionUpdatedCallback(const TArray<AActor*>& InUpdatedActors);
//~ End Update
};
