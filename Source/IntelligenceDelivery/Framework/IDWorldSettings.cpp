// Scientific Ways

#include "Framework/IDWorldSettings.h"

#include "Framework/IDGameState_Base.h"

#include "Assets/Addons/MapDataAsset.h"

AIDWorldSettings::AIDWorldSettings()
{
	
}

//~ Begin Initialize
void AIDWorldSettings::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
//~ Begin DataAssets
	DOREPLIFETIME(ThisClass, MapDataAsset);
//~ End DataAssets
}

void AIDWorldSettings::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	if (HasAuthority())
	{
		AIDGameState_Base* IDGameState_Base = GetWorld()->GetGameState<AIDGameState_Base>();
		check(IDGameState_Base);

		const FIDGameSettings GameSettings = IDGameState_Base->GetGameSettings();
		if (GameSettings.MapDataAsset)
		{
			MapDataAsset = GameSettings.MapDataAsset;
		}
		else if (MapDataAsset)
		{
			IDGameState_Base->TrySetMapDataAsset(MapDataAsset);
		}
	}
}
//~ End Initialize
