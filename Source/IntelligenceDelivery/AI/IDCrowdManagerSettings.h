// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDCrowdManagerSettings.generated.h"

USTRUCT(BlueprintType)
struct FAIGridParams
{
	GENERATED_BODY()

	FAIGridParams() : GridSize((HalfSize * 2) / SpaceBetween), GridSizeSquared(GridSize * GridSize) {}

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float HalfSize = 5000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float SpaceBetween = 200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float PenetratingTraceLength = 20000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MinVerticalSpaceBetween = 200.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1", ClampMax = "100"))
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

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "AIGrid Gebug Type", EditDefaultsOnly, BlueprintReadOnly)
	EAIGridDebugType AIGridDebugType;

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "Draw Debug Life Time", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.5", EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	float DrawDebugLifeTime = 1.0f;

	UPROPERTY(Category = "AIGrid | Debug", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	bool bDrawPenetratingTracesVolume = false;

	UPROPERTY(Category = "AIGrid | Debug", DisplayName = "Draw Taken AIGridPoint Marks", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	bool bDrawTakenAIGridPointMarks = false;

	UPROPERTY(Category = "Debug", DisplayName = "Draw Coverage Traces", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow"))
	bool bDrawCoverageTraces = false;

	UPROPERTY(Category = "AIGrid | Debug", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType != EAIGridDebugType::DoNotShow && bDrawTakenAIGridPointMarks"))
	FColor TakenAIGridPointsMarkColor = FColor(3, 148, 252);

	UPROPERTY(Category = "AIGrid | Debug", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowPureGrid"))
	FColor ShowPureGridColor = FColor(0, 150, 0);

	UPROPERTY(Category = "AIGrid | Debug | Coverage", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowCoverage"))
	ECoverageRelationType CoverageRelationType;

	UPROPERTY(Category = "AIGrid | Debug | Coverage", DisplayName = "Covered AIGridPoint Color", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowCoverage"))
	FColor CoveredAIGridPointColor = FColor::Red;

	UPROPERTY(Category = "AIGrid | Debug | Coverage", DisplayName = "Uncovered AIGridPoint Color", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowCoverage"))
	FColor UncoveredAIGridPointColor = FColor(0, 150, 0);

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor TeamZoneColor = FColor::Orange;

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor FrontZoneColor = FColor(0, 150, 0);

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor RearZoneColor = FColor::Red;

	UPROPERTY(Category = "AIGrid | Debug | Battlefield Zones", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "AIGridDebugType == EAIGridDebugType::ShowBattlefieldZones"))
	FColor FlankZoneColor = FColor::Blue;
};

UCLASS(DisplayName = "ID Crowd Manager", Config = Game, PerObjectConfig)
class INTELLIGENCEDELIVERY_API UIDCrowdManagerSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:

	UIDCrowdManagerSettings() {}

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
	
	UPROPERTY(DisplayName = "AIGrid", EditDefaultsOnly, BlueprintReadOnly)
	FAIGridDebugSettings AIGridDebugSettings;

	UPROPERTY(DisplayName = "AIGrid", EditDefaultsOnly, BlueprintReadOnly)
	FAIGridParams AIGridParams;

	UPROPERTY(Category = "AIGrid | Regeneration", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float NewAIGridCenterUpdateDeltaTime = 0.5f;

	// Center here is center of gravity of all attaking pawns with same mass, is like center of the battle
	UPROPERTY(Category = "AIGrid | Regeneration", DisplayName = "Min Center Displacement To AIGrid Regeneration", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MinCenterDisplacementToAIGridRegeneration = 700.f;

	UPROPERTY(Category = "AIGrid | Regeneration", DisplayName = "AIGrid Regeneration Min Delta Time", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "2.0"))
	float AIGridRegenerationMinDeltaTime = 3.f;

	UPROPERTY(Category = "AIGrid | Regeneration", DisplayName = "AIGrid Regeneration Min Delta Time", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "2.0"))
	int32 MaxCheckToAddNewAIGridPointsNumPerTick = 30;

	/* X(Time) - straight distance from CrowdPawn to AIGridPoint
	*  Y(Value) - PathFindingResult update delta time */
	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "CrowdPawnAndAIGridPointLinkData Update DeltaTime Depending Distance", EditDefaultsOnly, BlueprintReadOnly)
	UCurveFloat* CrowdPawnAndAIGridPointLinkDataUpdateDeltaTimeDependingDistance;

	UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "CrowdPawn And AIGridPoint LinkData Update Delta Time", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1.0"))
	float CrowdPawnAndAIGridPointLinkDataUpdateDeltaTime = 1.0f;

	// For filter AIGridPints by straight distance
	//UPROPERTY(Category = "CrowdPawn And AIGridPoint LinkData", DisplayName = "Find Path If AIGridPoint Closer Than", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1.0"))
	//float FindPathIfAIGridPointCloserThan = 2000.0f;

	UPROPERTY(Category = "CrowdPawns | Validation", DisplayName = "Max Radius For Process Crowd Pawns", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float MaxRadiusForProcessCrowdPawns = 6000.0f;

	UPROPERTY(Category = "CrowdPawns | Validation", DisplayName = "Max Radius For Process Crowd Pawns", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float CrowdPawnsValidationDeltaTime = 5.0f;

	UPROPERTY(Category = "CrowdPawns", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaTime = 5.0f;

	//// Will be clamped in (Frame delta time...TryUpdateCrowdPawnAndCrowdPawnLinkDataDeltaTime) range
	//UPROPERTY(Category = "CrowdPawns", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	//float MaxTimeToUpdateCrowdPawnAndCrowdPawnLinks = 5.0f;

	UPROPERTY(Category = "Tactics", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float TeamZoneRadiusCoefficient = 1.2f;

	UPROPERTY(Category = "Tactics", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.5"))
	float TryChangeTacticsForCrowdPawnsDeltaTime = 3.0f;

	UPROPERTY(Category = "Tactics", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.5"))
	float GenerateTacticTaskTryDeltaTime = 0.5;

	// Min tactic relevance percentage difference to change current not goal achieved active tactic to new more relevant found
	//UPROPERTY(Category = "Tactics", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.01", ClampMax = "0.99"))
	//float MinTacticRelevanceDifferenceToChange = 0.2f;

	UPROPERTY(Category = "Tactics", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "0.99"))
	float MinTacticRelevanceForFollow = 0.2f;

	UPROPERTY(Category = "Tactics | Debug", EditDefaultsOnly, BlueprintReadOnly)
	bool bDrawDebugTacticLabels = false;

	UPROPERTY(Category = "Tactics | Debug", EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bDrawDebugTacticLabels"))
	FColor DebugTacticLabelColor = FColor::Cyan;
};
