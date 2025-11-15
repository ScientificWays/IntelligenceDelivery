// Scientific Ways

#include "Framework/Analyst.h"

#include "AI/IDAIController.h"

#include "Assets/Inventory/ItemDataAsset.h"
#include "Assets/Inventory/AmmoDataAsset.h"
#include "Assets/Inventory/WeaponDataAsset.h"
#include "Assets/Inventory/FirearmDataAsset.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/NonPlayerCharacter.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

#include "Mapping/AIHint.h"
#include "Mapping/PathNode.h"

#include "NavFilters/NavigationQueryFilter.h"

DEFINE_LOG_CATEGORY(LogAnalyst);

const FAnalystAIHintData FAnalystAIHintData::Invalid = FAnalystAIHintData();

AAnalyst::AAnalyst()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickInterval = 1.0f;

	SetCanBeDamaged(false);

	bNetLoadOnClient = false;
	SetReplicates(false);
	SetReplicatingMovement(false);

	bAnalyseNPCs = false;
	NPCCounterResetTime = 30.0f;

	bAnalyseMood = false;
	MoodValueOverride = -1.0f;

	bAnalyseLoudness = false;
	LoudEventDefaultValues = {
		{ELoudEventType::Shoot, 0.02f},
		{ELoudEventType::Incap, 0.2f},
		{ELoudEventType::VehicleBump, 0.2f},
		{ELoudEventType::Environment, 0.5f}
	};
	LoudnessValueResetSpeed = 0.05f;
	LoudnessValueExcess = 1.0f;
	MaxLoudnessValue = 2.0f;

	bAnalysePath = false;
}

AAnalyst* AAnalyst::GetAnalyst(const UObject* InWCO)
{
	if (UWorld* World = InWCO->GetWorld())
	{
		if (AIDGameMode* IDGameMode = World->GetAuthGameMode<AIDGameMode>())
		{
			return IDGameMode->GetAnalyst();
		}
	}
	return nullptr;
}

//~ Begin Editor
#if WITH_EDITOR
void AAnalyst::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AAnalyst, LoudnessValueExcess))
		{
			MaxLoudnessValue = FMath::Max(MaxLoudnessValue, LoudnessValueExcess);
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(AAnalyst, MaxLoudnessValue))
		{
			LoudnessValueExcess = FMath::Min(LoudnessValueExcess, MaxLoudnessValue);
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AAnalyst::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();


}

void AAnalyst::BeginPlay() // AActor
{
	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
	check(IDGameMode);

	Super::BeginPlay();
}

/* Default tick interval is 1.0f */
void AAnalyst::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);

	if (bAnalyseNPCs)
	{
		AnalyseNPCsTick(InDeltaSeconds);
	}
	if (bAnalyseMood)
	{
		AnalyseMoodTick(InDeltaSeconds);
	}
	if (bAnalyseLoudness)
	{
		AnalyseLoudnessTick(InDeltaSeconds);
	}
	AnalysePawnMovementTick();
	AnalysePawnThreatTick();
}
//~ End Initialize

//~ Begin Characters
void AAnalyst::OnCharacterSpawned(AIDCharacter_Base* InCharacter)
{
	check(!AliveCharacterArray.Contains(InCharacter));
	AliveCharacterArray.Add(InCharacter);
	BP_OnAliveCharacterArrayUpdated(AliveCharacterArray);
}

void AAnalyst::OnCharacterDiedOrEndedPlay(AIDCharacter_Base* InCharacter)
{
	check(AliveCharacterArray.Contains(InCharacter));
	if (CapturedCharacterArray.RemoveSwap(InCharacter))
	{
		BP_OnCapturedCharacterArrayUpdated(CapturedCharacterArray);
	}
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(InCharacter))
	{
		if (IncappedPlayerCharacterArray.RemoveSwap(PlayerCharacter) > 0)
		{
			BP_OnIncappedPlayerCharacterArrayUpdated(IncappedPlayerCharacterArray);
		}
	}
	AliveCharacterArray.RemoveSwap(InCharacter);
	BP_OnAliveCharacterArrayUpdated(AliveCharacterArray);
}

void AAnalyst::OnCharacterCaptured(AIDCharacter_Base* InCharacter)
{
	check(!CapturedCharacterArray.Contains(InCharacter));
	CapturedCharacterArray.Add(InCharacter);
	BP_OnCapturedCharacterArrayUpdated(CapturedCharacterArray);
}

