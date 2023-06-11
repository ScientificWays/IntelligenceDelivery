// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/IDGameplayTags.h"

#include "GameplayTagsManager.h"

#define AddTag(InTagVariable, InTagString, InDescriptionString) InTagVariable = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TEXT(InTagString)), FString(TEXT("(Native) ")) + FString(TEXT(InDescriptionString)));
#define AddMovementModeTag(InTagVariable, InTagString, InMode) AddTag(InTagVariable, InTagString, "Character movement mode tag."); GameplayTags.MovementModeTagMap.Add(InMode, InTagVariable);
#define AddCustomMovementModeTag(InTagVariable, InTagString, InMode) AddTag(InTagVariable, InTagString, "Character custom movement mode tag."); GameplayTags.CustomMovementModeTagMap.Add(InMode, InTagVariable);

FIDGameplayTags FIDGameplayTags::GameplayTags;

void FIDGameplayTags::InitializeNativeTags()
{
	UGameplayTagsManager& TagsManager = UGameplayTagsManager::Get();
	GameplayTags.AddAllTags(TagsManager);

	// Notify tags manager that we are done adding native tags.
	TagsManager.DoneAddingNativeTags();
}

void FIDGameplayTags::AddAllTags(UGameplayTagsManager& Manager)
{
	AddTag(Ability_Sprint, "Ability.Sprint", "TODO: Add description");
	AddTag(Ability_Cling, "Ability.Cling", "TODO: Add description");
	AddTag(Ability_Flashlight, "Ability.Flashlight", "TODO: Add description");
	AddTag(Ability_Item, "Ability.Item", "TODO: Add description");
	AddTag(Ability_Item_Aim, "Ability.Item.Aim", "TODO: Add description");
	AddTag(Ability_Item_Reload, "Ability.Item.Reload", "TODO: Add description");
	AddTag(Ability_Ladder, "Ability.Ladder", "TODO: Add description");

	AddTag(Ability_Cancel_AimActivate, "Ability.Cancel.AimActivate", "TODO: Add description");
	AddTag(Ability_Cancel_MeleeActivate, "Ability.Cancel.MeleeActivate", "TODO: Add description");
	AddTag(Ability_Cancel_ReloadInputPress, "Ability.Cancel.ReloadInputPress", "TODO: Add description");
	AddTag(Ability_Cancel_SprintActivate, "Ability.Cancel.SprintActivate", "TODO: Add description");
	AddTag(Ability_Cancel_StumbleReceive, "Ability.Cancel.StumbleReceive", "TODO: Add description");

	AddTag(Ability_ActivateFail_OwnerDead, "Ability.ActivateFail.IsDead", "Ability failed to activate because its owner is dead.");
	AddTag(Ability_ActivateFail_Cooldown, "Ability.ActivateFail.Cooldown", "Ability failed to activate because it is on cool down.");
	AddTag(Ability_ActivateFail_Cost, "Ability.ActivateFail.Cost", "Ability failed to activate because it did not pass the cost checks.");
	AddTag(Ability_ActivateFail_GameMode, "Ability.ActivateFail.GameMode", "Ability failed to activate because game mode is blocking it.");
	AddTag(Ability_ActivateFail_TagsBlocked, "Ability.ActivateFail.TagsBlocked", "Ability failed to activate because tags are blocking it.");
	AddTag(Ability_ActivateFail_TagsMissing, "Ability.ActivateFail.TagsMissing", "Ability failed to activate because tags are missing.");
	AddTag(Ability_ActivateFail_Networking, "Ability.ActivateFail.Networking", "Ability failed to activate because it did not pass the network checks.");
	AddTag(Ability_ActivateFail_ActivationGroup, "Ability.ActivateFail.ActivationGroup", "Ability failed to activate because of its activation group.");

	AddTag(Ability_Behavior_SurvivesDeath, "Ability.Behavior.SurvivesDeath", "An ability with this type tag should not be canceled due to death.");

	//AddTag(InitState_Spawned, "InitState.Spawned", "1: Actor/component has initially spawned and can be extended");
	//AddTag(InitState_DataAvailable, "InitState.DataAvailable", "2: All required data has been loaded/replicated and is ready for initialization");
	//AddTag(InitState_DataInitialized, "InitState.DataInitialized", "3: The available data has been initialized for this actor/component, but it is not ready for full gameplay");
	//AddTag(InitState_GameplayReady, "InitState.GameplayReady", "4: The actor/component is fully ready for active gameplay");

	//AddTag(GameplayEvent_Death, "GameplayEvent.Death", "Event that fires on death. This event only fires on the server.");
	//AddTag(GameplayEvent_Reset, "GameplayEvent.Reset", "Event that fires once a player reset is executed.");
	//AddTag(GameplayEvent_RequestReset, "GameplayEvent.RequestReset", "Event to request a player's pawn to be instantly replaced with a new one at a valid spawn location.");

	AddTag(SetByCaller_Damage, "SetByCaller.Damage", "SetByCaller tag used by damage gameplay effects.");
	AddTag(SetByCaller_Heal, "SetByCaller.Heal", "SetByCaller tag used by healing gameplay effects.");
	AddTag(SetByCaller_Duration, "SetByCaller.Duration", "SetByCaller tag used by gameplay effects with custom duration.");
	AddTag(SetByCaller_MoveSpeedMul, "SetByCaller.MoveSpeedMul", "SetByCaller tag used by move speed changing gameplay effects.");

	AddTag(Cheat_Invulnerable, "Cheat.Invulnerable", "Invulnerable cheat is active on the owner.");
	AddTag(Cheat_UnlimitedHealth, "Cheat.UnlimitedHealth", "UnlimitedHealth cheat is active on the owner.");

	AddTag(State_Aiming, "State.Aiming", "Weapon aim state");
	AddTag(State_BeingRevived, "State.BeingRevived", "TODO: Add description");
	AddTag(State_Blocking, "State.Blocking", "Melee block state");
	//AddTag(State_Captured, "State.Captured", "TODO: Add description");
	State_Captured = FGameplayTag::RequestGameplayTag(FName("State.Captured"));
	AddTag(State_Capturing, "State.Capturing", "TODO: Add description");
	AddTag(State_Clinging, "State.Clinging", "TODO: Add description");
	AddTag(State_Crouching, "State.Crouching", "TODO: Add description");
	AddTag(State_Driving, "State.Driving", "TODO: Add description");
	AddTag(State_FlashlightOn, "State.FlashlightOn", "TODO: Add description");
	//AddTag(State_Ghost, "State.Ghost", "TODO: Add description");
	State_Ghost = FGameplayTag::RequestGameplayTag(FName("State.Ghost"));
	AddTag(State_Incapped, "State.Incapped", "TODO: Add description");
	AddTag(State_Invisible, "State.Invisible", "TODO: Add description");
	AddTag(State_Jumping, "State.Jumping", "TODO: Add description");
	AddTag(State_Kamikaze_Dash, "State.Kamikaze.Dash", "TODO: Add description");
	AddTag(State_OnLadder, "State.OnLadder", "TODO: Add description");
	AddTag(State_Reloading, "State.Reloading", "TODO: Add description");
	AddTag(State_Riposting, "State.Riposting", "TODO: Add description");
	AddTag(State_Sprinting, "State.Sprinting", "TODO: Add description");
	//AddTag(State_Stumbled, "State.Stumbled", "TODO: Add description");
	State_Stumbled = FGameplayTag::RequestGameplayTag(FName("State.Stumbled"));
	AddTag(State_Swinging, "State.Swinging", "Melee swing state");
	//AddTag(State_Dead, "State.Dead", "TODO: Add description");
	State_Dead = FGameplayTag::RequestGameplayTag(FName("State.Dead"));
	AddTag(State_Dead_Started, "State.Dead.Started", "TODO: Add description");
	AddTag(State_Dead_Finished, "State.Dead.Finished", "TODO: Add description");
	AddTag(State_WalkingSlow, "State.WalkingSlow", "TODO: Add description");

	//AddTag(Effect_BlockActivation_All, "Effect.BlockActivation.All", "TODO: Add description");
	Effect_BlockActivation_All = FGameplayTag::RequestGameplayTag(FName("Effect.BlockActivation.All"));
	AddTag(Effect_BlockActivation_Aim, "Effect.BlockActivation.Aim", "TODO: Add description");
	AddTag(Effect_BlockActivation_Item, "Effect.BlockActivation.Item", "TODO: Add description");
	AddTag(Effect_BlockActivation_Sprint, "Effect.BlockActivation.Sprint", "TODO: Add description");
	AddTag(Effect_BlockAttack_Bullet, "Effect.BlockAttack.Bullet", "TODO: Add description");
	AddTag(Effect_BlockAttack_Melee, "Effect.BlockAttack.Melee", "TODO: Add description");
	AddTag(Effect_BlockAttack_Shove, "Effect.BlockAttack.Shove", "TODO: Add description");
	AddTag(Effect_BlockEffect_HealthRestore, "Effect.BlockEffect.HealthRestore", "TODO: Add description");
	AddTag(Effect_HealthRestore, "Effect.HealthRestore", "TODO: Add description");
	AddTag(Effect_Flash, "Effect.Flash", "TODO: Add description");

	AddMovementModeTag(Movement_Mode_Walking, "Movement.Mode.Walking", MOVE_Walking);
	AddMovementModeTag(Movement_Mode_NavWalking, "Movement.Mode.NavWalking", MOVE_NavWalking);
	AddMovementModeTag(Movement_Mode_Falling, "Movement.Mode.Falling", MOVE_Falling);
	AddMovementModeTag(Movement_Mode_Swimming, "Movement.Mode.Swimming", MOVE_Swimming);
	AddMovementModeTag(Movement_Mode_Flying, "Movement.Mode.Flying", MOVE_Flying);
	AddMovementModeTag(Movement_Mode_Custom, "Movement.Mode.Custom", MOVE_Custom);

	AddTag(GameplayCue_Firearm_Shoot, "GameplayCue.Firearm.Shoot", "Complex cue which handles animations, tracers, and impacts");
}

