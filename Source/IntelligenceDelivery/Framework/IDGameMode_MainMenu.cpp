// Scientific Ways

#include "Framework/IDGameMode_MainMenu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameState_MainMenu.h"
#include "Framework/IDGameModeLobbyProxy.h"
#include "Framework/IDPlayerController_MainMenu.h"

#include "Mapping/MapPointSpawn.h"

#include "Assets/Addons/MapDataAsset.h"
#include "Assets/Addons/GameModeDataAsset.h"

AIDGameMode_MainMenu::AIDGameMode_MainMenu()
{
	bStartPlayersAsSpectators = false;

	GameStateClass = AIDGameState_MainMenu::StaticClass();
	PlayerControllerClass = AIDPlayerController_MainMenu::StaticClass();
	ReplaySpectatorPlayerControllerClass = AIDPlayerController_MainMenu::StaticClass();
}

//~ Begin Initialize
void AIDGameMode_MainMenu::InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) // AGameModeBase
{
	Super::InitGame(InMapName, InOptions, InOutErrorMessage);
	bForceOpenLobbyWidget = UGameplayStatics::HasOption(InOptions, TEXT("bLobby"));
}

void AIDGameMode_MainMenu::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	IDGameState_MainMenu = Cast<AIDGameState_MainMenu>(GameState);
	check(IDGameState_MainMenu);
}

AActor* AIDGameMode_MainMenu::ChoosePlayerStart_Implementation(AController* InController) // AGameModeBase
{
	TArray<AMapPointSpawn*> MapPointSpawnArray;

	for (TActorIterator<AMapPointSpawn> SamplePointSpawn(GetWorld()); SamplePointSpawn; ++SamplePointSpawn)
	{
		if (SamplePointSpawn->IsEnabled())
		{
			MapPointSpawnArray.Add(*SamplePointSpawn);
		}
	}
	if (MapPointSpawnArray.Num() > 0)
	{
		return TArray_Random(MapPointSpawnArray);
	}
	return Super::ChoosePlayerStart_Implementation(InController);
}
//~ End Initialize

//~ Begin Lobby
void AIDGameMode_MainMenu::UpdateLobbyProxyActorSaveGameData(AIDGameModeLobbyProxy* InLobbyProxyActor)
{
	if (InLobbyProxyActor)
	{
		InLobbyProxyActor->K2_HandleServerSaveGameSlotChanged(CurrentSaveGameSlot, CurrentSaveGameUserIndex, CurrentSaveGameObject);
	}
}
//~ End Lobby

//~ Begin SaveGame
void AIDGameMode_MainMenu::HandleSaveGameSlotChanged(const FString& InSaveGameSlot, const int32 InUserIndex, USaveGame* InSaveGameObject)
{
	Super::HandleSaveGameSlotChanged(InSaveGameSlot, InUserIndex, InSaveGameObject);
	UpdateLobbyProxyActorSaveGameData(IDGameState_MainMenu->GetLobbyProxyActor());
}
//~ End SaveGame