void AAnalyst::OnCharacterUnCaptured(AIDCharacter_Base* InCharacter)
{
	check(CapturedCharacterArray.Contains(InCharacter));
	CapturedCharacterArray.RemoveSwap(InCharacter);
	BP_OnCapturedCharacterArrayUpdated(CapturedCharacterArray);
}

void AAnalyst::OnPlayerCharacterIncapped(APlayerCharacter* InPlayerCharacter)
{
	check(!IncappedPlayerCharacterArray.Contains(InPlayerCharacter));
	IncappedPlayerCharacterArray.Add(InPlayerCharacter);
	BP_OnIncappedPlayerCharacterArrayUpdated(IncappedPlayerCharacterArray);
}

void AAnalyst::OnPlayerCharacterRevived(APlayerCharacter* InPlayerCharacter)
{
	check(IncappedPlayerCharacterArray.Contains(InPlayerCharacter));
	IncappedPlayerCharacterArray.RemoveSwap(InPlayerCharacter);
	BP_OnIncappedPlayerCharacterArrayUpdated(IncappedPlayerCharacterArray);
}

TArray<APawn*> AAnalyst::BP_GetGhostModeCheckPawnsLOSFor_Implementation(APlayerCharacter* InPlayerCharacter) const
{
	// There's no autocast from TArray<AIDCharacter_Base*> to TArray<APawn*>, so we can't use QueryCharacters()
	TArray<APawn*> OutPawnArray;
	for (AIDCharacter_Base* SampleCharacter : AliveCharacterArray)
	{
		if (InPlayerCharacter->IsHostile(SampleCharacter))
		{
			OutPawnArray.Add(SampleCharacter);
		}
	}
	return OutPawnArray;
}

TArray<AIDCharacter_Base*> AAnalyst::QueryCharacters(const FName& InReferenceTeam, const bool bInGetFriendlies, const bool bInGetNeutrals, const bool bInGetHostiles, const FVector& InReferenceLocation, const float InRadius) const
{
	TArray<AIDCharacter_Base*> OutCharacterArray;
	for (AIDCharacter_Base* SampleCharacter : AliveCharacterArray)
	{
		bool bTeamPassed = true;
		if (!InReferenceTeam.IsNone())
		{
			bTeamPassed = false;
			ETeamAttitude::Type Attitude = ITeamInterface::GetAttitude(InReferenceTeam, SampleCharacter->GetTeamName());

			if (bInGetFriendlies && Attitude == ETeamAttitude::Friendly)
			{
				bTeamPassed = true;
			}
			else if (bInGetNeutrals && Attitude == ETeamAttitude::Neutral)
			{
				bTeamPassed = true;
			}
			else if (bInGetHostiles && Attitude == ETeamAttitude::Hostile)
			{
				bTeamPassed = true;
			}
			else
			{
				continue;
			}
		}
		bool bLocationPassed = true;
		if (InRadius > 0.0f)
		{
			bLocationPassed = false;
			if ((SampleCharacter->GetActorLocation() - InReferenceLocation).SizeSquared() <= FMath::Square(InRadius))
			{
				bLocationPassed = true;
			}
			else
			{
				continue;
			}
		}
		if (bTeamPassed && bLocationPassed)
		{
			OutCharacterArray.Add(SampleCharacter);
		}
	}
	return OutCharacterArray;
}
//~ End Character

//~ Begin Hints
bool AAnalyst::HasAIHintData(const FName& InHintTag) const
{
	return TagToAIHintMap.Contains(InHintTag);
}

TArray<AAIHint*> AAnalyst::GetAIHintArray(const AIDAIController* InQuerier, const FName& InHintTag, const bool bInOnlyEnabledHints, const bool bInOnlyValidHints) const
{
	TArray<AAIHint*> OutHintArray;
	const FAnalystAIHintData& HintData = GetAIHintData(InHintTag);

	for (AAIHint* SampleHint : HintData.HintArray)
	{
		if (bInOnlyEnabledHints && !SampleHint->IsEnabled())
		{
			continue;
		}
		if (bInOnlyValidHints && !SampleHint->BP_IsValidHintFor(InQuerier))
		{
			continue;
		}
		OutHintArray.Add(SampleHint);
	}
	return OutHintArray;
}

