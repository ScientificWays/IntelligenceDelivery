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

	UFUNCTION(Exec, BlueprintCallable, Category = "Game")
	virtual void Give(FString InItemNameString);

	UFUNCTION(Exec, BlueprintCallable, Category = "Game")
	virtual void Spawn(FString InTypeString, FString InNameString, FString InTeamString);
	
	UFUNCTION(Exec, BlueprintCallable, Category = "Game")
	virtual void RespawnAsClass(FString InClassString);
	
	UFUNCTION(Exec, BlueprintCallable, Category = "Game")
	virtual void RespawnTeam(FString InTeamString);
	
	UFUNCTION(Exec, BlueprintCallable, Category = "Game")
	virtual void UnGhostAllPlayerCharacters();

	UFUNCTION(Exec, BlueprintCallable, Category = "Game")
	virtual void SpawnNPCSquad(FString InTypeString, FString InSizeString, FString InSpawnPointTagString, FString InMaxSpawnPointsString);
	
	UFUNCTION(Exec, BlueprintCallable, Category = "Game")
	virtual void DebugTeleport(FString InLabelString, FString InOptionsString);
//~ End Game
};
