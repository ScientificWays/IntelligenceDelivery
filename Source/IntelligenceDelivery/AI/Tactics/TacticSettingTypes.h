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
	Immediate = 3u,
	Normal = 1u,
	IfUnoccupied = 0u
};

UENUM(BlueprintType)
enum class EGroupTacticActionType : uint8
{
	DefaultBehavior,
	DefenceRelevantDefenceHints,
	SuppressiveFire,
	MoveTo
};

UENUM(BlueprintType)
enum class EMoveToTargetType : uint8
{
	AIGridPoint,
	DefenceHint
};

UENUM(BlueprintType)
enum class EContextType : uint8
{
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

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EContextType ContextType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "ContextType == EContextType::OtherGroup"))
	int32 OtherGroupIndex;

	//UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "ContextType == EContextType::Custom"))
	//Custom contecst subclass

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EDistanceFilterType DistanceFilterType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "DistanceFilterType == EDistanceFilterType::Min"))
	float MinDistance;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "DistanceFilterType == EDistanceFilterType::Max"))
	float MaxDistance;
};

USTRUCT(BlueprintType)
struct FGroupTacticAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString GroupDescription = TEXT("Do something tactical");

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EActionRequirementLevel ActionRequirementLevel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGroupTacticActionType GroupTacticActionType;

	// Execute current group tactic action if tactic plays on round in following range
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FIntPoint ExecuteIfRoundIndexInRange = { 0, MAX_int32 };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::DefaultBehavior || GroupTacticActionType == EGroupTacticActionType::DefenceRelevantDefenceHints || GroupTacticActionType == EGroupTacticActionType::SuppressiveFire", ClampMin = "0.0"))
	float MinExecutionTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	EMoveToTargetType MoveToTargetType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "MoveToTargetType == EMoveToTargetType::AIGridPoint && GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	TArray<EBattlefieldZoneType> UnallowableEnemyBattlefieldZoneTypeArray;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "MoveToTargetType == EMoveToTargetType::AIGridPoint && GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	bool bOnlyCoveredAIGridPoint;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "MoveToTargetType == EMoveToTargetType::AIGridPoint && GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	bool bOnlyUnoveredAIGridPoint;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "MoveToTargetType == EMoveToTargetType::AIGridPoint && GroupTacticActionType == EGroupTacticActionType::MoveTo", ClampMin = "0.0"))
	float GroupMemberDisperseRadius = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "MoveToTargetType == EMoveToTargetType::AIGridPoint && GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	TArray<FDistanceFilter> DistanceFilterArray;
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
