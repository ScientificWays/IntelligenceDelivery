// Scientific Ways

#include "Gameplay/HiddenInGameManagerComponent.h"

UHiddenInGameManagerComponent::UHiddenInGameManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
}

//~ Begin HiddenInGame
void UHiddenInGameManagerComponent::AddHiddenInGameSource_Local(const FName& InSource)
{
	HiddenInGameSourceArray.Add(InSource);
	UpdateHiddenInGame_Local();
}

void UHiddenInGameManagerComponent::RemoveHiddenInGameSource_Local(const FName& InSource)
{
	HiddenInGameSourceArray.Remove(InSource);
	UpdateHiddenInGame_Local();
}

void UHiddenInGameManagerComponent::UpdateHiddenInGame_Local()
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