const FAnalystAIHintData& AAnalyst::GetAIHintData(const FName& InHintTag) const
{
	if (const FAnalystAIHintData* HintData = TagToAIHintMap.Find(InHintTag))
	{
		return *HintData;
	}
	else
	{
		return FAnalystAIHintData::Invalid;
	}
}

TArray<AAIHint*> AAnalyst::FilterForValidAIHints(const TArray<AAIHint*>& InHintArray, const AIDAIController* InQuerier)
{
	TArray<AAIHint*> OutHintArray;

	for (AAIHint* SampleHint : InHintArray)
	{
		if (SampleHint->BP_IsValidHintFor(InQuerier))
		{
			OutHintArray.Add(SampleHint);
		}
	}
	return OutHintArray;
}

AAIHint* AAnalyst::BP_GetAIHintFor_Implementation(const AIDAIController* InQuerier, const FName& InHintTag) const
{
	const FAnalystAIHintData& HintData = GetAIHintData(InHintTag);
	
	if (HintData.HintArray.Num() > 0)
	{
		return TArray_Random(HintData.HintArray);
	}
	else
	{
		return nullptr;
	}
}

void AAnalyst::RegisterAIHint(AAIHint* InHint)
{
	const FName& HintTag = InHint->GetHintTag();
	FAnalystAIHintData& HintData = TagToAIHintMap.FindOrAdd(HintTag);
	
	HintData.HintArray.Add(InHint);
	BP_OnAIHintRegistered(InHint);
}

void AAnalyst::UnRegisterAIHint(AAIHint* InHint)
{
	const FName& HintTag = InHint->GetHintTag();

	if (FAnalystAIHintData* HintData = TagToAIHintMap.Find(HintTag))
	{
		HintData->HintArray.Remove(InHint);
		BP_OnAIHintUnRegistered(InHint);
	}
}
//~ End Hints

//~ Begin Follow
AActor* AAnalyst::BP_GetFollowTargetFor_Implementation(const AIDAIController* InQuerier, const FName& InQueryType) const
{
	return nullptr;
}
//~ End Follow
	
//~ Begin Interact
AActor* AAnalyst::BP_GetInteractTargetFor_Implementation(const AIDAIController* InQuerier, const FName& InQueryType) const
{
	if (InQuerier == nullptr)
	{
		return nullptr;
	}
	if (InQueryType == TEXT("Item"))
	{
		APawn* QuerierPawn = InQuerier->GetPawn();
		TScriptInterface<IInteractInterface> QuierierInteractInterface = QuerierPawn;

		TArray<AIDItem*> ItemArray;
		UGameplayFunctionLibrary::GetAllItemsInRadius(this, QuerierPawn->GetActorLocation(), 1000.0f, IDGameState->GetClassData().ItemClass, NAME_None, ItemArray);

		UNavigationSystemV1* NavigationSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());
		check(NavigationSystem);

		const ANavigationData* NavigationData = NavigationSystem->GetNavDataForProps(InQuerier->GetNavAgentPropertiesRef(), InQuerier->GetNavAgentLocation());
			
		FSharedConstNavQueryFilter QueryFilter = UNavigationQueryFilter::GetQueryFilter(*NavigationData, InQuerier, nullptr);

		for (AIDItem* SampleItem : ItemArray) // TODO: Skip items that players might need more
		{
			/* Skip items that we couldn't pick up because of occlusion */
			if (InQuerier->CheckInteractTraceFailedNumFor(SampleItem) > 2)
			{
				continue;
			}
			const FItemPickupData& PickupData = SampleItem->GetPickupData();

			/* Basically means that pickup is depleted. */
			if (PickupData.IsDataZeroed())
			{
				continue;
			}
			float InteractDuration;
			if (!SampleItem->CanReceiveInteractFrom(QuierierInteractInterface, InteractDuration))
			{
				continue;
			}
			if (NavigationData && !NavigationSystem->TestPathSync(FPathFindingQuery(InQuerier, *NavigationData, QuerierPawn->GetActorLocation(), SampleItem->GetActorLocation(), QueryFilter), EPathFindingMode::Hierarchical))
			//if (NavigationData && !NavigationSystem->ProjectPointToNavigation(SampleItem->GetActorLocation(), FVector(), FVector(250.0f)))
			{
				continue;
			}
			return SampleItem;
		}
	}
	return nullptr;
}
//~ End Interact

//~ Begin NPCs
void AAnalyst::OnNPCSpawn(ANonPlayerCharacter* InCharacter)
{
	++NPCSpawnedRecently;
}

