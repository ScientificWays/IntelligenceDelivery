// Scientific Ways

#include "AI/IDAIController_Character.h"

#include "AI/Types_AI.h"

#include "Assets/Inventory/MeleeDataAsset.h"
#include "Assets/Inventory/WeaponDataAsset.h"
#include "Assets/Inventory/FirearmDataAsset.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "GAS/IDASC_Character.h"

AIDAIController_Character::AIDAIController_Character()
{
	
}

//~ Begin Pawn
void AIDAIController_Character::OnPossess(APawn* InPawn) // AController
{
	Super::OnPossess(InPawn);

	if (AIDCharacter_Base* ControlledCharacter = GetPawn<AIDCharacter_Base>())
	{
		BP_HandleActiveWeaponChanged(ControlledCharacter->GetCharacterASC()->GetWeaponBySlotType(ESlotType::Active).Asset);
	}
}
//~ End Pawn

//~ Begin Blackboard
bool AIDAIController_Character::InitializeBlackboard(UBlackboardComponent& InBlackboardComponent, UBlackboardData& InBlackboardAsset) // AAIController
{
	if (Super::InitializeBlackboard(InBlackboardComponent, InBlackboardAsset))
	{
		if (AIDCharacter_Base* ControlledCharacter = GetPawn<AIDCharacter_Base>())
		{
			BP_HandleActiveWeaponChanged(ControlledCharacter->GetCharacterASC()->GetWeaponBySlotType(ESlotType::Active).Asset);
		}
		return true;
	}
	return false;
}
//~ End Blackboard

//~ Begin Weapons
void AIDAIController_Character::BP_HandleActiveWeaponChanged_Implementation(const UWeaponDataAsset* InWeaponAsset)
{
	if (Blackboard)
	{
		if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(InWeaponAsset))
		{
			Blackboard->SetValueAsFloat(FIDBlackboard::CombatDesiredRangeMax, FirearmAsset->ShootDesiredRangeMax);
		}
		else if (const UMeleeDataAsset* MeleeAsset = Cast<UMeleeDataAsset>(InWeaponAsset))
		{
			Blackboard->SetValueAsFloat(FIDBlackboard::CombatDesiredRangeMax, MeleeAsset->SwingRange);
		}
		else
		{
			Blackboard->SetValueAsFloat(FIDBlackboard::CombatDesiredRangeMax, 1000.0f);
		}
	}
}
//~ End Weapons
