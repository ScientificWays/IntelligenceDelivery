// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDCrowdManagerSettings.generated.h"

USTRUCT(BlueprintType)
struct FAIGridParams
{
	GENERATED_BODY()

	FAIGridParams() : GridSize((HalfSize * 2) / SpaceBetween), GridSizeSquared(GridSize* GridSize) {}

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float HalfSize = 5000.f;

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

	UPROPERTY(DisplayName = "AIGrid", EditAnywhere, BlueprintReadOnly)
	FAIGridDebugSettings AIGridDebugSettings;

	UPROPERTY(DisplayName = "AIGrid", EditAnywhere, BlueprintReadOnly)
	FAIGridParams AIGridParams;

	UPROPERTY(Category = "AIGrid | Regeneration", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float NewAIGridCenterUpdateDeltaSeconds = 0.5f;

	// Center here is center of gravity of all attaking pawns with same mass, is like center of the battle
	UPROPERTY(Category = "AIGrid | Regeneration", DisplayName = "Min Center Displacement To AIGrid Regeneration", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MinCenterDisplacementToAIGridRegeneration = 700.f;

	UPROPERTY(Category = "AIGrid | Regeneration", DisplayName = "AIGrid Regeneration Min Delta Time", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "2.0"))
	float AIGridRegenerationMinDeltaSeconds = 3.f;

	UPROPERTY(Category = "AIGrid | Regeneration", DisplayName = "AIGrid Regeneration Min Delta Time", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "2.0"))
	int32 MaxCheckToAddNewAIGridPointsNumPerTick = 30;

	/* X(Time) - straight distance from CrowdPawn to AIGridPoint
	*  Y(Value) - PathFindingResult update delta time */
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "CrowdPawnAndAIGridPointLinkData Update DeltaSeconds Depending Distance Float Curve", EditAnywhere, BlueprintReadOnly)
	UCurveFloat* CrowdPawnAndAIGridPointLinkDataUpdateDeltaSecondsDependingDistanceFloatCurve;

	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "CrowdPawn And AIGridPoint LinkData Update Delta Time", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1.0"))
	float CrowdPawnAndAIGridPointLinkDataUpdateDeltaSeconds = 1.0f;

	// For filter AIGridPints by straight distance
	//UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "Find Path If AIGridPoint Closer Than", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1.0"))
	//float FindPathIfAIGridPointCloserThan = 2000.0f;

	UPROPERTY(Category = "CrowdPawns | Validation", DisplayName = "Max Radius For Process Crowd Pawns", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MaxRadiusForProcessCrowdPawns = 6000.0f;

	UPROPERTY(Category = "CrowdPawns | Validation", DisplayName = "Max Radius For Process Crowd Pawns", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float CrowdPawnsValidationDeltaSeconds = 5.0f;

	UPROPERTY(Category = "CrowdPawns", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaSeconds = 5.0f;

	//// Will be clamped in (Frame delta time...TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaSeconds) range
	//UPROPERTY(Category = "CrowdPawns", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	//float MaxTimeToUpdateCrowdPawnAndCrowdPawnLinks = 5.0f;

	UPROPERTY(Category = "Tactics", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float TeamZoneRadiusCoefficient = 1.2f;

	UPROPERTY(Category = "Tactics", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.5"))
	float TryChangeTacticsForCrowdPawnsDeltaSeconds = 3.0f;

	UPROPERTY(Category = "Tactics", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.5"))
	float GenerateTacticTaskTryDeltaSeconds = 0.5;

	// Min tactic relevance percentage difference to change current not goal achieved active tactic to new more relevant found
	//UPROPERTY(Category = "Tactics", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.01", ClampMax = "0.99"))
	//float MinTacticRelevanceDifferenceToChange = 0.2f;

	UPROPERTY(Category = "Tactics", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "0.99"))
	float MinTacticRelevanceForFollow = 0.2f;

	UPROPERTY(Category = "Tactics | Debug", EditAnywhere, BlueprintReadOnly)
	bool bDrawDebugTacticLabels = false;

	UPROPERTY(Category = "Tactics | Debug", EditAnywhere, BlueprintReadOnly, meta = (EditCondition = "bDrawDebugTacticLabels"))
	FColor DebugTacticLabelColor = FColor::Cyan;
};
