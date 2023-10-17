#pragma once

#include "RedaktorModule.h"

#if WITH_GAMEPLAY_DEBUGGER

#include "Gameplay/Types_Gameplay.h"

#include "GameplayDebuggerCategory.h"

class FGameplayDebuggerCategory_GameMode : public FGameplayDebuggerCategory
{
public:

	FGameplayDebuggerCategory_GameMode();

	static TSharedRef<FGameplayDebuggerCategory> MakeInstance();

//~ Begin Debug
protected:
	virtual void CollectData(APlayerController* InPlayerController, AActor* InDebugActor) override; // FGameplayDebuggerCategory
	virtual void DrawData(APlayerController* InPlayerController, class FGameplayDebuggerCanvasContext& InOutCanvasContext) override; // FGameplayDebuggerCategory
//~ End Debug

//~ Begin Data
protected:
	TArray<FGameModeGameplayDebugData> DebugDataArray;
//~ End Data
};

#endif
