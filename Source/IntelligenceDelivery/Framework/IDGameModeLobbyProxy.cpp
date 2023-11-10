// Scientific Ways

#include "Framework/IDGameModeLobbyProxy.h"

#include "Framework/IDGameState_MainMenu.h"

AIDGameModeLobbyProxy::AIDGameModeLobbyProxy()
{
	bReplicates = true;
	SetReplicatingMovement(false);
}

//~ Begin Initialize
void AIDGameModeLobbyProxy::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	IDGameState_MainMenu = GetWorld()->GetGameState<AIDGameState_MainMenu>();
	ensure(IDGameState_MainMenu);
}

void AIDGameModeLobbyProxy::BeginPlay() // AActor
{
	Super::BeginPlay();
	IDGameState_MainMenu->SetLobbyProxyActor(this);
	IDGameState_MainMenu->OnLobbyProxyActorDataChanged.Broadcast();
}

void AIDGameModeLobbyProxy::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	IDGameState_MainMenu->SetLobbyProxyActor(nullptr);
	IDGameState_MainMenu->OnLobbyProxyActorDataChanged.Broadcast();
	Super::EndPlay(InReason);
}
//~ End Initialize
