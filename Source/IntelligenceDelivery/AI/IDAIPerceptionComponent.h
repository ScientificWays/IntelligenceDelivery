// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDAIPerceptionComponent.generated.h"

USTRUCT()
struct FIDAIPerceptionParams
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FGameplayTag> IgnoreActorsWithTagsArray;

	UPROPERTY()
	FName PriorityTeamName;

	UPROPERTY()
	float NotPriorityTeamsCheckedRadius;

	UPROPERTY()
	bool bUseSightSence;

	UPROPERTY()
	bool bUseHearingSence;

	UPROPERTY()
	bool bUseDamageSence;

	UPROPERTY()
	bool bAlsoInGhostMode;

	UPROPERTY()
	bool bOnlyEnemy;

	UPROPERTY()
	bool bAlsoInvisible;

	FIDAIPerceptionParams() : IgnoreActorsWithTagsArray(TArray<FGameplayTag>()),
		PriorityTeamName(NAME_None),
		NotPriorityTeamsCheckedRadius(0.0f),
		bUseSightSence(false),
		bUseHearingSence(false),
		bUseDamageSence(false),
		bAlsoInGhostMode(false),
		bOnlyEnemy(false),
		bAlsoInvisible(false)
	{}

	FIDAIPerceptionParams
	(
		const TArray<FGameplayTag>& InIgnoreActorsWithTagsArray,
		FName InPriorityTeamName = FName(TEXT("NonExistentTeamName")),
		float InNotPriorityTeamsCheckedRadius = 10e15,
		bool InUseSightSence = true,
		bool InUseHearingSence = true,
		bool InUseDamageSence = true,
		bool InAlsoInGhostMode = false,
		bool InOnlyEnemy = true,
		bool InAlsoInvisible = false
	) : IgnoreActorsWithTagsArray(InIgnoreActorsWithTagsArray), PriorityTeamName(InPriorityTeamName), NotPriorityTeamsCheckedRadius(InNotPriorityTeamsCheckedRadius), bUseSightSence(InUseSightSence), bUseHearingSence(InUseHearingSence), bUseDamageSence(InUseDamageSence), bAlsoInGhostMode(InAlsoInGhostMode), bOnlyEnemy(InOnlyEnemy), bAlsoInvisible(InAlsoInvisible) {}
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAIPerceptionComponent : public UAIPerceptionComponent
{
	GENERATED_BODY()
	
public:
	
	void GetDesiredPerceivedActors(TArray<AActor*>& OutActorArray, FIDAIPerceptionParams& InIDAIPerceptionParams);

	AActor* GetNearestDesiredPerceivedActor(FIDAIPerceptionParams& InIDAIPerceptionParams);

	bool IsInSight(AActor* InActor);
};
