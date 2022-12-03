// Scientific Ways

#include "Framework/IDGameMode_Menu.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameState_Menu.h"
#include "Framework/IDPlayerController_Menu.h"

#include "Assets/MapDataAsset.h"
#include "Assets/GameModeDataAsset.h"

AIDGameMode_Menu::AIDGameMode_Menu()
{

}

//~ Begin Initialize
void AIDGameMode_Menu::InitGame(const FString& InMapName, const FString& InOptions, FString& InOutErrorMessage) // AGameModeBase
{
	Super::InitGame(InMapName, InOptions, InOutErrorMessage);

	
}

void AIDGameMode_Menu::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	IDGameState_Menu = Cast<AIDGameState_Menu>(GameState);

	check(IDGameState_Menu);

	if (IsNetMode(ENetMode::NM_ListenServer))
	{
		IDGameState_Menu->OpenLobby(ELobbyType::MultiplayerNew);
	}
	else if (IsNetMode(ENetMode::NM_Standalone))
	{
		if (UGameplayStatics::HasOption(OptionsString, TEXT("single")))
		{
			IDGameState_Menu->OpenLobby(ELobbyType::SingleplayerNew);
		}
		else if (UGameplayStatics::HasOption(OptionsString, TEXT("find")))
		{
			IDGameState_Menu->OpenLobby(ELobbyType::MultiplayerFind);
		}
	}
}

void AIDGameMode_Menu::PostLogin(APlayerController* InPlayerController) // AGameModeBase
{
	Super::PostLogin(InPlayerController);


}
//~ End Initialize

//~ Begin Spawning
void AIDGameMode_Menu::HandleStartingNewPlayer_Implementation(APlayerController* InPlayerController) // AGameModeBase
{
	//AIDPlayerState* IDPlayerState = InPlayerController->GetPlayerState<AIDPlayerState>();

	//IDPlayerState->SetTeamIdentity(FDefaultTeamIdentity::None);

	HandlePlayerJoinLobby(Cast<AIDPlayerController_Menu>(InPlayerController));
}
//~ End Spawning

//~ Begin Lobby
void AIDGameMode_Menu::HandlePlayerJoinLobby(AIDPlayerController_Menu* InPlayerController)
{
	check(InPlayerController);

	const TArray<FLobbyTeamSlotData>& SlotDataArray = IDGameState_Menu->GetLobbyTeamSlotDataArray();

	for (const FLobbyTeamSlotData& SampleSlotData : SlotDataArray)
	{
		int32 NewSlotIndex = IDGameState_Menu->GetLobbyTeamFreeUniqueSlotIndex(SampleSlotData.TeamName);
		
		if (NewSlotIndex != INDEX_NONE)
		{
			const bool bSuccess = InPlayerController->TryJoinTeam({ SampleSlotData.TeamName, NewSlotIndex });

			check(bSuccess);

			break;
		}
		NewSlotIndex = IDGameState_Menu->GetLobbyTeamFreeCommonSlotIndex(SampleSlotData.TeamName);

		if (NewSlotIndex != INDEX_NONE)
		{
			const bool bSuccess = InPlayerController->TryJoinTeam({ SampleSlotData.TeamName, INDEX_NONE });

			check(bSuccess);

			break;
		}
	}
}

void AIDGameMode_Menu::OnPlayerJoinTeam(AIDPlayerState* InIDPlayerState, const FTeamIdentity& InTeamIdentity)
{
	check(InIDPlayerState && InIDPlayerState->GetTeamIdentity() == FDefaultTeamIdentity::None && IDGameState_Menu->IsTeamJoinable(InTeamIdentity));

	FLobbyTeamSlotData& TeamSlotData = IDGameState_Menu->GetLobbyTeamSlotDataEditable(InTeamIdentity.TeamName);

	FLobbySlot& LobbySlotRef = InTeamIdentity.UniqueSlotIndex == INDEX_NONE ? IDGameState_Menu->GetLobbyTeamFreeCommonSlotEditable(InTeamIdentity.TeamName) : TeamSlotData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];

	check(LobbySlotRef.IDPlayerState == nullptr);

	LobbySlotRef.IDPlayerState = InIDPlayerState;

	InIDPlayerState->SetTeamIdentity(InTeamIdentity);

	//InIDPlayerState->SetRejoinTeam(true);

	IDGameState_Menu->OnLobbyTeamSlotDataArrayChanged.Broadcast();
}

void AIDGameMode_Menu::OnPlayerLeaveTeam(AIDPlayerState* InIDPlayerState, const FTeamIdentity& InTeamIdentity)
{
	check(InIDPlayerState && InIDPlayerState->GetTeamIdentity() == InTeamIdentity);

	if (InTeamIdentity == FDefaultTeamIdentity::None)
	{
		return;
	}
	FLobbyTeamSlotData& TeamSlotData = IDGameState_Menu->GetLobbyTeamSlotDataEditable(InTeamIdentity.TeamName);

	FLobbySlot& LobbySlotRef = InTeamIdentity.UniqueSlotIndex == INDEX_NONE ? IDGameState_Menu->GetLobbyPlayerCommonSlotEditable(InIDPlayerState) : TeamSlotData.UniqueSlotArray[InTeamIdentity.UniqueSlotIndex];

	check(InIDPlayerState == LobbySlotRef.IDPlayerState);

	LobbySlotRef.IDPlayerState = nullptr;

	InIDPlayerState->SetTeamIdentity(FDefaultTeamIdentity::None);

	//InIDPlayerState->SetRejoinTeam(false);

	IDGameState_Menu->OnLobbyTeamSlotDataArrayChanged.Broadcast();
}
//~ End Lobby
