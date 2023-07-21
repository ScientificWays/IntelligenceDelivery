// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Subsystems/LocalPlayerSubsystem.h"

#include "Gameplay/Types_Interact.h"

#include "Framework/Types_Delegates.h"

#include "IDWidgetSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInventoryChangedSignature, int32, InTargetSlotIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInteractDataChangedSignature, const FInteractData&, InInteractData);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidgetSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:

	UIDWidgetSubsystem();

//~ Begin General
protected:
	virtual void Initialize(FSubsystemCollectionBase& InCollection) override; // USubsystem
	virtual void Deinitialize() override; // USubsystem

	bool ShouldNotify();

	static TArray<UIDWidgetSubsystem*> RegisteredSubsystemArray;
//~ End General

//~ Begin Viewport
protected:
	void OnViewportResizedCallback(FViewport* InViewportPtr, uint32 InIndex);
	
	UPROPERTY(Category = "Viewport", BlueprintAssignable, meta = (KeyWords = "OnViewportSizeChanged, ViewportResizedEvent"))
	FDefaultEventSignature OnViewportResized;

	FDelegateHandle ViewportResizedEventHandle;
//~ End Viewport

//~ Begin Players
public:
	static void NotifyPlayerStateArrayChanged();
	static void NotifyPlayerInfoChanged(class AIDPlayerState* InTargetPlayerState = nullptr);	
protected:

	UPROPERTY(Category = "Players", BlueprintAssignable)
	FDefaultEventSignature OnPlayerStateArrayChanged;
	
	UPROPERTY(Category = "Players", BlueprintAssignable)
	FPlayerStateSignature OnPlayerInfoChanged;
//~ End Players

//~ Begin Inventory
public:
	static void NotifyLocalInventoryChanged(int32 InTargetSlotIndex = -1);
	static void NotifyLocalActiveItemInfoChanged();
	static void NotifyCharacterRelevantItemArrayChanged(class AIDCharacter_Base* InCharacter);	
protected:
	
	UPROPERTY(Category = "Inventory | Local", BlueprintAssignable)
	FInventoryChangedSignature OnLocalInventoryChanged;
	
	UPROPERTY(Category = "Inventory | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalActiveItemInfoChanged;
	
	UPROPERTY(Category = "Inventory", BlueprintAssignable)
	FCharacterSignature OnCharacterRelevantItemArrayChanged;
//~ End Inventory

//~ Begin Interact
public:
	static void NotifyLocalInteractDataChanged(const FInteractData& InInteractData);
protected:

	UPROPERTY(Category = "Interact | Local", BlueprintAssignable)
	FInteractDataChangedSignature OnLocalInteractDataChanged;
//~ End Interact

//~ Begin Firearm
public:
	static void NotifyLocalFirearmShoot();
protected:
	
	UPROPERTY(Category = "Firearm | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalFirearmShoot;
//~ End Firearm

//~ Begin ClassSelect
public:
	static void NotifyLocalClassSelectArrayChanged();
protected:

	UPROPERTY(Category = "ClassSelect | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalClassSelectArrayChanged;
//~ End ClassSelect

//~ Begin Cooldown
public:
	static void NotifyAbilityCooldownInfoChanged(class UIDGA_Base* InAbility);
protected:

	UPROPERTY(Category = "Cooldown", BlueprintAssignable)
	FAbilityBaseSignature OnAbilityCooldownInfoChanged;
//~ End Cooldown

//~ Begin GhostMode
public:
	static void NotifyLocalGhostModeChanged();
	static void NotifyLocalCanLeaveGhostModeChanged();
protected:

	UPROPERTY(Category = "GhostMode | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalGhostModeChanged;
	
	UPROPERTY(Category = "GhostMode | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalCanLeaveGhostModeChanged;
//~ End GhostMode
};
