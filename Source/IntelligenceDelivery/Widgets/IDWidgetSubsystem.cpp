// Scientific Ways

#include "Widgets/IDWidgetSubsystem.h"

//~ Begin General
UIDWidgetSubsystem* UIDWidgetSubsystem::CachedIDWidgetSubsystem = nullptr;

UIDWidgetSubsystem::UIDWidgetSubsystem()
{

}

UIDWidgetSubsystem* UIDWidgetSubsystem::Get()
{
	check(CachedIDWidgetSubsystem);
	return CachedIDWidgetSubsystem;
}

void UIDWidgetSubsystem::Initialize(FSubsystemCollectionBase& InCollection) // USubsystem
{
	Super::Initialize(InCollection);

	CachedIDWidgetSubsystem = this;
}

void UIDWidgetSubsystem::Deinitialize() // USubsystem
{
	Super::Deinitialize();

	CachedIDWidgetSubsystem = nullptr;
}

bool UIDWidgetSubsystem::ShouldNotify()
{
	return CachedIDWidgetSubsystem && CachedIDWidgetSubsystem->GetWorld() && !CachedIDWidgetSubsystem->GetWorld()->bIsTearingDown;
}
//~ End General

//~ Begin Players
void UIDWidgetSubsystem::NotifyPlayerStateArrayChanged()
{
	if (ShouldNotify())
	{
		Get()->OnPlayerStateArrayChanged.Broadcast();
	}
}

void UIDWidgetSubsystem::NotifyPlayerInfoChanged(AIDPlayerState* InTargetPlayerState)
{
	if (ShouldNotify())
	{
		Get()->OnPlayerInfoChanged.Broadcast(InTargetPlayerState);
	}
}
//~ End Players

//~ Begin Inventory
void UIDWidgetSubsystem::NotifyLocalInventoryChanged(int32 InTargetSlotIndex)
{
	if (ShouldNotify())
	{
		Get()->OnLocalInventoryChanged.Broadcast(InTargetSlotIndex);
	}
}

void UIDWidgetSubsystem::NotifyLocalActiveItemInfoChanged()
{
	if (ShouldNotify())
	{
		Get()->OnLocalActiveItemInfoChanged.Broadcast();
	}
}

void UIDWidgetSubsystem::NotifyCharacterRelevantItemArrayChanged(AIDCharacter_Base* InCharacter)
{
	if (ShouldNotify())
	{
		Get()->OnCharacterRelevantItemArrayChanged.Broadcast(InCharacter);
	}
}
//~ End Inventory

//~ Begin Interact
void UIDWidgetSubsystem::NotifyLocalInteractDataChanged(const FInteractData& InInteractData)
{
	if (ShouldNotify())
	{
		Get()->OnLocalInteractDataChanged.Broadcast(InInteractData);
	}
}
//~ End Interact

//~ Begin ClassSelect
void UIDWidgetSubsystem::NotifyLocalClassSelectArrayChanged()
{
	if (ShouldNotify())
	{
		Get()->OnLocalClassSelectArrayChanged.Broadcast();
	}
}
//~ End ClassSelect

//~ Begin ClassSelect
void UIDWidgetSubsystem::NotifyLocalCooldownInfoChanged()
{
	if (ShouldNotify())
	{
		Get()->OnLocalCooldownInfoChanged.Broadcast();
	}
}
//~ End ClassSelect

//~ Begin GhostMode
void UIDWidgetSubsystem::NotifyLocalGhostModeChanged()
{
	if (ShouldNotify())
	{
		Get()->OnLocalGhostModeChanged.Broadcast();
	}
}

void UIDWidgetSubsystem::NotifyLocalCanLeaveGhostModeChanged()
{
	if (ShouldNotify())
	{
		Get()->OnLocalCanLeaveGhostModeChanged.Broadcast();
	}
}
//~ End GhostMode
