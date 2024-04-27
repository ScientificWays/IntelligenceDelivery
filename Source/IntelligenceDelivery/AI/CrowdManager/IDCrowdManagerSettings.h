// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDCrowdManagerSettings.generated.h"

USTRUCT(BlueprintType)
struct FAIGridParams
{
	GENERATED_BODY()

	FAIGridParams() : GridSize(SquareSize / SpaceBetween), GridSizeSquared(GridSize * GridSize) {}

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SquareSize = 10000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SpaceBetween = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PenetratingTraceLength = 20000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MinVerticalSpaceBetween = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1", ClampMax = "100"))
	int32 MaxPointsNumPerTrace = 15;

	UPROPERTY()
	int32 GridSize;

	UPROPERTY()
	int32 GridSizeSquared;
};

UENUM(BlueprintType)
enum class EAIGridDebugType : uint8
{
	DoNotShow,
	ShowPureGrid,
	ShowCoverage,
	ShowBattlefieldZones
};

UENUM(BlueprintType)
enum class ECoverageRelationType : uint8
{
	ForContextPawn,
	FromContextPawn
};

USTRUCT(BlueprintType)
struct FAIGridDebugSettings
{
	GENERATED_BODY()

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "AIGrid Gebug Type", EditAnywhere, BlueprintReadOnly)
	EAIGridDebugType AIGridDebugType;

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "Draw Debug Life Time", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.5", EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	float DrawDebugLifeTime = 1.0f;

	UPROPERTY(Category = "AIGrid | Debug", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	bool bDrawPenetratingTracesVolume = false;

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "Draw Taken AIGridPoint Marks", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	bool bDrawTakenAIGridPointMarks = false;

	UPROPERTY(Category = "Debug", DisplayName = "Draw Coverage Traces", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	bool bDrawCoverageTraces = false;

	UPROPERTY(Category = "AIGrid | Debug", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow && bDrawTakenAIGridPointMarks"))
	FColor TakenAIGridPointsMarkColor = FColor(3, 148, 252);

	UPROPERTY(Category = "AIGrid | Debug", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowPureGrid"))
	FColor ShowPureGridColor = FColor(0, 150, 0);

	UPROPERTY(Category = "AIGrid | Debug | Coverage", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowCoverage"))
	ECoverageRelationType CoverageRelationType;

	UPROPERTY(Category = "AIGrid | Debug | Coverage", DisplayName = "Covered AIGridPoint Color", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowCoverage"))
	FColor CoveredAIGridPointColor = FColor::Red;

	UPROPERTY(Category = "AIGrid | Debug | Coverage", DisplayName = "Uncovered AIGridPoint Color", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowCoverage"))
	FColor UncoveredAIGridPointColor = FColor(0, 150, 0);

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor TeamZoneColor = FColor::Orange;

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor FrontZoneColor = FColor(0, 150, 0);

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor RearZoneColor = FColor::Red;

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor FlankZoneColor = FColor::Blue;
};

/**
 * 
 */
UCLASS(DisplayName = "IDCrowdManager Settings", BlueprintType, Blueprintable)
class INTELLIGENCEDELIVERY_API AIDCrowdManagerSettings : public AInfo
{
	GENERATED_BODY()
	
public:

	AIDCrowdManagerSettings() {}

	UPROPERTY(Category = "AIGrid", EditAnywhere)
	FAIGridParams AIGridParams;

	UPROPERTY(Category = "AIGrid", EditAnywhere, meta = (ClampMin = "0.0"))
	float NewAIGridCenterUpdateDeltaSeconds = 0.5f;

	// Center here is center of gravity of all attaking pawns with same mass, is like center of the battle
	UPROPERTY(Category = "AIGrid", DisplayName = "Min Center Displacement To AIGrid Regeneration", EditAnywhere, meta = (ClampMin = "0.0"))
	float MinCenterDisplacementToAIGridRegeneration = 700.f;

	UPROPERTY(Category = "AIGrid", DisplayName = "AIGrid Regeneration Min Delta Time", EditAnywhere, meta = (ClampMin = "2.0"))
	float AIGridRegenerationMinDeltaSeconds = 3.f;

	UPROPERTY(Category = "AIGrid", DisplayName = "AIGrid Regeneration Min Delta Time", EditAnywhere, meta = (ClampMin = "2.0"))
	int32 MaxCheckToAddNewAIGridPointsNumPerTick = 30;

	UPROPERTY(Category = "AIGrid | Debug", EditAnywhere)
	FAIGridDebugSettings AIGridDebugSettings;

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "AIGrid Regeneration Screen Debug Message", EditAnywhere)
	bool bAIGridRegenerationScreenDebugMessage = false;

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "AIGrid Regeneration Screen Debug Message Color", EditAnywhere, meta = (EditCondition = "bAIGridRegenerationScreenDebugMessage"))
	FColor AIGridRegenerationScreenDebugMessageColor = FColor::Cyan;



	/* X(Time) - straight distance from CrowdPawn to AIGridPoint
	*  Y(Value) - PathFindingResult update delta time */
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | Update", DisplayName = "CrowdPawnToAIGridPointSquaredDistance To PathFindingResultUpdateDeltaSeconds FloatCurve", EditAnywhere, BlueprintReadOnly)
	UCurveFloat* CrowdPawnToAIGridPointSquaredDistanceToPathFindingResultUpdateDeltaSecondsFloatCurve;

	/* X(Time) - straight distance from CrowdPawn to AIGridPoint
	*  Y(Value) - bCoveredFor update delta time */
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | Update", DisplayName = "CrowdPawnToAIGridPointSquaredDistance To CoveredForUpdateDeltaSeconds FloatCurve", EditAnywhere, BlueprintReadOnly)
	UCurveFloat* CrowdPawnToAIGridPointSquaredDistanceToCoveredForUpdateDeltaSecondsFloatCurve;

	/* X(Time) - straight distance from CrowdPawn to AIGridPoint
	*  Y(Value) - bCoveredFrom update delta time */
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | Update", DisplayName = "CrowdPawnToAIGridPointSquaredDistance To CoveredFromUpdateDeltaSeconds FloatCurve", EditAnywhere, BlueprintReadOnly)
	UCurveFloat* CrowdPawnToAIGridPointSquaredDistanceToCoveredFromUpdateDeltaSecondsFloatCurve;

	/* X(Time) - straight distance from CrowdPawn to AIGridPoint
	*  Y(Value) - BattlefieldZoneType update delta time */
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | Update", DisplayName = "CrowdPawnToAIGridPointSquaredDistance To BattlefieldZoneTypeUpdateDeltaSeconds FloatCurve", EditAnywhere, BlueprintReadOnly)
	UCurveFloat* CrowdPawnToAIGridPointSquaredDistanceToBattlefieldZoneTypeUpdateDeltaSecondsFloatCurve;

	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "CrowdPawn And AIGridPoint LinkData Update Delta Time", EditAnywhere, meta = (ClampMin = "1.0"))
	float CrowdPawnAndAIGridPointLinkDataUpdateDeltaSeconds = 1.0f;
	
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | Debug", DisplayName = "CrowdPawn And AIGridPoint LinkData Screen Debug Message", EditAnywhere)
	bool bCrowdPawnAndAIGridPointLinkDataScreenDebugMessage = false;

	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | Debug", DisplayName = "CrowdPawn And AIGridPoint LinkData Screen Debug Message Color", EditAnywhere, meta = (EditCondition = "bCrowdPawnAndAIGridPointLinkDataScreenDebugMessage"))
	FColor CrowdPawnAndAIGridPointLinkDataScreenDebugMessageColor = FColor::Cyan;

	// Team zone radius around pawn
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | BatllefieldZoneType", DisplayName = "Team Zone Radius", EditAnywhere, BlueprintReadOnly)
	float TeamZoneRadius = 800.0f;

	// Middle zone radius per each crowd pawn
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData | BatllefieldZoneType", DisplayName = "Team Zone Radius", EditAnywhere, BlueprintReadOnly)
	float MiddleZoneRadius = 800.0f;

	// For filter AIGridPints by straight distance
	//UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "Find Path If AIGridPoint Closer Than", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1.0"))
	//float FindPathIfAIGridPointCloserThan = 2000.0f;

	//UPROPERTY(Category = "CrowdPawns | Validation", DisplayName = "Max Radius For Process Crowd Pawns", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	//float MaxRadiusForProcessCrowdPawns = 6000.0f;

	//UPROPERTY(Category = "CrowdPawns | Validation", DisplayName = "Max Radius For Process Crowd Pawns", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	//float CrowdPawnsValidationDeltaSeconds = 5.0f;

	UPROPERTY(Category = "CrowdPawns", EditAnywhere, meta = (ClampMin = "0.0"))
	float TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaSeconds = 5.0f;

	//// Will be clamped in (Frame delta time...TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaSeconds) range
	//UPROPERTY(Category = "CrowdPawns", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	//float MaxTimeToUpdateCrowdPawnAndCrowdPawnLinks = 5.0f;

	UPROPERTY(Category = "Tactics", EditAnywhere, meta = (ClampMin = "0.0"))
	float TeamZoneRadiusCoefficient = 1.2f;

	UPROPERTY(Category = "Tactics", EditAnywhere, meta = (ClampMin = "0.5"))
	float TryChangeTacticsForCrowdPawnsDeltaSeconds = 3.0f;

	UPROPERTY(Category = "Tactics", EditAnywhere, meta = (ClampMin = "0.5"))
	float GenerateTacticTaskTryDeltaSeconds = 0.5;

	// Min tactic relevance percentage difference to change current not goal achieved active tactic to new more relevant found
	//UPROPERTY(Category = "Tactics", EditAnywhere, meta = (ClampMin = "0.01", ClampMax = "0.99"))
	//float MinTacticRelevanceDifferenceToChange = 0.2f;

	UPROPERTY(Category = "Tactics", EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "0.99"))
	float MinTacticRelevanceForFollow = 0.2f;

	UPROPERTY(Category = "Tactics | Debug", EditAnywhere)
	bool bDrawDebugTacticLabels = false;

	UPROPERTY(Category = "Tactics | Debug", EditAnywhere, meta = (EditCondition = "bDrawDebugTacticLabels"))
	FColor DebugTacticLabelColor = FColor::Cyan;
};
