// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Subsystems/GameInstanceSubsystem.h"

#include "Gameplay/Types_Interact.h"

#include "Framework/Types_Delegates.h"

#include "IDWidgetSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInventoryChangedSignature, int32, InTargetSlotIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInteractDataChangedSignature, const FInteractData&, InInteractData);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDWidgetSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UIDWidgetSubsystem();

//~ Begin General
public:
	static UIDWidgetSubsystem* Get();
protected:
	virtual void Initialize(FSubsystemCollectionBase& InCollection) override; // USubsystem
	virtual void Deinitialize() override; // USubsystem

	static bool ShouldNotify();

	static UIDWidgetSubsystem* CachedIDWidgetSubsystem;
//~ End General

//~ Begin Viewport
protected:
	void OnViewportResizedEvent(FViewport* InViewportPtr, uint32 InIndex);
	
	UPROPERTY(Category = "Viewport", BlueprintAssignable, meta = (KeyWords = "OnViewportSizeChanged, ViewportResizedEvent"))
	FDefaultEventSignature OnAnyViewportSizeChanged;

	FDelegateHandle ViewportResizedEventHandle;
//~ End Viewport

//~ Begin Players
public:
	
	//UFUNCTION(Category = "Players", BlueprintCallable)
	static void NotifyPlayerStateArrayChanged();
	
	//UFUNCTION(Category = "Players", BlueprintCallable)
	static void NotifyPlayerInfoChanged(class AIDPlayerState* InTargetPlayerState = nullptr);
	
protected:

	UPROPERTY(Category = "Players", BlueprintAssignable)
	FDefaultEventSignature OnPlayerStateArrayChanged;
	
	UPROPERTY(Category = "Players", BlueprintAssignable)
	FPlayerStateSignature OnPlayerInfoChanged;
//~ End Players

//~ Begin Inventory
public:
	
	//UFUNCTION(Category = "Inventory | Local", BlueprintCallable)
	static void NotifyLocalInventoryChanged(int32 InTargetSlotIndex = -1);
	
	//UFUNCTION(Category = "Inventory | Local", BlueprintCallable)
	static void NotifyLocalActiveItemInfoChanged();
	
	//UFUNCTION(Category = "Inventory", BlueprintCallable)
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
	
	//UFUNCTION(Category = "Interact | Local", BlueprintCallable)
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
	
	//UFUNCTION(Category = "ClassSelect | Local", BlueprintCallable)
	static void NotifyLocalClassSelectArrayChanged();

protected:

	UPROPERTY(Category = "ClassSelect | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalClassSelectArrayChanged;
//~ End ClassSelect

//~ Begin Cooldown
public:
	
	//UFUNCTION(Category = "Cooldown", BlueprintCallable)
	static void NotifyAbilityCooldownInfoChanged(class UIDGA_Base* InAbility);

protected:

	UPROPERTY(Category = "Cooldown", BlueprintAssignable)
	FAbilityBaseSignature OnAbilityCooldownInfoChanged;
//~ End Cooldown

//~ Begin GhostMode
public:
	
	//UFUNCTION(Category = "GhostMode | Local", BlueprintCallable)
	static void NotifyLocalGhostModeChanged();
	
	//UFUNCTION(Category = "GhostMode | Local", BlueprintCallable)
	static void NotifyLocalCanLeaveGhostModeChanged();

protected:

	UPROPERTY(Category = "GhostMode | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalGhostModeChanged;
	
	UPROPERTY(Category = "GhostMode | Local", BlueprintAssignable)
	FDefaultEventSignature OnLocalCanLeaveGhostModeChanged;
//~ End GhostMode
};
