// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Tasks/BTTask_Wait.h"

#include "BTT_WaitInteract.generated.h"

/**
 *	Wait until interact event on TargetKey.
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_WaitInteract : public UBTTask_Wait
{
	GENERATED_BODY()
	
public:

	UBTT_WaitInteract();

//~ Begin Task
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset) override; // UBTNode
	virtual void OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree); // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTaskNode
	virtual void TickTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTTaskNode
	virtual void OnTaskFinished(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, EBTNodeResult::Type InTaskResult) override; // UBTTaskNode

	UFUNCTION()
	void OnInteractEventCallback();
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector TargetKey;

	// False = Start; True = Finish
	UPROPERTY(Category = "Settings", EditAnywhere, meta = (DisplayName = "Wait for Start/Finish"))
	bool bWaitStartOrFinish;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bCheckStateOnExecute;
//~ End Settings

//~ Begin Instance
public:

	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> OwnerTree;

	class FDefaultEventSignature* InteractDelegatePtr;
//~ End Instance
};
