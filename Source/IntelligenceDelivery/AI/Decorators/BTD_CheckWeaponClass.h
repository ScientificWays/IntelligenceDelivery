// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTD_CheckWeaponClass.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CheckWeaponClass : public UBTDecorator
{
	GENERATED_BODY()

public:

	UBTD_CheckWeaponClass();

//~ Begin Decorator
protected:
	virtual FString GetStaticDescription() const override; // UBTNode
	virtual void OnInstanceCreated(UBehaviorTreeComponent& InOwnerTree); // UBTNode
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTAuxiliaryNode
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTAuxiliaryNode
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator

	UFUNCTION()
	void OnActiveWeaponChangedCallback();
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "!bUseSlotType"))
	const TSubclassOf<class UWeaponDataAsset> WeaponAssetClass;

	UPROPERTY(Category = "Settings", EditAnywhere)
	bool bNotifyObserverOnActiveWeaponChanged;
//~ End Settings

//~ Begin Instance
public:

	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> OwnerTree;
//~ End Instance
};
