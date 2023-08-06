// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "IDGameplayTags.generated.h"

/**
 *	Singleton containing native gameplay tags.
 */
struct FIDGameplayTags
{
public:
	static const FIDGameplayTags& Get() { return GameplayTags; }
	static void InitializeNativeTags();
	static FGameplayTag FindTagByString(FString InString, bool bMatchPartialString = false);

	FGameplayTag Ability_Sprint;
	FGameplayTag Ability_Cling;
	FGameplayTag Ability_Flashlight;
	FGameplayTag Ability_Item;
	FGameplayTag Ability_Item_Aim;
	FGameplayTag Ability_Item_Reload;
	FGameplayTag Ability_Ladder;

	FGameplayTag Ability_Cancel_AimActivate;
	FGameplayTag Ability_Cancel_MeleeActivate;
	FGameplayTag Ability_Cancel_ReloadInputPress;
	FGameplayTag Ability_Cancel_SprintActivate;
	FGameplayTag Ability_Cancel_StumbleReceive;

	FGameplayTag Ability_ActivateFail_OwnerDead;
	FGameplayTag Ability_ActivateFail_Cooldown;
	FGameplayTag Ability_ActivateFail_Cost;
	FGameplayTag Ability_ActivateFail_GameMode;
	FGameplayTag Ability_ActivateFail_TagsBlocked;
	FGameplayTag Ability_ActivateFail_TagsMissing;
	FGameplayTag Ability_ActivateFail_Networking;
	FGameplayTag Ability_ActivateFail_ActivationGroup;

	FGameplayTag Ability_Behavior_SurvivesDeath;

	// Initialization states for the GameFrameworkComponentManager, these are registered in order by IDGameInstance and some actors will skip right to GameplayReady
	//FGameplayTag InitState_Spawned; // Actor/component has initially spawned and can be extended
	//FGameplayTag InitState_DataAvailable; // All required data has been loaded/replicated and is ready for initialization
	//FGameplayTag InitState_DataInitialized; // The available data has been initialized for this actor/component, but it is not ready for full gameplay
	//FGameplayTag InitState_GameplayReady; // The actor/component is fully ready for active gameplay

	//FGameplayTag GameplayEvent_Death;
	//FGameplayTag GameplayEvent_Reset;
	//FGameplayTag GameplayEvent_RequestReset;

	FGameplayTag SetByCaller_Duration;
	FGameplayTag SetByCaller_Magnitude;
	FGameplayTag SetByCaller_MoveSpeedMul;

	FGameplayTag Cheat_Invulnerable;
	FGameplayTag Cheat_UnlimitedHealth;
	
	FGameplayTag State_Aiming;
	FGameplayTag State_BeingRevived;
	FGameplayTag State_Blocking;
	FGameplayTag State_Captured;
	FGameplayTag State_Capturing;
	//FGameplayTag State_Clinging;
	FGameplayTag State_Crouching;
	FGameplayTag State_Driving;
	FGameplayTag State_FlashlightOn;
	FGameplayTag State_Ghost;
	FGameplayTag State_Incapped;
	FGameplayTag State_Invisible;
	FGameplayTag State_Jumping;
	FGameplayTag State_Kamikaze_Dash;
	//FGameplayTag State_OnLadder;
	FGameplayTag State_Reloading;
	FGameplayTag State_Riposting;
	FGameplayTag State_Sprinting;
	FGameplayTag State_Stumbled;
	FGameplayTag State_Swinging;
	FGameplayTag State_Ragdoll;
	FGameplayTag State_Dead;
	FGameplayTag State_Dead_Started;
	FGameplayTag State_Dead_Finished;
	FGameplayTag State_WalkingSlow;

	FGameplayTag Effect_BlockActivation_All;
	FGameplayTag Effect_BlockActivation_Aim;
	FGameplayTag Effect_BlockActivation_Item;
	FGameplayTag Effect_BlockActivation_Sprint;
	FGameplayTag Effect_BlockAttack_Bullet;
	FGameplayTag Effect_BlockAttack_Melee;
	FGameplayTag Effect_BlockAttack_Shove;
	FGameplayTag Effect_BlockEffect_HealthRestore;
	FGameplayTag Effect_HealthRestore;
	FGameplayTag Effect_Flash;
	FGameplayTag Effect_ThirdPersonView;

	FGameplayTag MovementMode;

	FGameplayTag MovementMode_None;
	FGameplayTag MovementMode_Walking;
	FGameplayTag MovementMode_NavWalking;
	FGameplayTag MovementMode_Falling;
	FGameplayTag MovementMode_Swimming;
	FGameplayTag MovementMode_Flying;

	FGameplayTag MovementMode_Custom_Ladder;
	FGameplayTag MovementMode_Custom_Cling;

	TMap<uint8, FGameplayTag> MovementModeTagMap;
	TMap<uint8, FGameplayTag> CustomMovementModeTagMap;

	FGameplayTag GameplayCue_Firearm_Shoot;
	//FGameplayTag GameplayCue_Firearm_Reload;
	//FGameplayTag GameplayCue_Firearm_Impact;
	//FGameplayTag GameplayCue_Melee_Swing;
	//FGameplayTag GameplayCue_Melee_Parry;
	//FGameplayTag GameplayCue_Melee_Riposte;

private:
	void AddAllTags(UGameplayTagsManager& Manager);
	//void AddTag(FGameplayTag& OutTag, const ANSICHAR* TagName, const ANSICHAR* TagComment);
	//void AddMovementModeTag(FGameplayTag& OutTag, const ANSICHAR* TagName, uint8 MovementMode);
	//void AddCustomMovementModeTag(FGameplayTag& OutTag, const ANSICHAR* TagName, uint8 CustomMovementMode);

	static FIDGameplayTags GameplayTags;
};
