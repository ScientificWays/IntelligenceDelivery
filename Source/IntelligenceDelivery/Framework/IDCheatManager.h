// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GameFramework/CheatManager.h"

#include "IDCheatManager.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCheatManager : public UCheatManager
{
	GENERATED_BODY()

//~ Begin Game
public:

	UFUNCTION(Exec, Category = "Game", BlueprintCallable)
	virtual void DebugTeleport(FString InLabelString, FString InOptionsString);
//~ End Game
};
