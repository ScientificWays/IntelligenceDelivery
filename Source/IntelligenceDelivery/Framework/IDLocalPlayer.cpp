// Scientific Ways

#include "Framework/IDLocalPlayer.h"

#include "Framework/IDGameState.h"
#include "Framework/IDGameInstance.h"
#include "Framework/Types_Framework.h"
#include "Framework/IDPlayerController.h"

#include "Widgets/IDWidget_HUD.h"
#include "Widgets/IDWidget_Game.h"
#include "Widgets/IDWidget_Menu.h"
#include "Widgets/IDWidget_Lobby.h"
#include "Widgets/IDWidget_Travel.h"

#include "Input/IDInputUserSettings.h"

UIDLocalPlayer::UIDLocalPlayer()
{
//~ Begin Input
	//InputSettingsSaveSlotName = TEXT("InputSettings");
//~ End Input
}

//~ Begin Initialize
void UIDLocalPlayer::PlayerAdded(UGameViewportClient* InViewportClient, int32 InControllerID) // Initialize
{
	Super::PlayerAdded(InViewportClient, InControllerID);
	PostPlayerAdded();
}

void UIDLocalPlayer::PlayerAdded(UGameViewportClient* InViewportClient, FPlatformUserId InUserId) // Initialize
{
	Super::PlayerAdded(InViewportClient, InUserId);
	PostPlayerAdded();
}

void UIDLocalPlayer::PostPlayerAdded()
{
	IDGameInstance = Cast<UIDGameInstance>(GetGameInstance());
	check(IDGameInstance);


}

bool UIDLocalPlayer::SpawnPlayActor(const FString& InURL, FString& OutError, UWorld* InWorld) // Initialize
{
	if (!Super::SpawnPlayActor(InURL, OutError, InWorld))
	{
		return false;
	}
	return true;
}
//~ End Initialize

//~ Begin Widgets
bool UIDLocalPlayer::IsGameWidgetSetActive() const
{
	return bGameWidgetSetActive;
}

void UIDLocalPlayer::UpdateWidgetSet(const bool bGameSet)
{
	bGameWidgetSetActive = bGameSet;

	CreateMenuWidget();

	if (bGameSet)
	{
		RemoveLobbyWidget();

		CreateGameWidget();
		CreateHUDWidget();

		PostCreateGameWidgets.Broadcast();
	}
	else
	{
		RemoveHUDWidget();
		RemoveGameWidget();

		CreateLobbyWidget();

		PostCreateMainMenuWidgets.Broadcast();
	}
}

void UIDLocalPlayer::CreateMenuWidget()
{
	RemoveMenuWidget();

	if (MenuWidgetClass)
	{
		MenuWidget = CreateWidgetObject<UIDWidget_Menu>(MenuWidgetClass);
		check(MenuWidget);

		MenuWidget->AddToViewport(ZOrder_Menu);
	}
}

void UIDLocalPlayer::RemoveMenuWidget()
{
	if (MenuWidget)
	{
		MenuWidget->RemoveFromParent();
	}
}

void UIDLocalPlayer::CreateLobbyWidget()
{
	RemoveLobbyWidget();

	if (LobbyWidgetClass)
	{
		LobbyWidget = CreateWidgetObject<UIDWidget_Lobby>(LobbyWidgetClass);
		check(LobbyWidget);

		LobbyWidget->AddToPlayerScreen(ZOrder_Lobby);
	}
}

void UIDLocalPlayer::RemoveLobbyWidget()
{
	if (LobbyWidget)
	{
		LobbyWidget->RemoveFromParent();
	}
}

void UIDLocalPlayer::CreateGameWidget()
{
	RemoveGameWidget();

	if (GameWidgetClass)
	{
		GameWidget = CreateWidgetObject<UIDWidget_Game>(GameWidgetClass);
		check(GameWidget);

		GameWidget->K2_SetExtraWidget(EExtraWidgetType::None);
		GameWidget->AddToPlayerScreen(ZOrder_Game);
	}
}

void UIDLocalPlayer::RemoveGameWidget()
{
	if (GameWidget)
	{
		GameWidget->RemoveFromParent();
	}
}

void UIDLocalPlayer::CreateHUDWidget()
{
	RemoveHUDWidget();

	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
	if (IDGameState == nullptr)
	{
		return;
	}
	AIDPlayerController* IDPlayerController = Cast<AIDPlayerController>(PlayerController);
	if (IDPlayerController == nullptr)
	{
		return;
	}
	if (TSubclassOf<UIDWidget_HUD> HUDWidgetClass = IDGameState->K2_GetHUDWidgetClassForPlayer(IDPlayerController))
	{
		HUDWidget = CreateWidgetObject<UIDWidget_HUD>(HUDWidgetClass);
		check(HUDWidget);

		IDPlayerController->TryUpdateHUDWidgetVisibility();
		HUDWidget->AddToPlayerScreen(ZOrder_HUD);
	}
}

void UIDLocalPlayer::RemoveHUDWidget()
{
	if (HUDWidget)
	{
		HUDWidget->RemoveFromParent();
		HUDWidget = nullptr;
	}
}

template<class T>
T* UIDLocalPlayer::CreateWidgetObject(const TSubclassOf<T>& InClass)
{
	T* NewWidget = NewObject<T>(GetWorld(), InClass, NAME_None, RF_Transactional);
	NewWidget->SetPlayerContext(FLocalPlayerContext(this, GetWorld()));
	NewWidget->Initialize();
	return NewWidget;
}
//~ End Widgets

//~ Begin Input
void UIDLocalPlayer::GetMappableInputMappings(TArray<FEnhancedActionKeyMapping>& OutMappings) const
{
	OutMappings.Empty();

	for (UInputMappingContext* SampleContext : MappableInputContextSet)
	{
		OutMappings.Append(SampleContext->GetMappings());
	}
}

FKey UIDLocalPlayer::GetPlayerMappedInputKey(const FName& InName, int32 InIndex) const
{
	check(InputSettings);

	if (const UEnhancedPlayerMappableKeyProfile* CurrentProfile = InputSettings->GetCurrentKeyProfile())
	{
		TArray<FKey> Keys;
		CurrentProfile->GetMappedKeysInRow(InName, Keys);

		return Keys[InIndex];
	}
	return FKey();
}

void UIDLocalPlayer::AddPlayerMappedInput(const FName& InName, const FKey& InKey)
{
	check(InputSettings);

	FMapPlayerKeyArgs Args;
	Args.MappingName = InName;
	Args.NewKey = InKey;

	FGameplayTagContainer FailureReason;
	InputSettings->MapPlayerKey(Args, FailureReason);
}

void UIDLocalPlayer::RemovePlayerMappedInput(const FName& InName)
{
	check(InputSettings);

	FMapPlayerKeyArgs Args;
	Args.MappingName = InName;

	FGameplayTagContainer FailureReason;
	InputSettings->UnMapPlayerKey(Args, FailureReason);
}

void UIDLocalPlayer::RemoveAllInputSettings()
{
	check(InputSettings);

	FGameplayTagContainer FailureReason;
	InputSettings->ResetKeyProfileToDefault(InputSettings->GetCurrentKeyProfileIdentifier(), FailureReason);
}

void UIDLocalPlayer::LoadInputSettings()
{
	InputSettings = Cast<UIDInputUserSettings>(UIDInputUserSettings::LoadOrCreateSettings(this));
}

void UIDLocalPlayer::SaveInputSettings()
{
	check(InputSettings);

	InputSettings->SaveSettings();
}

void UIDLocalPlayer::ApplyInputSettings()
{
	InputSettings->ApplySettings();
}
//~ End Input
