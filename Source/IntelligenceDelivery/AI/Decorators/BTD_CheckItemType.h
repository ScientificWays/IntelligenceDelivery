// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "BTD_CheckItemType.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckItemType : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CheckItemType();

//~ Begin Decorator
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual void OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree); // UBTNode
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTAuxiliaryNode
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTAuxiliaryNode
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator

	UFUNCTION()
	void OnActiveItemChangedCallback();
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere)
	EItemType ItemType;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bNotifyObserverOnActiveItemChanged;
//~ End Settings

//~ Begin Instance
public:

	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> OwnerTree;
//~ End Instance
};