/*void FIDGameplayTags::AddTag(FGameplayTag& OutTag, const ANSICHAR* TagName, const ANSICHAR* TagComment)
{
	OutTag = UGameplayTagsManager::Get().AddNativeGameplayTag(FName(TagName), FString(TEXT("(Native) ")) + FString(TagComment));
}

void FIDGameplayTags::AddMovementModeTag(FGameplayTag& OutTag, const ANSICHAR* TagName, uint8 MovementMode)
{
	AddTag(OutTag, TagName, "Character movement mode tag.");
	GameplayTags.MovementModeTagMap.Add(MovementMode, OutTag);
}

void FIDGameplayTags::AddCustomMovementModeTag(FGameplayTag& OutTag, const ANSICHAR* TagName, uint8 CustomMovementMode)
{
	AddTag(OutTag, TagName, "Character custom movement mode tag.");
	GameplayTags.CustomMovementModeTagMap.Add(CustomMovementMode, OutTag);
}*/

FGameplayTag FIDGameplayTags::FindTagByString(FString InString, bool bMatchPartialString)
{
	const UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
	FGameplayTag OutTag = Manager.RequestGameplayTag(FName(*InString), false);

	if (!OutTag.IsValid() && bMatchPartialString)
	{
		FGameplayTagContainer AllTags;
		Manager.RequestAllGameplayTags(AllTags, true);

		for (const FGameplayTag& SampleTag : AllTags)
		{
			const FString& SampleString = SampleTag.ToString();

			if (SampleString.Contains(InString))
			{
				UE_LOG(LogGameplay, Display, TEXT("Could not find exact match for tag [%s] but found partial match on tag [%s]."), *InString, *SampleString);
				OutTag = SampleTag;
				break;
			}
		}
	}
	return OutTag;
}
