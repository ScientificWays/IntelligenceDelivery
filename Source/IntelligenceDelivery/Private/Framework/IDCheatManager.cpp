// Scientific Ways

#include "Framework/IDCheatManager.h"

//#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayableCharacter.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/Characters/NonPlayableCharacter.h"
//#include "Gameplay/Characters/InterceptorCharacter.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"

#include "Mapping/DebugPointTeleport.h"
#include "Mapping/MappingFunctionLibrary.h"

void UIDCheatManager::DebugTeleport(FString InLabelString, FString InOptionsString)
{
	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		const FName& TeleportLabel = FName(InLabelString);

		const FName& TeleportOptions = FName(InOptionsString);

		ADebugPointTeleport* TargetTeleport = nullptr;

		TArray<ACharacter*> TargetCharacterArray;

		for (TActorIterator<ADebugPointTeleport> SampleTeleport(GetWorld()); SampleTeleport; ++SampleTeleport)
		{
			if (SampleTeleport->GetTeleportDebugLabel() == TeleportLabel)
			{
				TargetTeleport = *SampleTeleport;

				break;
			}
		}
		if (TargetTeleport == nullptr)
		{
			return;
		}
		if (TeleportOptions == TEXT("All"))
		{
			for (TActorIterator<ACharacter> SampleCharacter(GetWorld()); SampleCharacter; ++SampleCharacter)
			{
				TargetCharacterArray.Add(*SampleCharacter);
			}
		}
		else
		{
			if (APlayerController* PlayerController = GetOuterAPlayerController())
			{
				if (ACharacter* TargetCharacter = PlayerController->GetPawn<ACharacter>())
				{
					TargetCharacterArray.Add(TargetCharacter);
				}
			}
		}
		for (ACharacter* TargetCharacter : TargetCharacterArray)
		{
			UMappingFunctionLibrary::TeleportCharacterToPointActor(TargetCharacter, TargetTeleport);
		}
	}
}
