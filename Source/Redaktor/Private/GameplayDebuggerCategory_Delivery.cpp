// Scientific Ways

#include "GameplayDebuggerCategory_Delivery.h"

#if WITH_GAMEPLAY_DEBUGGER

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/Characters/PlayableCharacter.h"

#include "DebugRenderSceneProxy.h"

FGameplayDebuggerCategory_Delivery::FGameplayDebuggerCategory_Delivery()
{
	bShowOnlyWithDebugActor = false;

	CollectDataInterval = 0.5f;
}

TSharedRef<FGameplayDebuggerCategory> FGameplayDebuggerCategory_Delivery::MakeInstance()
{
	return MakeShareable(new FGameplayDebuggerCategory_Delivery());
}

void FGameplayDebuggerCategory_Delivery::CollectData(APlayerController* InPlayerController, AActor* InDebugActor) // FGameplayDebuggerCategory
{
	if (InPlayerController == nullptr)
	{
		return;
	}
	UWorld* World = InPlayerController->GetWorld();

	if (World == nullptr)
	{
		return;
	}
	if (APlayableCharacter* LocalPlayerCharacter = InPlayerController->GetPawn<APlayableCharacter>())
	{
		LocalMoodValue = LocalPlayerCharacter->GetMoodValue();
		//LocalMoodValue = NPCCounterResetTimeLeft;
	}
	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();

	if (IDGameState == nullptr)
	{
		return;
	}
	TArray<APlayableCharacter*> InterceptorCharacterArray;

	IDGameState->GetTeamPlayerCharacterArray(FDefaultTeams::Interceptor, InterceptorCharacterArray);

	CurrentInterceptorNum = InterceptorCharacterArray.Num();

	AIDGameMode* IDGameMode = World->GetAuthGameMode<AIDGameMode>();

	if (IDGameMode == nullptr)
	{
		return;
	}
	RegisteredNPCNum = IDGameMode->GetRegisteredNPCNum();

	AAnalyst* Analyst = IDGameMode->GetAnalyst();

	if (Analyst == nullptr)
	{
		return;
	}
	CurrentPathPercentage = Analyst->GetCurrentPathPercentage();
	CurrentLoudnessValue = Analyst->GetCurrentLoudnessValue();
	NPCSpawnedRecently = Analyst->GetNPCSpawnedRecently();
	NPCDiedRecently = Analyst->GetNPCDiedRecently();
	NPCCounterResetTimeLeft = Analyst->GetNPCCounterResetTimeLeft();
}

void FGameplayDebuggerCategory_Delivery::DrawData(APlayerController* OwnerPC, FGameplayDebuggerCanvasContext& InOutCanvasContext) // FGameplayDebuggerCategory
{
	InOutCanvasContext.Printf(TEXT("{cyan}Local mood value: %s"), *FString::SanitizeFloat(LocalMoodValue));
	InOutCanvasContext.Printf(TEXT("{cyan}=========================="));
	InOutCanvasContext.Printf(TEXT("{cyan}Current interceptor num: %i"), CurrentInterceptorNum);
	InOutCanvasContext.Printf(TEXT("{cyan}=========================="));
	InOutCanvasContext.Printf(TEXT("{cyan}Current path percentage: %s"), *FString::SanitizeFloat(CurrentPathPercentage));
	InOutCanvasContext.Printf(TEXT("{cyan}=========================="));
	InOutCanvasContext.Printf(TEXT("{cyan}Current loudness value: %s"), *FString::SanitizeFloat(CurrentLoudnessValue));
	InOutCanvasContext.Printf(TEXT("{cyan}=========================="));
	InOutCanvasContext.Printf(TEXT("{cyan}Registered NPC num: %i"), RegisteredNPCNum);
	InOutCanvasContext.Printf(TEXT("{cyan}NPC spawned recently: %i"), NPCSpawnedRecently);
	InOutCanvasContext.Printf(TEXT("{cyan}NPC died recently: %i"), NPCDiedRecently);
	InOutCanvasContext.Printf(TEXT("{cyan}NPC reset time left: %s"), *FString::SanitizeFloat(NPCCounterResetTimeLeft));
}

#endif
