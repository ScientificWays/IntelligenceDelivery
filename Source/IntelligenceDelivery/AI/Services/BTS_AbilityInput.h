// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Gameplay.h"

#include "BTS_AbilityInput.generated.h"

/**
 * 
 */
UCLASS(meta = (KeyWords = "TryUseAbility, TryActivateAbility"))
class INTELLIGENCEDELIVERY_API UBTS_AbilityInput : public UBTService
{
	GENERATED_BODY()

public:

	UBTS_AbilityInput();
	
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
	void ToggleInputs(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, const bool bInPressInput, const bool bInReleaseInput);
//~ End Service

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	EIDAbilityInputID InputID;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnBecomeRelevantPressInput;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnBecomeRelevantReleaseInput;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnCeaseRelevantPressInput;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnCeaseRelevantReleaseInput;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnTickPressInput;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bOnTickReleaseInput;
//~ End Settings
};
