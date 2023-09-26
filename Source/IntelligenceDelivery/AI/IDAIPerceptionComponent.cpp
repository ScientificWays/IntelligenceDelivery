// Scientific Ways

#include "AI/IDAIPerceptionComponent.h"

//#include "Gameplay/Characters/InterceptorCharacter.h"

//#include "GAS/IDASC_Character.h"
//#include "GAS/IDGameplayTags.h"

UIDAIPerceptionComponent::UIDAIPerceptionComponent()
{
	UAISenseConfig_Sight* SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config"));
	SensesConfig.Add(SightConfig);

	SightConfig->SetMaxAge(5.0f);

	SightConfig->SightRadius = 6000.0f;
	SightConfig->LoseSightRadius = 6100.0f;
	SightConfig->PeripheralVisionAngleDegrees = 90.0f;

	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = false;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;

	DominantSense = *SightConfig->GetSenseImplementation();

	UAISenseConfig_Hearing* HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing Config"));
	SensesConfig.Add(HearingConfig);

	HearingConfig->SetMaxAge(5.0f);

	HearingConfig->HearingRange = 10000.f;

	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = false;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = false;

	UAISenseConfig_Damage* DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("Damage Config"));
	SensesConfig.Add(DamageConfig);

	DamageConfig->SetMaxAge(5.0f);
}

/*void UIDAIPerceptionComponent::GetDesiredPerceivedActors(TArray<AActor*>& OutActorArray, FIDAIPerceptionParams& InIDAIPerceptionParams)
{
	TArray<AActor*> AllPerceivedActorArray;
	TArray<AActor*> HeardActorArray;
	TArray<AActor*> MaimingActorArray;

	if (InIDAIPerceptionParams.bUseSightSense) GetCurrentlyPerceivedActors(UAISense_Sight::StaticClass(), AllPerceivedActorArray);
	if (InIDAIPerceptionParams.bUseHearingSense) GetCurrentlyPerceivedActors(UAISense_Hearing::StaticClass(), HeardActorArray);
	if (InIDAIPerceptionParams.bUseDamageSense) GetCurrentlyPerceivedActors(UAISense_Damage::StaticClass(), MaimingActorArray);

	AllPerceivedActorArray += HeardActorArray;
	AllPerceivedActorArray += MaimingActorArray;

	if (AllPerceivedActorArray.IsEmpty()) return;

	AController* OwnerAncestorContoller = Cast<AController>(GetOwner());
	if (!OwnerAncestorContoller) return;

	TScriptInterface<ITeamInterface> OwnerTeamInterface = OwnerAncestorContoller;
	if (!OwnerTeamInterface) return;

	for (int i = 0; i < AllPerceivedActorArray.Num(); i++)
	{
		if (APlayerCharacter* LikePlayerCharacter = Cast<APlayerCharacter>(AllPerceivedActorArray[i]))
		{
			UIDASC_Character* PerceivedCharacterASC = LikePlayerCharacter->GetCharacterASC();
			if (PerceivedCharacterASC->HasAnyMatchingGameplayTags(InIDAIPerceptionParams.IgnoreActorsWithTags)) continue;
		}
		TScriptInterface<ITeamInterface> CheckedTeamInterface = Cast<APawn>(AllPerceivedActorArray[i]);

		if (!CheckedTeamInterface) continue;

		FName OwnerTeamName = OwnerTeamInterface->GetTeamIdentity().TeamName;
		FName CheckedTeamName = CheckedTeamInterface->GetTeamIdentity().TeamName;

		if (CheckedTeamInterface->IsSpectator()) continue;
		if (InIDAIPerceptionParams.bOnlyEnemy && OwnerTeamName == CheckedTeamName) continue;
		if (InIDAIPerceptionParams.PriorityTeamName != CheckedTeamName && OwnerAncestorContoller->GetPawn()->GetDistanceTo(AllPerceivedActorArray[i]) > InIDAIPerceptionParams.NotPriorityTeamsCheckedRadius) continue;

		AInterceptorCharacter* LikeInterceptorCharacter = Cast<AInterceptorCharacter>(AllPerceivedActorArray[i]);
		if (LikeInterceptorCharacter != nullptr && !InIDAIPerceptionParams.bAlsoInGhostMode && LikeInterceptorCharacter->IsInGhostMode()) continue;
		if (LikeInterceptorCharacter != nullptr && !InIDAIPerceptionParams.bAlsoInvisible && LikeInterceptorCharacter->GetAbilitySystemComponent()->HasMatchingGameplayTag(FIDGameplayTags::Get().State_Invisible)) continue;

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
}*/
