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

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 PreviousGroupIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0", ClampMax = "100.0"))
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
	Custom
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

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "ContextType == EContextType::Custom"))
	//Custom contecst subclass

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDistanceFilterType DistanceFilterType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "DistanceFilterType == EDistanceFilterType::Min"))
	float MinDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "DistanceFilterType == EDistanceFilterType::Max"))
	float MaxDistance;
};

USTRUCT(BlueprintType)
struct FGroupTacticAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString GroupDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EActionRequirementLevel ActionRequirementLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EGroupTacticActionType GroupTacticActionType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::DefaultBehavior || GroupTacticActionType == EGroupTacticActionType::DefenceRelevantDefenceHints || GroupTacticActionType == EGroupTacticActionType::SuppressiveFire"))
	float MinExecutionTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	EMoveToTargetType MoveToTargetType;

	// To select zones on which desired point can be located
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	TArray<EBattlefieldZoneType> DesiredEnemyBattlefieldZoneTypeArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "MoveToTargetType == EMoveToTargetType::AIGridPoint && GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	bool bOnlyCoveredAIGridPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "MoveToTargetType == EMoveToTargetType::AIGridPoint && GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	bool bOnlyUnoveredAIGridPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::MoveTo", ClampMin = "0.0"))
	float GroupMemberDisperseRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "GroupTacticActionType == EGroupTacticActionType::MoveTo"))
	TArray<FDistanceFilter> DistanceFilterArray;
};

// Each row is complex of actions for separate groups
// If GroupTacticActionArray contains 3 objects, it's means, that array contains 3 actions (1 per each group of team)
USTRUCT(BlueprintType)
struct FTacticActionComplex : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FGroupTacticAction> GroupTacticActionArray;
};
