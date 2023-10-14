// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Gameplay.h"

#include "AI/Decorators/BTD_Tickable.h"

#include "BTD_CanActivateAbility.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTD_CanActivateAbility : public UBTD_Tickable
{
	GENERATED_BODY()

	/*struct FThisTaskMemory
	{
		FGameplayAbilitySpec* AbilitySpec;
	};*/

public:

	UBTD_CanActivateAbility();

//~ Begin Decorator
protected:
	//virtual uint16 GetInstanceMemorySize() const override; // UBTNode
	virtual FString GetStaticDescription() const override; // UBTNode
	//virtual void OnBecomeRelevant(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) override; // UBTAuxiliaryNode
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory) const override; // UBTDecorator
	FGameplayAbilitySpec* TryGetAbilitySpec(const UBehaviorTreeComponent& InOwnerTree, const UAbilitySystemComponent* FromASC) const;
//~ End Decorator

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", EditAnywhere, meta = (EditCondition = "AbilityClassKey != nullptr"))
	EIDAbilityInputID InputID;

	UPROPERTY(Category = "Settings", EditAnywhere)
	FBlackboardKeySelector AbilityClassKey; // If set, find ability by class

	//UPROPERTY(Category = "Settings", EditAnywhere)
	//bool bTryCacheAbilityOnBecomeRelevant;
//~ End Settings
};
