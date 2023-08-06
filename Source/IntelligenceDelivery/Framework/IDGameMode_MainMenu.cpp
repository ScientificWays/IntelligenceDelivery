// Scientific Ways

#include "Framework/IDGameMode_MainMenu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/IDGameState_MainMenu.h"
#include "Framework/IDPlayerController_MainMenu.h"

#include "Mapping/MapPointSpawn.h"

#include "Assets/MapDataAsset.h"
#include "Assets/GameModeDataAsset.h"

AIDGameMode_MainMenu::AIDGameMode_MainMenu()
{
	bUseSeamlessTravel = true;
	bStartPlayersAsSpectators = true;
}

//~ Begin Initialize
void AIDGameMode_MainMenu::InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) // AGameModeBase
{
	Super::InitGame(InMapName, InOptions, InOutErrorMessage);

	
}

void AIDGameMode_MainMenu::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	IDGameInstance = GetGameInstance<UIDGameInstance>();
	check(IDGameInstance);

	IDGameState_MainMenu = Cast<AIDGameState_MainMenu>(GameState);
	check(IDGameState_MainMenu);
}

void AIDGameMode_MainMenu::PostLogin(APlayerController* InPlayerController) // AGameModeBase
{
	Super::PostLogin(InPlayerController);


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

//~ Begin Travel
void AIDGameMode_MainMenu::ProcessServerTravel(const FString& InURL, bool bAbsolute) // AGameModeBase
{
	Super::ProcessServerTravel(InURL, bAbsolute);


}
//~ End Travel

//~ Begin Spawning
void AIDGameMode_MainMenu::HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) // AGameModeBase
{
	HandlePlayerJoinLobby(Cast<AIDPlayerController_MainMenu>(InPlayerController));
}
//~ End Spawning

//~ Begin Lobby
void AIDGameMode_MainMenu::HandlePlayerJoinLobby(AIDPlayerController_MainMenu* InPlayerController)
{
	check(InPlayerController);
	const TArray<FLobbyTeamSlotData>& SlotDataArray = IDGameState_MainMenu->GetLobbyTeamSlotDataArray();

	for (const FLobbyTeamSlotData& SampleSlotData : SlotDataArray)
	{
		FTeamIdentity NewTeamIdentity = { SampleSlotData.TeamName, IDGameState_MainMenu->GetLobbyTeamFreeUniqueSlotIndex(SampleSlotData.TeamName) };
		
		if (NewTeamIdentity.UniqueSlotIndex != INDEX_NONE)
		{
			if (!InPlayerController->TryJoinTeam_Request(NewTeamIdentity))
			{
				checkf(false, TEXT("AIDGameMode_MainMenu::HandlePlayerJoinLobby() failed to join provided team!"));
			}
			break;
		}
		if (IDGameState_MainMenu->TeamHasFreeCommonSlotIndex(NewTeamIdentity.TeamName))
		{
			if (!InPlayerController->TryJoinTeam_Request(NewTeamIdentity))
			{
				checkf(false, TEXT("AIDGameMode_MainMenu::HandlePlayerJoinLobby() failed to join provided team!"));
			}
			break;
		}
	}
}

void AIDGameMode_MainMenu::OnPlayerJoinTeam(AIDPlayerState* InIDPlayerState, const FTeamIdentity& InTeamIdentity)
{
	check(InIDPlayerState && InIDPlayerState->GetTeamIdentity() == FDefaultTeamIdentity::None && IDGameState_MainMenu->IsTeamJoinable(InTeamIdentity));

	FLobbyTeamSlotData& TeamSlotData = IDGameState_MainMenu->GetLobbyTeamSlotDataEditable(InTeamIdentity.TeamName);
	FLobbySlot& LobbySlotRef = InTeamIdentity.UniqueSlotIndex == INDEX_NONE ? IDGameState_MainMenu->GetLobbyTeamFreeCommonSlotEditable(InTeamIdentity.TeamName) : TeamSlotData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];
	
	check(LobbySlotRef.IDPlayerState == nullptr);
	LobbySlotRef.IDPlayerState = InIDPlayerState;

	InIDPlayerState->SetTeamIdentity(InTeamIdentity);
	IDGameState_MainMenu->OnLobbyTeamSlotDataArrayChanged.Broadcast();
}

void AIDGameMode_MainMenu::OnPlayerLeaveTeam(AIDPlayerState* InIDPlayerState, const FTeamIdentity& InTeamIdentity)
{
	check(InIDPlayerState && InIDPlayerState->GetTeamIdentity() == InTeamIdentity);

	if (InTeamIdentity == FDefaultTeamIdentity::None)
	{
		return;
	}
	if (IDGameState_MainMenu->HasLobbyTeamSlotData(InTeamIdentity.TeamName))
	{
		FLobbyTeamSlotData& TeamSlotData = IDGameState_MainMenu->GetLobbyTeamSlotDataEditable(InTeamIdentity.TeamName);

		FLobbySlot& LobbySlotRef = InTeamIdentity.UniqueSlotIndex == INDEX_NONE ? IDGameState_MainMenu->GetLobbyPlayerCommonSlotEditable(InIDPlayerState) : TeamSlotData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];
		check(InIDPlayerState == LobbySlotRef.IDPlayerState);
		LobbySlotRef.IDPlayerState = nullptr;
	}
	InIDPlayerState->SetTeamIdentity(FDefaultTeamIdentity::None);
	IDGameState_MainMenu->OnLobbyTeamSlotDataArrayChanged.Broadcast();
}
//~ End Lobby

//~ Begin ClassSelect
void AIDGameMode_MainMenu::SetUniqueSlotSelectedClass(const FTeamIdentity& InTeamIdentity, int32 InClassArrayIndex)
{
	check(IDGameState_MainMenu->CanSelectUniqueSlotClass(InTeamIdentity, InClassArrayIndex));

	FLobbyTeamSlotData& TeamSlotData = IDGameState_MainMenu->GetLobbyTeamSlotDataEditable(InTeamIdentity.TeamName);

	check(TeamSlotData.UniqueSlotArray.IsValidIndex(InTeamIdentity.UniqueSlotIndex));
	FLobbySlot_Unique& PlayerUniqueSlot = TeamSlotData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];

	TSubclassOf<APlayerCharacter> NewSelectedClass = IDGameState_MainMenu->GetTeamUniqueSlotClassByArrayIndex(InTeamIdentity.TeamName, InClassArrayIndex);
	PlayerUniqueSlot.PlayerCharacterClass = NewSelectedClass;

	IDGameState_MainMenu->OnLobbyTeamSlotDataArrayChanged.Broadcast();
}
//~ End ClassSelect
