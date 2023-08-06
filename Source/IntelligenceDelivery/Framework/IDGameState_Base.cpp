// Scientific Ways

#include "Framework/IDGameState_Base.h"

#include "Framework/IDPlayerState.h"

#include "Widgets/IDWidgetSubsystem.h"

AIDGameState_Base::AIDGameState_Base()
{
	ChatMessageLengthLimit = 100;
}

//~ Begin Initialize
void AIDGameState_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);


}

void AIDGameState_Base::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	
}

void AIDGameState_Base::BeginPlay() // AActor
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Players
void AIDGameState_Base::AddPlayerState(APlayerState* InPlayerState)
{
	Super::AddPlayerState(InPlayerState);

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerStateArrayChanged.Broadcast();
	}
}

void AIDGameState_Base::RemovePlayerState(APlayerState* InPlayerState)
{
	Super::RemovePlayerState(InPlayerState);

	if (UIDWidgetSubsystem* IDWidgetSubsystem = UIDWidgetSubsystem::Get(this))
	{
		IDWidgetSubsystem->OnPlayerStateArrayChanged.Broadcast();
	}
}
//~ End Players

//~ Begin Chat
FString AIDGameState_Base::K2_ModifyChatMessage_Implementation(AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly) const
{
	FString OutString = InMessageString.TrimStartAndEnd();
	if (OutString.Len() > ChatMessageLengthLimit)
	{
		OutString.LeftInline(ChatMessageLengthLimit);
	}
	return OutString;
}

void AIDGameState_Base::NetMulticast_OnSendChatMessage_Implementation(AIDPlayerState* InSenderPlayerState, const FString& InMessageString, const bool bTeamOnly)
{
	OnSendChatMessageDelegate.Broadcast(InSenderPlayerState, InMessageString, bTeamOnly);
}
//~ End Chat
