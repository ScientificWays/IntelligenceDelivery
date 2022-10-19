#pragma once

#include "RedaktorModule.h"

#if WITH_GAMEPLAY_DEBUGGER

#include "GameplayDebuggerCategory.h"

class FGameplayDebuggerCategory_Delivery : public FGameplayDebuggerCategory
{
public:

	FGameplayDebuggerCategory_Delivery();

	static TSharedRef<FGameplayDebuggerCategory> MakeInstance();

protected:
	virtual void CollectData(APlayerController* InPlayerController, AActor* InDebugActor) override; // FGameplayDebuggerCategory
	virtual void DrawData(APlayerController* InPlayerController, class FGameplayDebuggerCanvasContext& InOutCanvasContext) override; // FGameplayDebuggerCategory

	float LocalMoodValue;
	int32 CurrentInterceptorNum;
	int32 RegisteredNPCNum;
	float CurrentPathPercentage;
	float CurrentLoudnessValue;
	int32 NPCSpawnedRecently;
	int32 NPCDiedRecently;
	float NPCCounterResetTimeLeft;
};

#endif
