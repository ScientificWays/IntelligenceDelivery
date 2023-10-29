// Scientific Ways

#include "Framework/Analyst.h"

#include "AI/IDAIController.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/NonPlayerCharacter.h"

#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"

#include "Mapping/AIHint.h"
#include "Mapping/PathNode.h"
#include "Mapping/SquadHint_Defence.h"

//#include "Async/Async.h"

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

	bAnalyseLoudness = false;
	LoudnessValueResetSpeed = 0.1f;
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

// Tick interval is 1.0f
void AAnalyst::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);

	if (bAnalyseNPCs)
	{
		AnalyseNPCsTick(InDeltaSeconds);
	}
	if (bAnalyseLoudness)
	{
		AnalyseLoudnessTick(InDeltaSeconds);
	}
	AnalysePawnMovementTick();

	AnalyseDefenceTargetsTick(InDeltaSeconds);

	AnalysePawnThreatTick();
}
//~ End Initialize

//~ Begin Characters
void AAnalyst::OnCharacterSpawned(AIDCharacter_Base* InCharacter)
{
	check(!AliveCharacterArray.Contains(InCharacter));
	AliveCharacterArray.Add(InCharacter);
	K2_OnAliveCharacterArrayUpdated(AliveCharacterArray);
}

void AAnalyst::OnCharacterDiedOrEndedPlay(AIDCharacter_Base* InCharacter)
{
	check(AliveCharacterArray.Contains(InCharacter));
	if (CapturedCharacterArray.RemoveSwap(InCharacter))
	{
		K2_OnCapturedCharacterArrayUpdated(CapturedCharacterArray);
	}
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(InCharacter))
	{
		if (IncappedPlayerCharacterArray.RemoveSwap(PlayerCharacter) > 0)
		{
			K2_OnIncappedPlayerCharacterArrayUpdated(IncappedPlayerCharacterArray);
		}
	}
	AliveCharacterArray.RemoveSwap(InCharacter);
	K2_OnAliveCharacterArrayUpdated(AliveCharacterArray);
}

void AAnalyst::OnCharacterCaptured(AIDCharacter_Base* InCharacter)
{
	check(!CapturedCharacterArray.Contains(InCharacter));
	CapturedCharacterArray.Add(InCharacter);
	K2_OnCapturedCharacterArrayUpdated(CapturedCharacterArray);
}

void AAnalyst::OnCharacterUnCaptured(AIDCharacter_Base* InCharacter)
{
	check(CapturedCharacterArray.Contains(InCharacter));
	CapturedCharacterArray.RemoveSwap(InCharacter);
	K2_OnCapturedCharacterArrayUpdated(CapturedCharacterArray);
}

void AAnalyst::OnPlayerCharacterIncapped(APlayerCharacter* InPlayerCharacter)
{
	check(!IncappedPlayerCharacterArray.Contains(InPlayerCharacter));
	IncappedPlayerCharacterArray.Add(InPlayerCharacter);
	K2_OnIncappedPlayerCharacterArrayUpdated(IncappedPlayerCharacterArray);
}

void AAnalyst::OnPlayerCharacterRevived(APlayerCharacter* InPlayerCharacter)
{
	check(IncappedPlayerCharacterArray.Contains(InPlayerCharacter));
	IncappedPlayerCharacterArray.RemoveSwap(InPlayerCharacter);
	K2_OnIncappedPlayerCharacterArrayUpdated(IncappedPlayerCharacterArray);
}

