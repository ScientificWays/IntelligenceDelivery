// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Subsystems/WorldSubsystem.h"

#include "Gameplay/Types_Interact.h"

#include "Framework/Types_Delegates.h"

#include "IDWidgetSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGenericWidgetEventSignature, UWidget*, InWidget, const FName&, InTag, int32, InExtraData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FInventoryChangedSignature, class AIDCharacter_Base*, InCharacter, int32, InTargetSlotIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FInteractDataChangedSignature, class AIDCharacter_Base*, InCharacter, const FInteractData&, InInteractData);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidgetSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	UIDWidgetSubsystem();

	static UIDWidgetSubsystem* Get(const UObject* InWCO);

//~ Begin Initialize
protected:
	virtual void Initialize(FSubsystemCollectionBase& InCollection) override; // USubsystem
	virtual void Deinitialize() override; // USubsystem
//~ End Initialize
	
//~ Begin Generic
public:

	// Common use for this is to avoid circular references (e.g. callbacks from child to parent widgets)
	UPROPERTY(Category = "Generic", BlueprintAssignable, BlueprintCallable, meta = (AutoCreateRefTerm = "InTag", DefaultToSelf = "InWidget"))
	FGenericWidgetEventSignature OnGenericWidgetEvent;
//~ End Generic

//~ Begin Viewport
public:

	UPROPERTY(Category = "Viewport", BlueprintAssignable, BlueprintCallable, meta = (KeyWords = "OnViewportSizeChanged, ViewportResizedEvent"))
	FDefaultEventSignature OnViewportResized;

protected:
	void OnViewportResizedCallback(FViewport* InViewportPtr, uint32 InIndex);
	FDelegateHandle ViewportResizedEventHandle;
//~ End Viewport

//~ Begin Players
public:

	UPROPERTY(Category = "Players", BlueprintAssignable, BlueprintCallable)
	FPlayerStateSignature OnPlayerBeginPlay;

	UPROPERTY(Category = "Players", BlueprintAssignable, BlueprintCallable)
	FPlayerStateSignature OnPlayerEndPlay;
	
	UPROPERTY(Category = "Players", BlueprintAssignable, BlueprintCallable)
	FPlayerStateSignature OnPlayerInfoChanged;

	UPROPERTY(Category = "Players", BlueprintAssignable, BlueprintCallable)
	FPlayerStateSignature OnPlayerStatsChanged;

	UPROPERTY(Category = "Players", BlueprintAssignable, BlueprintCallable)
	FDefaultEventSignature OnPlayerStateArrayChanged;
//~ End Players

//~ Begin Inventory
public:

	UPROPERTY(Category = "Inventory", BlueprintAssignable, BlueprintCallable, meta = (KeyWords = "OnInventory"))
	FInventoryChangedSignature OnCharacterInventoryChanged;

	UPROPERTY(Category = "Inventory", BlueprintAssignable, meta = (KeyWords = "OnHolsterMontage"))
	FCharacterSignature OnCharacterHolsterMontageToggleDelegate;

	UPROPERTY(Category = "Inventory", BlueprintAssignable, BlueprintCallable, meta = (KeyWords = "OnRelevantWeapon"))
	FCharacterSignature OnCharacterRelevantWeaponArrayChanged;
//~ End Inventory

//~ Begin Interact
public:

	UPROPERTY(Category = "Interact", BlueprintAssignable, BlueprintCallable)
	FInteractDataChangedSignature OnCharacterInteractDataChanged;
//~ End Interact

//~ Begin Firearm
public:

	UPROPERTY(Category = "Firearm", BlueprintAssignable, BlueprintCallable)
	FCharacterSignature OnCharacterShoot;
//~ End Firearm

//~ Begin ClassSelect
public:

	UPROPERTY(Category = "ClassSelect | Local", BlueprintAssignable, BlueprintCallable)
	FPlayerControllerSignature OnPlayerClassSelectArrayChanged;
//~ End ClassSelect
	
//~ Begin Cooldown
public:

	UPROPERTY(Category = "Cooldown", BlueprintAssignable, BlueprintCallable)
	FAbilityBaseSignature OnAbilityVisualCooldownChanged;
//~ End Cooldown

//~ Begin GhostMode
public:

	UPROPERTY(Category = "GhostMode", BlueprintAssignable, BlueprintCallable)
	FCharacterSignature OnCharacterGhostModeChanged;
	
	UPROPERTY(Category = "GhostMode", BlueprintAssignable, BlueprintCallable)
	FCharacterSignature OnCharacterCanLeaveGhostModeChanged;
//~ End GhostMode
};