void AAnalyst::OnNPCDied(ANonPlayerCharacter* InCharacter)
{
	++NPCDiedRecently;
}

void AAnalyst::AnalyseNPCsTick(float InDeltaSeconds)
{
	if (NPCCounterResetTimeLeft < InDeltaSeconds)
	{
		NPCSpawnedRecently = 0;
		NPCDiedRecently = 0;
		NPCCounterResetTimeLeft = NPCCounterResetTime;
	}
	else
	{
		NPCCounterResetTimeLeft -= InDeltaSeconds;
	}
}
//~ End NPCs

//~ Begin Mood
void AAnalyst::SetMoodValueOverride(float InValue)
{
	MoodValueOverride = InValue;
	UpdateAllPlayersMoodValues();
}

void AAnalyst::RegisterPlayerForMood(APlayerCharacter* InPlayerCharacter)
{
	if (InPlayerCharacter)
	{
		FPlayerMoodData& SamplePlayerMoodData = PlayerMoodDataMap.FindOrAdd(InPlayerCharacter);
	}
}

void AAnalyst::UnRegisterPlayerFromMood(APlayerCharacter* InPlayerCharacter)
{
	if (InPlayerCharacter)
	{
		PlayerMoodDataMap.Remove(InPlayerCharacter);
	}
}

void AAnalyst::HandlePlayerMoodFactorEvent(APlayerCharacter* InPlayerCharacter, const FName& InFactorType, float InMagnitude, const EMoodFactorCalcType InCalcType, const bool bInUpdateImmediately)
{
	if (!bAnalyseMood)
	{
		UE_LOG(LogAnalyst, Verbose, TEXT("AAnalyst::HandlePlayerMoodFactorEvent() called when bAnalyseMood == false. Skipping."));
		return;
	}
	if (InPlayerCharacter == nullptr)
	{
		UE_LOG(LogAnalyst, Error, TEXT("AAnalyst::HandlePlayerMoodFactorEvent() called with InPlayerCharacter == nullptr!"));
		return;
	}
	FPlayerMoodData* SamplePlayerMoodData = PlayerMoodDataMap.Find(InPlayerCharacter);

	if (SamplePlayerMoodData == nullptr)
	{
		UE_LOG(LogAnalyst, Error, TEXT("AAnalyst::HandlePlayerMoodFactorEvent() called for InPlayerCharacter (%s) not in PlayerMoodDataMap!"), *InPlayerCharacter->GetName());
		return;
	}
	const FMoodFactorData* SampleFactorData = MoodFactorDataMap.Find(InFactorType);

	if (SampleFactorData == nullptr)
	{
		UE_LOG(LogAnalyst, Error, TEXT("AAnalyst::HandlePlayerMoodFactorEvent() called for InFactorType (%s) not in MoodFactorDataMap!"), *InFactorType.ToString());
		return;
	}
	float& FactorValue = SamplePlayerMoodData->FactorValueMap.FindOrAdd(InFactorType);

	switch (InCalcType)
	{
		case EMoodFactorCalcType::Set:
		{
			FactorValue = InMagnitude;
			break;
		}
		case EMoodFactorCalcType::Add:
		{
			FactorValue += InMagnitude;
			break;
		}
		case EMoodFactorCalcType::Min:
		{
			if (InMagnitude < FactorValue)
			{
				FactorValue = InMagnitude;
			}
			break;
		}
		case EMoodFactorCalcType::Max:
		{
			if (InMagnitude > FactorValue)
			{
				FactorValue = InMagnitude;
			}
			break;
		}
	}
	FactorValue = FMath::Clamp(FactorValue, 0.0f, 1.0f);

	if (bInUpdateImmediately && MoodValueOverride < 0.0f)
	{
		UpdatePlayerMoodValue(InPlayerCharacter);
	}
}

void AAnalyst::AnalyseMoodTick(float InDeltaSeconds)
{
	for (TPair<APlayerCharacter*, FPlayerMoodData>& SamplePlayerMoodData : PlayerMoodDataMap)
	{
		for (TPair<FName, float>& SampleFactorValue : SamplePlayerMoodData.Value.FactorValueMap)
		{
			FMoodFactorData* SampleFactorData = MoodFactorDataMap.Find(SampleFactorValue.Key);
			check(SampleFactorData);

			if (SampleFactorValue.Value > 0.0f && SampleFactorData->DecaySpeedCurve)
			{
				float DecaySpeed = SampleFactorData->DecaySpeedCurve->GetFloatValue(SampleFactorValue.Value);
				SampleFactorValue.Value = FMath::Clamp(SampleFactorValue.Value - DecaySpeed * InDeltaSeconds, 0.0f, 1.0f);
			}
		}
	}
	UpdateAllPlayersMoodValues();
}

