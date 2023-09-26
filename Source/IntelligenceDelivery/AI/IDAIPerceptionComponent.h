// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "IDAIPerceptionComponent.generated.h"

/*USTRUCT()
struct FIDAIPerceptionParams
{
	GENERATED_BODY()

	UPROPERTY()
	FGameplayTagContainer IgnoreActorsWithTags;

	UPROPERTY()
	FName PriorityTeamName;

	UPROPERTY()
	float NotPriorityTeamsCheckedRadius;

	UPROPERTY()
	bool bUseSightSense;

	UPROPERTY()
	bool bUseHearingSense;

	UPROPERTY()
	bool bUseDamageSense;

	UPROPERTY()
	bool bAlsoInGhostMode;

	UPROPERTY()
	bool bOnlyEnemy;

	UPROPERTY()
	bool bAlsoInvisible;

	FIDAIPerceptionParams() : IgnoreActorsWithTags(FGameplayTagContainer()),
		PriorityTeamName(FTeamIdentity::None),
		NotPriorityTeamsCheckedRadius(0.0f),
		bUseSightSense(false),
		bUseHearingSense(false),
		bUseDamageSense(false),
		bAlsoInGhostMode(false),
		bOnlyEnemy(false),
		bAlsoInvisible(false)
	{}

	FIDAIPerceptionParams
	(
		const FGameplayTagContainer& InIgnoreActorsWithTags,
		FName InPriorityTeamName = FTeamIdentity::None,
		float InNotPriorityTeamsCheckedRadius = 10e15,
		bool bInUseSightSense = true,
		bool bInUseHearingSense = true,
		bool bInUseDamageSense = true,
		bool bInAlsoInGhostMode = false,
		bool bInOnlyEnemy = true,
		bool bInAlsoInvisible = false
	) : IgnoreActorsWithTags(InIgnoreActorsWithTags), PriorityTeamName(InPriorityTeamName), NotPriorityTeamsCheckedRadius(InNotPriorityTeamsCheckedRadius), bUseSightSense(bInUseSightSense), bUseHearingSense(bInUseHearingSense), bUseDamageSense(bInUseDamageSense), bAlsoInGhostMode(bInAlsoInGhostMode), bOnlyEnemy(bInOnlyEnemy), bAlsoInvisible(bInAlsoInvisible) {}
};*/

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAIPerceptionComponent : public UAIPerceptionComponent
{
	GENERATED_BODY()
	
public:

	UIDAIPerceptionComponent();
	
	//void GetDesiredPerceivedActors(TArray<AActor*>& OutActorArray, FIDAIPerceptionParams& InIDAIPerceptionParams);

	//AActor* GetNearestDesiredPerceivedActor(FIDAIPerceptionParams& InIDAIPerceptionParams);
};
