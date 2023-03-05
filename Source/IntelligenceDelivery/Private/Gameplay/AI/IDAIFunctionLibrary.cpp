// Scientific Ways

#include "Gameplay/AI/IDAIFunctionLibrary.h"

#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/AI/IDAIPerceptionComponent.h"
#include "Gameplay/Characters/PlayableCharacter.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Framework/IDPlayerController.h"

AActor* UIDAIFunctionLibrary::GetNearestHumanPlayer(AActor* InOwnerActor, const TArray<FUniqueSlot>& InPlayerSlotArray)
{
	float MinDistance = MAX_FLT;

	AActor* NearestTeammate = nullptr;

	for (int32 i = 0; i < InPlayerSlotArray.Num(); i++)
	{
		if (InPlayerSlotArray[i].PlayerController != nullptr)
		{
			if (!InPlayerSlotArray[i].PlayerCharacter) continue;

			const auto Controller = InPlayerSlotArray[i].PlayerController;

			const auto Teammate = Cast<AActor>(Controller->GetPawn());

			float CurrentDistance = InOwnerActor->GetDistanceTo(Teammate);

			if (CurrentDistance < MinDistance)
			{
				MinDistance = CurrentDistance;
				NearestTeammate = Teammate;
			}
		}
	}
	return NearestTeammate;
}

/** Get number of sight sense owners from InWatchersSlotArray, which perceived InActor*/
uint32 UIDAIFunctionLibrary::GetNumberOfWatchers(AActor* InActor, const TArray<FUniqueSlot>& InWatchersSlotArray)
{
	int32 OutWatchers = 0;

	for (int32 i = 0; i < InWatchersSlotArray.Num(); i++)
	{
		if (InWatchersSlotArray[i].PlayerCharacter)
		{
			if (TScriptInterface<IControllerInterface> ControllerInterface = InWatchersSlotArray[i].PlayerCharacter->GetController())
			{
				UIDAIPerceptionComponent* IDPerceptionComponent = ControllerInterface->GetIDPerceptionComponent();

				if (IDPerceptionComponent->IsInSight(InActor))
				{
					++OutWatchers;
				}
			}
		}
	}
	return OutWatchers;
}

AActor* UIDAIFunctionLibrary::GetLeastVisibleActorFrom(const TArray<FUniqueSlot>& InPlayerSlotArray, TArray<FGameplayTag>& InIgnoreActorsWithTagsArray)
{
	uint32 MinWatchers = MAX_int32;

	AActor* LeastVisibleActor = nullptr;

	for (int32 i = 0; i < InPlayerSlotArray.Num(); i++)
	{
		if (!InPlayerSlotArray[i].PlayerCharacter) continue;

		UIDASC_Character* CharacterASC = InPlayerSlotArray[i].PlayerCharacter->GetCharacterASC();

		bool HasExeptingTag = false;

		for (FGameplayTag Tag : InIgnoreActorsWithTagsArray) if (CharacterASC->HasMatchingGameplayTag(Tag)) HasExeptingTag = true;

		if (HasExeptingTag) continue;

		uint32 NumberOfWatchers = GetNumberOfWatchers(InPlayerSlotArray[i].PlayerCharacter, InPlayerSlotArray);

		if (MinWatchers > NumberOfWatchers)
		{
			MinWatchers = NumberOfWatchers;

			LeastVisibleActor = Cast<AActor>(InPlayerSlotArray[i].PlayerCharacter);
		}
	}
	return LeastVisibleActor;
}
