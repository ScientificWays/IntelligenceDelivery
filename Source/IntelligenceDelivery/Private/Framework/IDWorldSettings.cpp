// Scientific Ways

#include "Framework/IDWorldSettings.h"

#include "Assets/MapDataAsset.h"
#include "Assets/IDAssetManager.h"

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
	UIDAssetManager& IDAssetManager = UIDAssetManager::Get();

	if (IDAssetManager.RelevantLobbySettings.MapDataAsset)
	{
		MapDataAsset = IDAssetManager.RelevantLobbySettings.MapDataAsset;
	}
}
//~ End Initialize
