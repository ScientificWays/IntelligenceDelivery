// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CanPlace.generated.h"

/**
 *	Check if Owner's current PreviewActor can be placed
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CanPlace : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CanPlace();

//~ Begin Decorator
protected:
	virtual void OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree); // UBTNode
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTDecorator
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTDecorator
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator

	UFUNCTION()
	void OnPreviewActorStateChangedCallback();
//~ End Decorator

//~ Begin Settings
public:

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bNotifyObserverOnStateChanged;
//~ End Settings

//~ Begin Instance
public:

	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> OwnerTree;
//~ End Instance
};