void AAnalyst::UpdateAllPlayersMoodValues()
{
	for (const TPair<APlayerCharacter*, FPlayerMoodData>& SamplePlayerData : PlayerMoodDataMap)
	{
		UpdatePlayerMoodValue(SamplePlayerData.Key);
	}
}

void AAnalyst::UpdatePlayerMoodValue(APlayerCharacter* InPlayerCharacter)
{
	if (FPlayerMoodData* TargetPlayerMoodData = PlayerMoodDataMap.Find(InPlayerCharacter))
	{
		if (MoodValueOverride < 0.0f)
		{
			for (const FMoodConditionsData& SampleConditionData : MoodConditionsDataArray)
			{
				float TotalValue = 0.0f;

				for (const TPair<FName, float>& SampleFactorMultiplier : SampleConditionData.RequiredFactorMultiplierMap)
				{
					if (const float* PlayerFactorValue = TargetPlayerMoodData->FactorValueMap.Find(SampleFactorMultiplier.Key))
					{
						TotalValue += *PlayerFactorValue * SampleFactorMultiplier.Value;
					}
				}
				if ((TotalValue < SampleConditionData.TargetTotalFactorsValue) == SampleConditionData.bInvertResult)
				{
					if (InPlayerCharacter->SetMoodValue(SampleConditionData.MoodValue))
					{
						for (const TPair<FName, FMoodFactorData>& SampleFactorData : MoodFactorDataMap)
						{
							float& PlayerFactorValue = TargetPlayerMoodData->FactorValueMap.FindOrAdd(SampleFactorData.Key);
							PlayerFactorValue += SampleFactorData.Value.BonusValueIfConditionMet;
						}
					}
					return;
				}
			}
			InPlayerCharacter->SetMoodValue(0.0f);
		}
		else
		{
			InPlayerCharacter->SetMoodValue(MoodValueOverride);
		}
	}
}
//~ End Mood

//~ Begin Loudness
void AAnalyst::HandleLoundEvent(const AActor* InSource, ELoudEventType InLoudEventType, float InMultiplier)
{
	if (!bAnalyseLoudness || BP_ShouldSupressLoudEvent(InSource, InLoudEventType, InMultiplier))
	{
		return;
	}
	LastLoudLocation = InSource->GetActorLocation();

	float EventDefaultValue = LoudEventDefaultValues.FindRef(InLoudEventType);
	AddLoudnessDirect(EventDefaultValue * InMultiplier, InLoudEventType);
	//UE_LOG(LogAnalyst, Log, TEXT("AAnalyst::HandleLoundEvent() current loudness value %f"), CurrentLoudnessValue);
}

void AAnalyst::AddLoudnessDirect(float InValue, ELoudEventType InLoudEventType)
{
	CurrentLoudnessValue += InValue;
	CurrentLoudnessValue = FMath::Max(0.0f, CurrentLoudnessValue);

	if (CurrentLoudnessValue >= LoudnessValueExcess)
	{
		BP_OnLoudnessExcess(InLoudEventType);
	}
}

void AAnalyst::AnalyseLoudnessTick(float InDeltaSeconds)
{
	CurrentLoudnessValue = FMath::Clamp(CurrentLoudnessValue - LoudnessValueResetSpeed * InDeltaSeconds, 0.0f, MaxLoudnessValue);
}
//~ End Loudness

//~ Begin Items
float AAnalyst::GetCurrentItemSpawnBonus() const
{
	return 0.0f;
}
//~ End Items

//~ Begin Path
void AAnalyst::SetCurrentPathPercentage(float InPercentage)
{
	CurrentPathPercentage = InPercentage;
}

void AAnalyst::SetAnalysisPathData(TArray<APathNode*> InUnsortedPathNodeArray)
{
	SortedPathNodeArray = InUnsortedPathNodeArray;

	SortedPathNodeArray.Sort([](const APathNode& InFirst, const APathNode& InSecond)
	{
		return InFirst.BP_GetPercentageMin_Implementation() < InSecond.BP_GetPercentageMin_Implementation();
	});
	CurrentPathLength = UFrameworkFunctionLibrary::GetPathLengthFromActorArray(SortedPathNodeArray);
}

