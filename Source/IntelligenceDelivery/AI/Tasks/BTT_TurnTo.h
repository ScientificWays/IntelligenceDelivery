// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/Types_AI.h"

#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"

#include "BTT_TurnTo.generated.h"

/**
 *	Turn [To] or [Relative To] selected BlackboardKey Target or Owner if not set
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTT_TurnTo : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

	struct FThisTaskMemory
	{
		FRotator TargetRotation;
		float UpdateTimeLeft;
	};

public:

	UBTT_TurnTo();
	
//~ Begin Task
protected:
	virtual uint16 GetInstanceMemorySize() const override; // UBTNode
	virtual FString GetStaticDescription() const; // UBTNode
	virtual void DescribeRuntimeValues(const UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, EBTDescriptionVerbosity::Type InVerbosity, TArray<FString>& OutValues) const override; // UBTNode
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTTaskNode
	virtual void TickTask(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) override; // UBTTaskNode
	bool UpdateTargetRotation(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory);
	EBTNodeResult::Type UpdateCurrentRotation(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime);
//~ End Task

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	FRotator Offset;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (ClampMin = "-1.0"))
	float ConstantSpeed;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "ConstantSpeed > 0.0"))
	bool bStopWhenGoalReached;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "bStopWhenGoalReached", ClampMin = "0.001"))
	float GoalTolerance;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bClearAllFocuses;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bTargetAsRotation;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bTargetAsRotation"))
	bool bTurnToTargetViewLocation;

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (ClampMin = "-1.0"))
	float TargetRotationUpdateRate;

#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bDrawDebug;
#endif // WITH_EDITORONLY_DATA
//~ End Settings
};
