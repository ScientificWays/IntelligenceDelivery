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

void UIDCheatManager::Give(FString InItemNameString)
{
	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		if (const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable)
		{
			const FName& ItemName = FName(InItemNameString);

			const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(ItemName, FString());

			if (ItemData)
			{
				if (APlayableCharacter* PlayableCharacter = GetOuterAPlayerController()->GetPawn<APlayableCharacter>())
				{
					if (UIDASC_Character* CharacterASC = PlayableCharacter->GetCharacterASC())
					{
						CharacterASC->TryGiveItem({ItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, ItemName)});
					}
				}
			}
		}
	}
}

void UIDCheatManager::Spawn(FString InTypeString, FString InNameString, FString InTeamString)
{
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
		{
			const FName& CharacterType = FName(InTypeString);

			const FName& CharacterName = FName(InNameString);

			const FName& CharacterTeam = FName(InTeamString);

			FVector SpawnLocation = FVector::ZeroVector;

			if (APlayerController* PlayerController = GetOuterAPlayerController())
			{
				FHitResult TraceHitResult;

				APawn* PlayerPawn = PlayerController->GetPawn();

				ensure(PlayerPawn);

				if (PlayerPawn == nullptr)
				{
					return;
				}
				FVector TraceStart, TraceEnd;

				FRotator PawnRotation;

				PlayerPawn->GetActorEyesViewPoint(TraceStart, PawnRotation);

				TraceEnd = TraceStart + (PawnRotation.Vector() * 9999.0f);

				TArray<AActor*> TraceFilter = { PlayerPawn };

				EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::ForDuration;

				if (UKismetSystemLibrary::CapsuleTraceSingle(this, TraceStart, TraceEnd, 34.0f, 90.0f, ETraceTypeQuery::TraceTypeQuery1, false, TraceFilter, DrawDebugTraceType, TraceHitResult, true, FLinearColor::Blue, FLinearColor::Red, 10.0f))
				{
					SpawnLocation = TraceHitResult.Location;
				}
				else
				{
					return;
				}
			}
			if (CharacterType == TEXT("Player")
				|| CharacterType == TEXT("PC")
				|| CharacterType == TEXT("Playable")
				|| CharacterType == TEXT("PlayableCharacter")
				|| CharacterType == TEXT("Agent")
				|| CharacterType == TEXT("Interceptor"))
			{
				if (const UDataTable* DataTable = IDGameState->GetClassData().CharacterClassDataTable)
				{
					const FCharacterClassData* ClassData = DataTable->FindRow<FCharacterClassData>(CharacterName, FString());

					APlayableCharacter* SpawnedCharacter = IDGameMode->SpawnNewPlayerCharacter(ClassData->PlayerCharacterClass, CharacterTeam.IsNone() ? FDefaultTeams::None : CharacterTeam, FString(), true, SpawnLocation, FRotator::ZeroRotator);

					if (SpawnedCharacter->IsInGhostMode())
					{
						SpawnedCharacter->SetGhostMode(false);
					}
				}
			}
			else if (CharacterType == TEXT("NPC")
				|| CharacterType == TEXT("NonPlayable")
				|| CharacterType == TEXT("NonPlayableCharacter"))
			{
				if (const UDataTable* NPCTypeDataTable = IDGameState->GetClassData().NPCTypeDataTable)
				{
					const FNPCTypeData* NPCData = NPCTypeDataTable->FindRow<FNPCTypeData>(CharacterName, FString());

					if (NPCData)
					{
						IDGameMode->SpawnNPC(CharacterName, SpawnLocation, FRotator::ZeroRotator);
					}
				}
			}
		}
	}
}

void UIDCheatManager::RespawnAsClass(FString InClassString)
{
	if (AIDPlayerController* PlayerController = Cast<AIDPlayerController>(GetOuterAPlayerController()))
	{
		const FName& ClassName = FName(InClassString);

		PlayerController->TryRespawnAsClass(ClassName);
	}
}

void UIDCheatManager::RespawnTeam(FString InTeamString)
{
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		const FName& TeamName = FName(InTeamString);

		IDGameMode->RespawnTeamPlayerCharacters(TeamName);
	}
}

void UIDCheatManager::UnGhostAllPlayerCharacters()
{
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		IDGameMode->UnGhostAllPlayerCharacters(false);
	}
}

void UIDCheatManager::SpawnNPCSquad(FString InTypeString, FString InSizeString, FString InSpawnPointTagString, FString InMaxSpawnPointsString)
{
	if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
	{
		const FName& SquadNPCType = FName(InTypeString);

		const int32 SquadSize = FCString::Atoi(*InSizeString);

		const FName& SpawnPointTag = FName(InSpawnPointTagString);

		const int32 MaxSpawnPoints = FCString::Atoi(*InMaxSpawnPointsString);

		IDGameMode->SpawnNPCSquad(SquadNPCType, SquadSize, { SpawnPointTag }, MaxSpawnPoints);
	}
}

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
