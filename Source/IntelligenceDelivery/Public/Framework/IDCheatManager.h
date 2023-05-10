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
	virtual void Give(FString InItemNameString);

	UFUNCTION(Exec, Category = "Game", BlueprintCallable)
	virtual void Spawn(FString InTypeString, FString InNameString, FString InTeamString);
	
	UFUNCTION(Exec, Category = "Game", BlueprintCallable)
	virtual void RespawnAsClass(FString InClassString);
	
	UFUNCTION(Exec, Category = "Game", BlueprintCallable)
	virtual void RespawnTeam(FString InTeamString);
	
	UFUNCTION(Exec, Category = "Game", BlueprintCallable)
	virtual void UnGhostAllPlayerCharacters();

	UFUNCTION(Exec, Category = "Game", BlueprintCallable)
	virtual void SpawnNPCSquad(FString InTypeString, FString InSizeString, FString InSpawnPointTagString, FString InMaxSpawnPointsString);
	
	UFUNCTION(Exec, Category = "Game", BlueprintCallable)
	virtual void DebugTeleport(FString InLabelString, FString InOptionsString);
//~ End Game
};
