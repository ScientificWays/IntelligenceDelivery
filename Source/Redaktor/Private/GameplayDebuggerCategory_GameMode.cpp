// Scientific Ways

#include "GameplayDebuggerCategory_GameMode.h"

#if WITH_GAMEPLAY_DEBUGGER

#include "Framework/IDGameMode.h"

#include "DebugRenderSceneProxy.h"

FGameplayDebuggerCategory_GameMode::FGameplayDebuggerCategory_GameMode()
{
	bShowOnlyWithDebugActor = false;

	CollectDataInterval = 0.5f;
}

TSharedRef<FGameplayDebuggerCategory> FGameplayDebuggerCategory_GameMode::MakeInstance()
{
	return MakeShareable(new FGameplayDebuggerCategory_GameMode());
}

void FGameplayDebuggerCategory_GameMode::CollectData(APlayerController* InPlayerController, AActor* InDebugActor) // FGameplayDebuggerCategory
{
	UWorld* World = InPlayerController->GetWorld();
	if (World == nullptr)
	{
		return;
	}
	AIDGameMode* IDGameMode = World->GetAuthGameMode<AIDGameMode>();
	if (IDGameMode == nullptr)
	{
		return;
	}
	DebugDataArray.Empty();
	IDGameMode->BP_CollectDataForGameplayDebugger(InPlayerController, InDebugActor, DebugDataArray);
}

void FGameplayDebuggerCategory_GameMode::DrawData(APlayerController* OwnerPC, FGameplayDebuggerCanvasContext& InOutCanvasContext) // FGameplayDebuggerCategory
{
	for (const FGameModeGameplayDebugData& SampleData : DebugDataArray)
	{
		InOutCanvasContext.Print(SampleData.TextColor.ToFColorSRGB(), SampleData.Text);
	}
}

#endif // WITH_GAMEPLAY_DEBUGGER
