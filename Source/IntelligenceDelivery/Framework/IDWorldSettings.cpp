// Scientific Ways

#include "Framework/IDWorldSettings.h"

#include "Framework/IDGameInstance.h"

#include "Assets/MapDataAsset.h"

AIDWorldSettings::AIDWorldSettings()
{
	
}

//~ Begin Initialize
void AIDWorldSettings::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin DataAssets
	DOREPLIFETIME(AIDWorldSettings, MapDataAsset);
//~ End DataAssets
}

void AIDWorldSettings::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	UIDGameInstance* IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	if (IDGameInstance->TransientGameSettings.MapDataAsset)
	{
		MapDataAsset = IDGameInstance->TransientGameSettings.MapDataAsset;
	}
}
//~ End Initialize
