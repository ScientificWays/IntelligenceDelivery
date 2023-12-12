// Scientific Ways

#include "GAS/IDGameplayTags.h"

//#include "Gameplay/Types_Gameplay.h"

//#define DefineMovementModeTag(InTagVariable, InTagString, InMode) UE_DEFINE_GAMEPLAY_TAG_COMMENT(InTagVariable, InTagString, "Character movement mode tag.")// MovementModeTagMap.Add(InMode, InTagVariable)
//#define DefineCustomMovementModeTag(InTagVariable, InTagString, InMode) UE_DEFINE_GAMEPLAY_TAG_COMMENT(InTagVariable, InTagString, "Character custom movement mode tag.")// CustomMovementModeTagMap.Add(InMode, InTagVariable)

namespace FIDGameplayTags
{
	//TMap<uint8, FNativeGameplayTag> MovementModeTagMap = TMap<uint8, FNativeGameplayTag>();
	//TMap<uint8, FNativeGameplayTag> CustomMovementModeTagMap = TMap<uint8, FNativeGameplayTag>();

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Sprint, "Ability.Sprint", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Cling, "Ability.Cling", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Flashlight, "Ability.Flashlight", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Weapon, "Ability.Weapon", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Weapon_Aim, "Ability.Weapon.Aim", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Weapon_Reload, "Ability.Weapon.Reload", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Ladder, "Ability.Ladder", "TODO: Add description");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_AimActivate, "Ability.CancelBy.AimActivate", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_EquipHolster, "Ability.CancelBy.EquipHolster", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_MeleeActivate, "Ability.CancelBy.MeleeActivate", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_ReloadInputPress, "Ability.CancelBy.ReloadInputPress", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_SprintActivate, "Ability.CancelBy.SprintActivate", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_Stumbled, "Ability.CancelBy.Stumbled", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_Captured, "Ability.CancelBy.Captured", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_CancelBy_Incapped, "Ability.CancelBy.Incapped", "TODO: Add description");

	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_OwnerDead, "Ability.ActivateFail.IsDead", "Ability failed to activate because its owner is dead.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Cooldown, "Ability.ActivateFail.Cooldown", "Ability failed to activate because it is on cool down.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Cost, "Ability.ActivateFail.Cost", "Ability failed to activate because it did not pass the cost checks.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_GameMode, "Ability.ActivateFail.GameMode", "Ability failed to activate because game mode is blocking it.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_TagsBlocked, "Ability.ActivateFail.TagsBlocked", "Ability failed to activate because tags are blocking it.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_TagsMissing, "Ability.ActivateFail.TagsMissing", "Ability failed to activate because tags are missing.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_Networking, "Ability.ActivateFail.Networking", "Ability failed to activate because it did not pass the network checks.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_ActivateFail_ActivationGroup, "Ability.ActivateFail.ActivationGroup", "Ability failed to activate because of its activation group.");

	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Behavior_SurvivesDeath, "Ability.Behavior.SurvivesDeath", "An ability with this type tag should not be canceled due to death.");

	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_Spawned, "InitState.Spawned", "1: Actor/component has initially spawned and can be extended");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataAvailable, "InitState.DataAvailable", "2: All required data has been loaded/replicated and is ready for initialization");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_DataInitialized, "InitState.DataInitialized", "3: The available data has been initialized for this actor/component, but it is not ready for full gameplay");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(InitState_GameplayReady, "InitState.GameplayReady", "4: The actor/component is fully ready for active gameplay");

	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_Death, "GameplayEvent.Death", "Event that fires on death. This event only fires on the server.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_Reset, "GameplayEvent.Reset", "Event that fires once a player reset is executed.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayEvent_RequestReset, "GameplayEvent.RequestReset", "Event to request a player's pawn to be instantly replaced with a new one at a valid spawn location.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Duration, "SetByCaller.Duration", "SetByCaller tag used by gameplay effects with custom duration.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Magnitude, "SetByCaller.Magnitude", "SetByCaller tag used by gameplay effects with custom magnitude.");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_MoveSpeedMul, "SetByCaller.MoveSpeedMul", "SetByCaller tag used by move speed changing gameplay effects.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cheat_Invulnerable, "Cheat.Invulnerable", "Invulnerable cheat is active on the owner.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cheat_NoTarget, "Cheat.NoTarget", "NoTarget cheat is active on the owner.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Aiming, "State.Aiming", "Weapon aim state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_BeingRevived, "State.BeingRevived", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Blocking, "State.Blocking", "Melee block state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Captured, "State.Captured", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Capturing, "State.Capturing", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Crouching, "State.Crouching", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_EquipHolster, "State.EquipHolster", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_FlashlightOn, "State.FlashlightOn", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Ghost, "State.Ghost", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Incapped, "State.Incapped", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Invisible, "State.Invisible", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Jumping, "State.Jumping", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Kamikaze_Dash, "State.Kamikaze.Dash", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Preview, "State.Preview", "Preview actor state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Reloading, "State.Reloading", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Riposting, "State.Riposting", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Sprinting, "State.Sprinting", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Stumbled, "State.Stumbled", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Swinging, "State.Swinging", "Melee swing state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Ragdoll, "State.Ragdoll", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Dead, "State.Dead", "Owner is dead but not yet destroyed (most likely to be destroyed in the next tick).");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Dead_Started, "State.Dead.Started", "TODO: Add description");
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Dead_Finished, "State.Dead.Finished", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_WalkingSlow, "State.WalkingSlow", "TODO: Add description");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockActivation_All, "Effect.BlockActivation.All", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockActivation_Aim, "Effect.BlockActivation.Aim", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockActivation_Weapon, "Effect.BlockActivation.Weapon", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockActivation_Sprint, "Effect.BlockActivation.Sprint", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockAttack_Bullet, "Effect.BlockAttack.Bullet", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockAttack_Melee, "Effect.BlockAttack.Melee", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockAttack_Shove, "Effect.BlockAttack.Shove", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_BlockEffect_HealthRestore, "Effect.BlockEffect.HealthRestore", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_IgnoreAttack_Bullet, "Effect.IgnoreAttack.Bullet", "Bullet damage does not affect owner.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_IgnoreAttack_Melee, "Effect.IgnoreAttack.Melee", "Melee damage does not affect owner.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_IgnoreAttack_Shove, "Effect.IgnoreAttack.Shove", "Shove does not affect owner.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_HealthRestore, "Effect.HealthRestore", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_Flash, "Effect.Flash", "TODO: Add description");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Effect_ThirdPersonView, "Effect.ThirdPersonView", "TODO: Add description");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode, "MovementMode", "Used to check for any movement mode tag");

	/*DefineMovementModeTag(MovementMode_None, "MovementMode.None", MOVE_None);
	DefineMovementModeTag(MovementMode_Walking, "MovementMode.Walking", MOVE_Walking);
	DefineMovementModeTag(MovementMode_NavWalking, "MovementMode.NavWalking", MOVE_NavWalking);
	DefineMovementModeTag(MovementMode_Falling, "MovementMode.Falling", MOVE_Falling);
	DefineMovementModeTag(MovementMode_Swimming, "MovementMode.Swimming", MOVE_Swimming);
	DefineMovementModeTag(MovementMode_Flying, "MovementMode.Flying", MOVE_Flying);

	DefineCustomMovementModeTag(MovementMode_Custom_Ladder, "MovementMode.Custom.Ladder", static_cast<uint8>(EIDCustomMovementMode::Ladder));
	DefineCustomMovementModeTag(MovementMode_Custom_Cling, "MovementMode.Custom.Cling", static_cast<uint8>(EIDCustomMovementMode::Cling));
	DefineCustomMovementModeTag(MovementMode_Custom_InVehicle, "MovementMode.Custom.InVehicle", static_cast<uint8>(EIDCustomMovementMode::InVehicle));*/

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_None, "MovementMode.None", "Character movement mode tag.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_Walking, "MovementMode.Walking", "Character movement mode tag.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_NavWalking, "MovementMode.NavWalking", "Character movement mode tag.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_Falling, "MovementMode.Falling", "Character movement mode tag.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_Swimming, "MovementMode.Swimming", "Character movement mode tag.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_Flying, "MovementMode.Flying", "Character movement mode tag.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_Custom_Ladder, "MovementMode.Custom.Ladder", "Character custom movement mode tag.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_Custom_Cling, "MovementMode.Custom.Cling", "Character custom movement mode tag.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MovementMode_Custom_InVehicle, "MovementMode.Custom.InVehicle", "Character custom movement mode tag.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_Firearm_Shoot, "GameplayCue.Firearm.Shoot", "Complex cue which handles animations, tracers, and impacts");
}
