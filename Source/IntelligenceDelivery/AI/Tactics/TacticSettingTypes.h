// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Gameplay.h"

#include "TacticSettingTypes.generated.h"

UENUM(BlueprintType)
enum class EGroupCompositionMode : uint8
{
	PreviousComposition,
	ByPercentageOfTeam,
	ByPercentageOfPreviousGroups
};

USTRUCT(BlueprintType)
struct FPreviousGroupPercentage
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 PreviousGroupIndex;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float FromPreviousGroupPawnPercentage;
};
UENUM(BlueprintType)
enum class EActionRequirementLevel : uint8
{
	Strict = 3u,
	Normal = 1u,
	Unhurried = 0u
};

UENUM(BlueprintType)
enum class EGroupTacticActionType : uint8
{
	DefaultBehavior,
	StayInRadius,
	Relocation
};

UENUM(BlueprintType)
enum class ETargetCenterType : uint8
{
	AIGridPoint,
	CenterActor,
	FollowerExecutionStartLocation
};

UENUM(BlueprintType)
enum class EContextType : uint8
{
	CurrentFollower,
	CurrentGroup,
	OtherGroup,
	CurrentGroupTeam,
	EnemyTeam,
	//Custom
};

UENUM(BlueprintType)
enum class EDistanceFilterType : uint8
{
	Min,
	Max
};

USTRUCT(BlueprintType)
struct FDistanceFilter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EContextType ContextType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "ContextType == EContextType::OtherGroup"))
	int32 OtherGroupIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDistanceFilterType DistanceFilterType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "DistanceFilterType == EDistanceFilterType::Min"))
	float MinDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "DistanceFilterType == EDistanceFilterType::Max"))
	float MaxDistance;
};

USTRUCT(BlueprintType)
struct FAIGridPointFilter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<EBattlefieldZoneType> UnallowableEnemyBattlefieldZoneTypeArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bOnlyCoveredAIGridPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bOnlyUnoveredAIGridPoint;
};

USTRUCT(BlueprintType)
struct FCenterActorFilter
{
	GENERATED_BODY()

	// Minimal filling by surrounding pawns
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bMinimalFilling = true;
};

USTRUCT(BlueprintType)
struct FGroupTacticAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString GroupActionDescription = TEXT("Do something tactical");

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGroupTacticActionType GroupTacticActionType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "GroupTacticActionType != EGroupTacticActionType::DefaultBehavior"))
	EActionRequirementLevel ActionRequirementLevel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "GroupTacticActionType != EGroupTacticActionType::DefaultBehavior"))
	TArray<FIntPoint> ExecutableLoopIndexRangeArray = { FIntPoint(0, MAX_int32) };

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bSuppressiveFire = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::DefaultBehavior || GroupTacticActionType == EGroupTacticActionType::StayInRadius", ClampMin = "0.0"))
	float MinExecutionTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::StayInRadius || GroupTacticActionType == EGroupTacticActionType::Relocation"))
	ETargetCenterType TargetCenterType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "TargetCenterType != ETargetCenterType::CenterActor && GroupTacticActionType == EGroupTacticActionType::StayInRadius || GroupTacticActionType == EGroupTacticActionType::Relocation", ClampMin = "0.0"))
	float DesiredRadius = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "TargetCenterType != ETargetCenterType::CenterActor && GroupTacticActionType == EGroupTacticActionType::StayInRadius || GroupTacticActionType == EGroupTacticActionType::Relocation", ClampMin = "0.0"))
	float RequiredRadius = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "TargetCenterType == ETargetCenterType::AIGridPoint && (GroupTacticActionType == EGroupTacticActionType::StayInRadius || GroupTacticActionType == EGroupTacticActionType::Relocation)"))
	FAIGridPointFilter AIGridPointFilter;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "TargetCenterType == ETargetCenterType::CenterActor && (GroupTacticActionType == EGroupTacticActionType::StayInRadius || GroupTacticActionType == EGroupTacticActionType::Relocation)"))
	FCenterActorFilter CenterActorFilter;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::StayInRadius || GroupTacticActionType == EGroupTacticActionType::Relocation"))
	FDistanceFilter DistanceFilter;
};

// Each row (step) is complex of actions for separate groups
// If GroupTacticActionArray contains 3 objects, it's means, that array contains 3 actions (1 per each group of tactic process)
// If last step was executed, then tactic continue to play from [0] step 
USTRUCT(BlueprintType)
struct FTacticStep : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGroupTacticAction> GroupTacticActionArray;
};
