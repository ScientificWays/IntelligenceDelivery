// Scientific Ways

#include "Widgets/IDWidgetSubsystem.h"

#define BROADCAST_CHECKED(InDelegate, ...) for (UIDWidgetSubsystem* SampleSubsystem : RegisteredSubsystemArray) if (SampleSubsystem->ShouldNotify()) { SampleSubsystem->InDelegate.Broadcast(__VA_ARGS__); }

//~ Begin General
TArray<UIDWidgetSubsystem*> UIDWidgetSubsystem::RegisteredSubsystemArray = TArray<UIDWidgetSubsystem*>();

UIDWidgetSubsystem::UIDWidgetSubsystem()
{

}

void UIDWidgetSubsystem::Initialize(FSubsystemCollectionBase& InCollection) // USubsystem
{
	Super::Initialize(InCollection);

	RegisteredSubsystemArray.Add(this);
	ViewportResizedEventHandle = FViewport::ViewportResizedEvent.AddUObject(this, &UIDWidgetSubsystem::OnViewportResizedCallback);
}

void UIDWidgetSubsystem::Deinitialize() // USubsystem
{
	Super::Deinitialize();

	RegisteredSubsystemArray.Remove(this);
	FViewport::ViewportResizedEvent.Remove(ViewportResizedEventHandle);
}

bool UIDWidgetSubsystem::ShouldNotify()
{
	return GetWorld() && !GetWorld()->bIsTearingDown;
}
//~ End General

//~ Begin Viewport
void UIDWidgetSubsystem::OnViewportResizedCallback(FViewport* InViewportPtr, uint32 InIndex)
{
	BROADCAST_CHECKED(OnViewportResized);
}
//~ End Viewport

//~ Begin Players
void UIDWidgetSubsystem::NotifyPlayerStateArrayChanged()
{
	BROADCAST_CHECKED(OnPlayerStateArrayChanged);
}

void UIDWidgetSubsystem::NotifyPlayerInfoChanged(AIDPlayerState* InTargetPlayerState)
{
	BROADCAST_CHECKED(OnPlayerInfoChanged, InTargetPlayerState);
}
//~ End Players

//~ Begin Inventory
void UIDWidgetSubsystem::NotifyLocalInventoryChanged(int32 InTargetSlotIndex)
{
	BROADCAST_CHECKED(OnLocalInventoryChanged, InTargetSlotIndex);
}

void UIDWidgetSubsystem::NotifyLocalActiveItemInfoChanged()
{
	BROADCAST_CHECKED(OnLocalActiveItemInfoChanged);
}

void UIDWidgetSubsystem::NotifyCharacterRelevantItemArrayChanged(AIDCharacter_Base* InCharacter)
{
	BROADCAST_CHECKED(OnCharacterRelevantItemArrayChanged, InCharacter);
}
//~ End Inventory

//~ Begin Interact
void UIDWidgetSubsystem::NotifyLocalInteractDataChanged(const FInteractData& InInteractData)
{
	BROADCAST_CHECKED(OnLocalInteractDataChanged, InInteractData);
}
//~ End Interact

//~ Begin Firearm
void UIDWidgetSubsystem::NotifyLocalFirearmShoot()
{
	BROADCAST_CHECKED(OnLocalFirearmShoot);
}
//~ End Firearm

//~ Begin ClassSelect
void UIDWidgetSubsystem::NotifyLocalClassSelectArrayChanged()
{
	BROADCAST_CHECKED(OnLocalClassSelectArrayChanged);
}
//~ End ClassSelect

//~ Begin Cooldown
void UIDWidgetSubsystem::NotifyAbilityCooldownInfoChanged(UIDGA_Base* InAbility)
{
	BROADCAST_CHECKED(OnAbilityCooldownInfoChanged, InAbility);
}
//~ End Cooldown

//~ Begin GhostMode
void UIDWidgetSubsystem::NotifyLocalGhostModeChanged()
{
	BROADCAST_CHECKED(OnLocalGhostModeChanged);
}

void UIDWidgetSubsystem::NotifyLocalCanLeaveGhostModeChanged()
{
	BROADCAST_CHECKED(OnLocalCanLeaveGhostModeChanged);
}
//~ End GhostMode
