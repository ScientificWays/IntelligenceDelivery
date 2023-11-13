// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Services/BTService_BlackboardBase.h"

#include "BTS_UpdateOwnerHintOccupation.generated.h"

/**
 * 
 */
UCLASS(meta = (KeyWords = "TryUseAbility, TryActivateAbility"))
class INTELLIGENCEDELIVERY_API UBTS_UpdateOwnerHintOccupation : public UBTService_BlackboardBase
{
	GENERATED_BODY()

public:

	UBTS_UpdateOwnerHintOccupation();
	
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
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaSeconds) override; // UBTAuxiliaryNode
	void ToggleOccupation(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const bool bInPressInput, const bool bInReleaseInput);
//~ End Service

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnBecomeRelevantOccupy;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnBecomeRelevantUnOccupy;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnCeaseRelevantOccupy;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnCeaseRelevantUnOccupy;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnTickOccupy;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnTickUnOccupy;
//~ End Settings
};
