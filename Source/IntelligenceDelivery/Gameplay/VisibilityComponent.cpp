// Scientific Ways

#include "Gameplay/VisibilityComponent.h"

UVisibilityComponent::UVisibilityComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
}

//~ Begin HiddenInGame
void UVisibilityComponent::AddHiddenInGameSource_Local(const FName& InSource)
{
	HiddenInGameSourceArray.Add(InSource);
	UpdateHiddenInGame_Local();
}

void UVisibilityComponent::RemoveHiddenInGameSource_Local(const FName& InSource)
{
	HiddenInGameSourceArray.Remove(InSource);
	UpdateHiddenInGame_Local();
}

void UVisibilityComponent::UpdateHiddenInGame_Local()
{
	if (HiddenInGameSourceArray.Num() > 0)
	{
		GetOwner()->SetActorHiddenInGame(true);
	}
	else
	{
		GetOwner()->SetActorHiddenInGame(false);
	}
}
//~ End HiddenInGame
