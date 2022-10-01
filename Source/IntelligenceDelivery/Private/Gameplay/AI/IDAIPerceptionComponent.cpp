// Scientific Ways

#include "Gameplay/AI/IDAIPerceptionComponent.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"
#include "Gameplay/Characters/InterceptorCharacter.h"

void UIDAIPerceptionComponent::GetDesiredPerceivedActors(TArray<AActor*>& OutActorArray, FIDAIPerceptionParams& InIDAIPerceptionParams)
{
	TArray<AActor*> AllPerceivedActorArray;

	TArray<AActor*> HeardActorArray;

	if (InIDAIPerceptionParams.bUseSightSence) GetCurrentlyPerceivedActors(UAISense_Sight::StaticClass(), AllPerceivedActorArray);

	if (InIDAIPerceptionParams.bUseHearingSence) GetCurrentlyPerceivedActors(UAISense_Hearing::StaticClass(), HeardActorArray);

	AllPerceivedActorArray += HeardActorArray;

	if (AllPerceivedActorArray.IsEmpty()) return;

	AController* OwnerAncestorContoller = Cast<AController>(GetOwner());

	if (!OwnerAncestorContoller) return;

	TScriptInterface<ITeamInterface> OwnerTeamInterface = OwnerAncestorContoller;

	if (!OwnerTeamInterface) return;

	for (int i = 0; i < AllPerceivedActorArray.Num(); i++)
	{
		if (APlayableCharacter* LikePlayableCharacter = Cast<APlayableCharacter>(AllPerceivedActorArray[i]))
		{
			UIDASC_Character* PerceivedCharacterASC = LikePlayableCharacter->GetASC();

			bool HasExeptingTag = false;

			for (FGameplayTag Tag : InIDAIPerceptionParams.IgnoreActorsWithTagsArray)
			{
				if (PerceivedCharacterASC->HasMatchingGameplayTag(Tag))
				{
					HasExeptingTag = true;

					break;
				}
			}
			if (HasExeptingTag) continue;
		}
		TScriptInterface<ITeamInterface> CheckedTeamInterface = Cast<APawn>(AllPerceivedActorArray[i]);

		if (!CheckedTeamInterface) continue;

		const FName& OwnerTeam = OwnerTeamInterface->GetTeamIdentity().TeamName;

		const FName& CheckedTeam = CheckedTeamInterface->GetTeamIdentity().TeamName;

		if (CheckedTeam == FDefaultTeams::Spectator) continue;

		if (InIDAIPerceptionParams.bOnlyEnemy && OwnerTeam == CheckedTeam) continue;

		if (InIDAIPerceptionParams.PriorityTeamName != CheckedTeam && OwnerAncestorContoller->GetPawn()->GetDistanceTo(AllPerceivedActorArray[i]) > InIDAIPerceptionParams.NotPriorityTeamsCheckedRadius) continue;

		AInterceptorCharacter* LikeInterceptorCharacter = Cast<AInterceptorCharacter>(AllPerceivedActorArray[i]);

		if (LikeInterceptorCharacter != nullptr && !InIDAIPerceptionParams.bAlsoInGhostMode && LikeInterceptorCharacter->IsInGhostMode()) continue;

		if (LikeInterceptorCharacter != nullptr && !InIDAIPerceptionParams.bAlsoInvisible && LikeInterceptorCharacter->GetAbilitySystemComponent()->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("State.Invisible")))) continue;

		OutActorArray.AddUnique(AllPerceivedActorArray[i]);
	}
}

AActor* UIDAIPerceptionComponent::GetNearestDesiredPerceivedActor(FIDAIPerceptionParams& InIDAIPerceptionParams)
{
	const AController* OwnerAncestorContoller = Cast<AController>(GetOwner());

	if (!OwnerAncestorContoller) return nullptr;

	APawn* OwnerPawn = OwnerAncestorContoller->GetPawn();

	if (!OwnerPawn) return nullptr;

	TArray<AActor*> PerceivedActorArray;

	GetDesiredPerceivedActors(PerceivedActorArray, InIDAIPerceptionParams);

	float MinDistance = MAX_FLT;

	AActor* NearestActor = nullptr;

	for (AActor* PerceivedActor : PerceivedActorArray)
	{
		const float CurrentDistance = OwnerPawn->GetDistanceTo(PerceivedActor);

		if (CurrentDistance < MinDistance)
		{
			MinDistance = CurrentDistance;

			NearestActor = PerceivedActor;
		}
	}
	return NearestActor;
}

bool UIDAIPerceptionComponent::IsInSight(AActor* InActor)
{
	TArray<AActor*> PerceivedActorsArray;

	GetCurrentlyPerceivedActors(UAISense_Sight::StaticClass(), PerceivedActorsArray);

	return PerceivedActorsArray.Contains(InActor);
}
