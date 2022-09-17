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
	bool bUseSightSence;

	UPROPERTY()
	bool bUseHearingSence;

	UPROPERTY()
	bool bAlsoInGhostMode;

	UPROPERTY()
	bool bOnlyEnemy;

	UPROPERTY()
	bool bAlsoInvisible;

	FIDAIPerceptionParams() {};

	FIDAIPerceptionParams
	(
		const TArray<FGameplayTag>& InIgnoreActorsWithTagsArray,
		bool InUseSightSence = true,
		bool InUseHearingSence = false,
		bool InAlsoInGhostMode = false,
		bool InOnlyEnemy = true,
		bool InAlsoInvisible = false
	
	) : IgnoreActorsWithTagsArray(InIgnoreActorsWithTagsArray), bUseSightSence(InUseSightSence), bUseHearingSence(InUseHearingSence), bAlsoInGhostMode(InAlsoInGhostMode), bOnlyEnemy(InOnlyEnemy), bAlsoInvisible(InAlsoInvisible) {}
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

	AActor* GetNearestPerceivedActor(FIDAIPerceptionParams& InIDAIPerceptionParams);

	bool IsInSight(AActor* InActor);
};