float AAnalyst::GetAnalysisPathPercentageForLocation(const FVector& InLocation) const
{
	return APathNode::GetPathNodeWeightedPercentage(SortedPathNodeArray, InLocation);
}

float AAnalyst::GetAnalysisPathPercentageForActor(const AActor* InActor) const
{
	return GetAnalysisPathPercentageForLocation(InActor->GetActorLocation());
}

void AAnalyst::GetAnalysisPathPercentageForLocationArray(const TArray<FVector>& InLocationArray, TArray<float>& OutPathPercentageArray) const
{
	if (SortedPathNodeArray.Num()) // Early out if SortedPathNodeArray is empty
	{
		for (const FVector& SampleLocation : InLocationArray)
		{
			OutPathPercentageArray.Add(GetAnalysisPathPercentageForLocation(SampleLocation));
		}
	}
}

void AAnalyst::GetAnalysisPathPercentageForActorArray(const TArray<AActor*>& InActorArray, TArray<float>& OutPathPercentageArray) const
{
	if (SortedPathNodeArray.Num()) // Early out if SortedPathNodeArray is empty
	{
		for (const AActor* SampleActor : InActorArray)
		{
			OutPathPercentageArray.Add(GetAnalysisPathPercentageForActor(SampleActor));
		}
	}
}

FVector AAnalyst::GetSimplifiedDirection2D(const FVector& InDirection)
{
	FVector OutSimplifiedDirection;

	double MinAngle = 10000;

	FVector CurrDirection;

	double CurrAngle = NULL;

	for (int32 i = 0; i < 8; i++)
	{
		CurrDirection = FRotator(0.0f, i * 45.f, 0.0f).RotateVector(FVector(1.0f, 0.0f, 0.0f));

		CurrAngle = FMath::Acos((CurrDirection).CosineAngle2D(InDirection));

		if (CurrAngle < MinAngle)
		{
			MinAngle = CurrAngle;

			OutSimplifiedDirection = CurrDirection;
		}
	}
	return OutSimplifiedDirection;
}

// Returns impact points of 5 traces every 45 degrees from InPointFrom, where InDirection is direction of 3rd trace
void AAnalyst::GetTraceImpactPointsAhead(TArray<FVector>& OutImpactPointArray, const FVector& InPointFrom, const FVector& InDirection)
{
	if (OutImpactPointArray.Num() != 5)
	{
		OutImpactPointArray.Empty();

		OutImpactPointArray.Init(FVector(), 5);
	}
	UWorld* World = GetWorld();

	FVector Start = InPointFrom;

	float MaxTraceSize = 10000.f;

	for (int32 CurrRotationIndex = -2; CurrRotationIndex <= 2; CurrRotationIndex++)
	{
		FVector TraceDirection = FRotator(0.f, CurrRotationIndex * 45.f, 0.f).RotateVector(InDirection);

		FVector End = TraceDirection * MaxTraceSize + Start;

		FHitResult HitResult;

		if (World->LineTraceSingleByChannel(HitResult, Start, End, ECC_GameTraceChannel5))
		{
			OutImpactPointArray[CurrRotationIndex + 2] = HitResult.ImpactPoint;
		}
		else OutImpactPointArray[CurrRotationIndex + 2] = End;
	}
}

