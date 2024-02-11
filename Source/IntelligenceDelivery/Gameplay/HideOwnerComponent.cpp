// Scientific Ways

#include "Gameplay/HideOwnerComponent.h"

UHideOwnerComponent::UHideOwnerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
}

//~ Begin HiddenInGame
void UHideOwnerComponent::AddHiddenInGameSource_Local(const FName& InSource)
{
	HiddenInGameSourceArray.Add(InSource);
	UpdateHiddenInGame_Local();
}

void UHideOwnerComponent::RemoveHiddenInGameSource_Local(const FName& InSource)
{
	HiddenInGameSourceArray.Remove(InSource);
	UpdateHiddenInGame_Local();
}

void UHideOwnerComponent::UpdateHiddenInGame_Local()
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