TArray<APawn*> AAnalyst::K2_GetGhostModeCheckPawnsLOSFor_Implementation(APlayerCharacter* InPlayerCharacter) const
{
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
//~ End Character

//~ Begin Hints
bool AAnalyst::HasAIHintData(const FName& InHintTag) const
{
	return TagToAIHintMap.Contains(InHintTag);
}

TArray<AAIHint*> AAnalyst::GetAIHintArray(AAIController* InQuerier, const FName& InHintTag, const bool bInOnlyEnabledHints, const bool bInOnlyValidHints) const
{
	TArray<AAIHint*> OutHintArray;
	const FAnalystAIHintData& HintData = GetAIHintData(InHintTag);

	for (AAIHint* SampleHint : HintData.HintArray)
	{
		if (bInOnlyEnabledHints && !SampleHint->IsEnabled())
		{
			continue;
		}
		if (bInOnlyValidHints && !SampleHint->K2_IsValidHintFor(InQuerier))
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

TArray<AAIHint*> AAnalyst::FilterForValidAIHints(const TArray<AAIHint*>& InHintArray, AAIController* InQuerier)
{
	TArray<AAIHint*> OutHintArray;

	for (AAIHint* SampleHint : InHintArray)
	{
		if (SampleHint->K2_IsValidHintFor(InQuerier))
		{
			OutHintArray.Add(SampleHint);
		}
	}
	return OutHintArray;
}

AAIHint* AAnalyst::K2_GetAIHintFor_Implementation(const AAIController* InQuerierController, const FName& InHintTag) const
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
	K2_OnAIHintRegistered(InHint);
}

void AAnalyst::UnRegisterAIHint(AAIHint* InHint)
{
	const FName& HintTag = InHint->GetHintTag();

	if (FAnalystAIHintData* HintData = TagToAIHintMap.Find(HintTag))
	{
		HintData->HintArray.Remove(InHint);
		K2_OnAIHintUnRegistered(InHint);
	}
}
//~ End Hints

//~ Begin Follow
AActor* AAnalyst::K2_GetFollowTargetFor_Implementation(const AAIController* InQuerierController, const FName& InQueryType) const
{
	if (InQueryType == TEXT("Map"))
	{
		// TODO: Map determined follow target
		return nullptr;
	}
	return nullptr;
}
//~ End Follow
	
//~ Begin Interact
AActor* AAnalyst::K2_GetInteractTargetFor_Implementation(const AAIController* InQuerierController, const FName& InQueryType) const
{
	if (InQuerierController == nullptr)
	{
		return nullptr;
	}
	if (InQueryType == TEXT("Item"))
	{
		APawn* QuerierPawn = InQuerierController->GetPawn();

		if (UIDASC_Character* QuerierASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(QuerierPawn))
		{
			TArray<AIDItem*> ItemArray;
			UGameplayFunctionLibrary::GetAllItemsInRadius(this, QuerierPawn->GetActorLocation(), 1000.0f, IDGameState->GetClassData().ItemClass, NAME_None, ItemArray);

			UNavigationSystemV1* NavigationSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());
			check(NavigationSystem);

			const ANavigationData* NavigationData = NavigationSystem->GetNavDataForProps(InQuerierController->GetNavAgentPropertiesRef(), InQuerierController->GetNavAgentLocation());
			
			FSharedConstNavQueryFilter QueryFilter = UNavigationQueryFilter::GetQueryFilter(*NavigationData, InQuerierController, nullptr);

			for (AIDItem* SampleItem : ItemArray) // TODO: Skip items that players might need more
			{
				const FInventoryItem& InventoryItem = SampleItem->GetItem();

				if (!QuerierASC->CanPickUpItem(InventoryItem))
				{
					continue;
				}
				const FItemData& ItemData = SampleItem->GetCachedItemData();

				float SampleItemQuality = IDGameState->K2_GetItemQualityOverrideFor(QuerierPawn, InventoryItem.ItemName, ItemData.DefaultItemQuality);
				float QuerierItemQuality = QuerierASC->GetItemQualityInSlot(ItemData.SlotType);
				if (SampleItemQuality > QuerierItemQuality)
				{
					if (!NavigationData || NavigationSystem->TestPathSync(FPathFindingQuery(InQuerierController, *NavigationData, QuerierPawn->GetActorLocation(), SampleItem->GetActorLocation(), QueryFilter), EPathFindingMode::Hierarchical))
					{
						return SampleItem;
					}
				}
			}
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

void AAnalyst::AnalyseDefenceTargetsTick(float InDeltaSeconds)
{
	if (DefenceTargetsUpdateTimeLeft < InDeltaSeconds)
	{
		DefenceTargetsUpdateTimeLeft = DefenceTargetsUpdateTimer;

		

	}
	else
	{
		DefenceTargetsUpdateTimeLeft -= InDeltaSeconds;
	}
}

void AAnalyst::GetRelevantDefenceHints(TArray<ASquadHint_Defence*>& OutDefenceTargetArray)
{
	TArray<AActor*> DefenseHintActorArray;

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASquadHint_Defence::StaticClass(), DefenseHintActorArray);

	ASquadHint_Defence* CurrDefenceHint;

	for (AActor* DefenseHintActor : DefenseHintActorArray)
	{
		CurrDefenceHint = Cast<ASquadHint_Defence>(DefenseHintActor);

		if (CurrDefenceHint->IsValid())
		{
			OutDefenceTargetArray.Add(CurrDefenceHint);
		}
	}
}

ASquadHint_Defence* AAnalyst::TakeRelevantDefenceTarget(APawn* InInquiringPawn)
{
	if (InInquiringPawn)
	{
		if (AIDAIController* InquiringController = Cast<AIDAIController>(InInquiringPawn->GetController()))
		{
			ASquadHint_Defence* OutDefenceTardet = nullptr;

			if (InquiringController->StoredDefenceTarget == nullptr)
			{
				TArray<ASquadHint_Defence*> SortedRelevantDefenceHintArray;

				GetRelevantDefenceHints(SortedRelevantDefenceHintArray);

				SortedRelevantDefenceHintArray.Sort([&InInquiringPawn](ASquadHint_Defence& InFirst, ASquadHint_Defence& InSecond)
				{
					return (InFirst.GetSurroundingPawns().Num() < InSecond.GetSurroundingPawns().Num()) 
					   || ((InFirst.GetSurroundingPawns().Num() == InSecond.GetSurroundingPawns().Num()) && (InFirst.GetActorLocation() - InInquiringPawn->GetActorLocation()).SizeSquared() < (InSecond.GetActorLocation() - InInquiringPawn->GetActorLocation()).SizeSquared());
				});
				for (ASquadHint_Defence* DefenseHint : SortedRelevantDefenceHintArray)
				{
					if (DefenseHint->IsNeedDefenderPawns())
					{
						OutDefenceTardet = DefenseHint;

						break;
					}
				}
				if (OutDefenceTardet) OutDefenceTardet->TryAddSurroundingPawn(InInquiringPawn);

				InquiringController->StoredDefenceTarget = OutDefenceTardet;

				return OutDefenceTardet;
			}
			return InquiringController->StoredDefenceTarget;
		}
	}
	return nullptr;
}

void AAnalyst::FreeDefenceTarget(APawn* InInquiringPawn)
{
	if (InInquiringPawn)
	{
		if (AIDAIController* InquiringController = Cast<AIDAIController>(InInquiringPawn->GetController()))
		{
			if (InquiringController->StoredDefenceTarget)
			{
				InquiringController->StoredDefenceTarget->RemoveSurroundingPawn(InInquiringPawn);

				InquiringController->StoredDefenceTarget = nullptr;
			}
		}
	}
}
//~ End NPCs

//~ Begin Mood
float AAnalyst::GetPlayerMoodValuePreAdjust(APlayerCharacter* InPlayerCharacter) const
{
	return 0.0f;
}
//~ End Mood

//~ Begin Loudness
void AAnalyst::HandleLoundEvent(ELoudEventType InLoudEventType, const FVector& InLoudLocation, float InMultiplier)
{
	if (!bAnalyseLoudness || K2_ShouldSupressLoudEvent(InLoudEventType, InLoudLocation, InMultiplier))
	{
		return;
	}
	const TMap<ELoudEventType, float>& LoudEventDefaultValues = IDGameMode->GetLoudEventDefaultValues();

	float EventDefaultValue = LoudEventDefaultValues.FindRef(InLoudEventType);

	AddLoudnessDirect(EventDefaultValue * InMultiplier, InLoudEventType, InLoudLocation);

	LastLoudLocation = InLoudLocation;

	//UE_LOG(LogAnalyst, Log, TEXT("HandleLoundEvent() current loudness value %f"), CurrentLoudnessValue);
}

void AAnalyst::AddLoudnessDirect(float InValue, ELoudEventType InLoudEventType, const FVector& InLoudLocation)
{
	CurrentLoudnessValue += InValue;

	CurrentLoudnessValue = FMath::Max(0.0f, CurrentLoudnessValue);

	if (CurrentLoudnessValue >= LoudnessValueExcess)
	{
		K2_OnLoudnessExcess(InLoudEventType, InLoudLocation);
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
		return InFirst.K2_GetPercentageMin_Implementation() < InSecond.K2_GetPercentageMin_Implementation();
	});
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
	if (SortedPathNodeArray.Num()) // Early out
	{
		for (const FVector& SampleLocation : InLocationArray)
		{
			OutPathPercentageArray.Add(GetAnalysisPathPercentageForLocation(SampleLocation));
		}
	}
}

void AAnalyst::GetAnalysisPathPercentageForActorArray(const TArray<AActor*>& InActorArray, TArray<float>& OutPathPercentageArray) const
{
	if (SortedPathNodeArray.Num()) // Early out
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