// OutArray: [0] - Most early and possible location, further descending 
void AAnalyst::GetNextPossibleGroupLocationArray(const TArray<APlayerCharacter*>& InGroupActorArray, float InDisplacementLength, TArray<FVector>& OutLocationArray)
{
	OutLocationArray.Empty();

	FVector GroupCenter = GetGroupCenter(InGroupActorArray);

	float CurrDisplacement = 0;

	FVector CurrMovingDirection = GetCurrentGroupMovingDirection(InGroupActorArray);

	if (CurrMovingDirection == FVector::ZeroVector) return;

	TArray<FVector> ImpactPointAheadArray;

	FVector CurrPossibleLocation = GroupCenter;

	UNavigationSystemV1* NavigationSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());

	float NextPossibleLocationStep = 500.f;

	float NextPossibleLocationSquaredStep = 250000.f;

	while (CurrDisplacement < InDisplacementLength)
	{
		FVector NextPossibleMovingDirection;

		float CurrTraceLength = NULL;

		// DS - Directionally Suitable

		float MaxDSTraceLength = MIN_flt;

		FNavLocation NavigableProjection;

		FVector NextDSPossibleLocation = FVector::ZeroVector;

		GetSimplifiedDirection2D(CurrMovingDirection);

		GetTraceImpactPointsAhead(ImpactPointAheadArray, CurrPossibleLocation, CurrMovingDirection);

		for (int32 i = 0; i < 5; i++)
		{
			NextPossibleMovingDirection = ImpactPointAheadArray[i] - CurrPossibleLocation;

			CurrTraceLength = (NextPossibleMovingDirection).Size();

			NextPossibleMovingDirection.Normalize();

			if (CurrTraceLength > MaxDSTraceLength && NavigationSystem->ProjectPointToNavigation(NextPossibleMovingDirection * NextPossibleLocationStep + CurrPossibleLocation, NavigableProjection))
			{
				MaxDSTraceLength = CurrTraceLength;

				NextDSPossibleLocation = NavigableProjection.Location + FVector(0.f, 0.f, 100.f);
			}
		}
		if (NextDSPossibleLocation == FVector::ZeroVector) return;

		CurrMovingDirection = NextDSPossibleLocation - CurrPossibleLocation;

		CurrMovingDirection.Normalize();

		CurrDisplacement = (CurrPossibleLocation - GroupCenter).Size();

		CurrPossibleLocation = NextDSPossibleLocation;

		if (OutLocationArray.Num() > 1000) return;

		if (OutLocationArray.Num() > 10)
		{
			for (int32 i = OutLocationArray.Num() - 11; i < OutLocationArray.Num() - 6; i++)
			{
				if ((CurrPossibleLocation - OutLocationArray[i]).SizeSquared() < NextPossibleLocationSquaredStep)
				{
					/* Is wrong way! */ return;
				}
			}
		}
		OutLocationArray.Add(CurrPossibleLocation);
	}
}

FVector AAnalyst::GetGroupCenter(const TArray<APlayerCharacter*>& InGroupActorArray)
{
	FVector OutGroupCenter = FVector::ZeroVector;

	for (int32 i = 0; i < InGroupActorArray.Num(); i++)
	{
		OutGroupCenter += InGroupActorArray[i]->GetActorLocation();
	}
	return (OutGroupCenter / (InGroupActorArray.Num() != 0 ? InGroupActorArray.Num() : 1));
}

FVector AAnalyst::GetCurrentGroupMovingDirection(const TArray<APlayerCharacter*>& InGroupCharacterArray)
{
	FVector OutDirection = FVector::ZeroVector;

	for (APlayerCharacter* GroupCharacter : InGroupCharacterArray)
	{
		OutDirection += GroupCharacter->GetMovementComponent()->Velocity;
	}
	OutDirection.Normalize();

	return OutDirection;
}
//~ End Path

//~ Begin PawnMovementData
const FPawnMovementData* AAnalyst::TryAddPawnToMovementAnalysis(APawn* InPawn)
{
	if (InPawn)
	{
		for (int32 i = 0; i < PawnMovementDataArray.Num(); i++)
		{
			if (PawnMovementDataArray[i].Pawn == InPawn)
			{
				return &PawnMovementDataArray[i];
			}
		}
		FPawnMovementData NewPawnMovementData = FPawnMovementData(InPawn, LastUsedRecordsTimeDepth / LastPawnLocationRecordFrequency);

		NewPawnMovementData.LastLocationArray[0] = InPawn->GetActorLocation();

		NewPawnMovementData.LastLocationRecordTimeArray[0] = GetWorld()->GetTimeSeconds();

		return &PawnMovementDataArray[PawnMovementDataArray.Add(NewPawnMovementData)];
	}
	return nullptr;
}

void AAnalyst::EndPawnMovementAnalysis(APawn* InPawn)
{
	for (int32 i = 0; i < PawnMovementDataArray.Num(); i++)
	{
		PawnMovementDataArray.RemoveAtSwap(i);
	}
}

const FPawnMovementData& AAnalyst::GetPawnMovementData(APawn* InPawn)
{
	for (FPawnMovementData& PawnMovementData : PawnMovementDataArray)
	{
		if (PawnMovementData.Pawn == InPawn)
		{
			return PawnMovementData;
		}
	}
	check(false); // Dont give invalid pawn to this function or dont try get PawnMovementData, if u didnt add input pawn to movement analysis

	return PawnMovementDataArray[-1];
}

