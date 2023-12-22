// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "AI/IDAIController.h"

#include "IDAIController_Character.generated.h"

/**
 *	Use this controller as base for all characters except NPCs (see IDAIController_NPC).
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDAIController_Character : public AIDAIController
{
	GENERATED_BODY()

public:

	AIDAIController_Character();
	
//~ Begin Pawn
protected:
	virtual void OnPossess(APawn* InPawn) override; // AController
//~ End Pawn

//~ Begin Blackboard
protected:
	virtual bool InitializeBlackboard(UBlackboardComponent& InBlackboardComponent, UBlackboardData& InBlackboardAsset) override; // AAIController
//~ End Blackboard

//~ Begin Weapons
public:

	/*
	 *	Default implementation changes Blackboard's CombatDesiredRangeMax key using asset data.
	 *	@param	InWeaponAsset New active weapon asset. If null, CombatDesiredRangeMax will be set to 1000.0 in default implementation
	 */
	UFUNCTION(Category = "Weapons", BlueprintNativeEvent)
	void BP_HandleActiveWeaponChanged(const class UWeaponDataAsset* InWeaponAsset);
//~ End Weapons
};
