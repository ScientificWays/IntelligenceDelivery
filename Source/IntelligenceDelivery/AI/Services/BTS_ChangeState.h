// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_ChangeState.generated.h"

/**
 *	Change generic AI state. Owner should be IDAIController for this service to work.
 *	AIDAIController will be notified when state changed.
 *	AIDAIController's pawn will also be notified when state changed if it implements IPawnInterface (by default AIDCharacter_Base and AIDBuilding pawns)
 *	See K2_OnAIStateStart() and K2_OnAIStateEnd() events on those actors.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_ChangeState : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_ChangeState();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Service
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) override; // UBTNode
	void InitializeNofityFlags();
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTAuxiliaryNode
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTAuxiliaryNode
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) override; // UBTAuxiliaryNode
	void ToggleState(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const bool bInStartState, const bool bInEndState);
//~ End Service

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FName StateName;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnBecomeRelevantStartState;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnBecomeRelevantEndState;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnCeaseRelevantStartState;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnCeaseRelevantEndState;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnTickStartState;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnTickEndState;
//~ End Settings
};