void AAnalyst::AnalysePawnMovementTick()
{
	float WorldTimeSeconds = GetWorld()->TimeSeconds;

	if (WorldTimeSeconds - LastPawnLocationRecordTime > LastPawnLocationRecordFrequency)
	{
		for (int32 i = 0; i < PawnMovementDataArray.Num(); i++)
		{
			if (!PawnMovementDataArray[i].Pawn) continue;

			bool HasZeroVector = false;

			for (int32 LocIndex = 0; LocIndex < PawnMovementDataArray[i].LastLocationArray.Num() - 1; LocIndex++)
			{
				if (PawnMovementDataArray[i].LastLocationArray[LocIndex] == FVector::ZeroVector)
				{
					HasZeroVector = true;

					PawnMovementDataArray[i].LastLocationArray[LocIndex] = PawnMovementDataArray[i].Pawn->GetActorLocation();

					PawnMovementDataArray[i].LastLocationRecordTimeArray[LocIndex] = WorldTimeSeconds;

					break;
				}
			}
			if (!HasZeroVector)
			{
				for (int32 LocIndex = 1; LocIndex < PawnMovementDataArray[i].LastLocationArray.Num(); LocIndex++)
				{
					PawnMovementDataArray[i].LastLocationArray[LocIndex - 1] = PawnMovementDataArray[i].LastLocationArray[LocIndex];

					PawnMovementDataArray[i].LastLocationRecordTimeArray[LocIndex - 1] = PawnMovementDataArray[i].LastLocationRecordTimeArray[LocIndex];
				}
				PawnMovementDataArray[i].LastLocationArray[PawnMovementDataArray[i].LastLocationArray.Num() - 1] = PawnMovementDataArray[i].Pawn->GetActorLocation();

				PawnMovementDataArray[i].LastLocationRecordTimeArray[PawnMovementDataArray[i].LastLocationRecordTimeArray.Num() - 1] = WorldTimeSeconds;
			}
			float PathDist = 0;

			FVector VelocitySum = FVector::ZeroVector;

			int32 ValidPathPercentageNum = -1;

			for (int32 LocIndex = 0; LocIndex < PawnMovementDataArray[i].LastLocationArray.Num(); LocIndex++)
			{
				if (PawnMovementDataArray[i].LastLocationArray[LocIndex] != FVector::ZeroVector)
				{
					ValidPathPercentageNum++;

					if (LocIndex > 0)
					{
						PathDist += (PawnMovementDataArray[i].LastLocationArray[LocIndex] - PawnMovementDataArray[i].LastLocationArray[LocIndex - 1]).Size();

						VelocitySum += PawnMovementDataArray[i].LastLocationArray[LocIndex] - PawnMovementDataArray[i].LastLocationArray[LocIndex - 1];
					}
				}
				else break;
			}
			if (ValidPathPercentageNum > 0)
			{
				PawnMovementDataArray[i].AverageSpeed = (PathDist / ValidPathPercentageNum) / LastPawnLocationRecordFrequency;

				PawnMovementDataArray[i].AverageVelocity = VelocitySum / ValidPathPercentageNum;
			}
		}
	}
	LastPawnLocationRecordTime = WorldTimeSeconds;
}
//~ End PawnMovementData

//~ Start Threat
void AAnalyst::AddThreatenedPawn(APawn* InPawn)
{
	int32 PawnIndex = NULL;

	if (!ThreatenedPawnArray.Find(InPawn, PawnIndex))
	{
		ThreatenedPawnArray.Add(InPawn);

		ThreatenedPawnAdditionTimeArray.Add(GetWorld()->GetTimeSeconds());

		return;
	}
	ThreatenedPawnAdditionTimeArray[PawnIndex] = GetWorld()->GetTimeSeconds();
}

bool AAnalyst::IsThreatenedPawn(const APawn* InPawn)
{
	return ThreatenedPawnArray.Contains(InPawn);
}

void AAnalyst::AnalysePawnThreatTick()
{
	float WorldTime = GetWorld()->GetTimeSeconds();

	for (int32 i = 0; i < ThreatenedPawnArray.Num(); i++)
	{
		if (WorldTime - ThreatenedPawnAdditionTimeArray[i] > ThreatenedPawnStorageTime)
		{
			ThreatenedPawnArray.RemoveAt(i);

			ThreatenedPawnAdditionTimeArray.RemoveAt(i);

			i--;
		}
	}

}
//~ End Threat
