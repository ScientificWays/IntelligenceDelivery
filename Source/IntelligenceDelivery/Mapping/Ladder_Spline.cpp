// Scientific Ways

#include "Mapping/Ladder_Spline.h"

#include "AI/IDNavLinkCustomComponent.h"

#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Mapping/IDSplineComponent.h"

ALadder_Spline::ALadder_Spline(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")))
{
	SetHidden(false);
	PrimaryActorTick.bCanEverTick = false;

	bNetLoadOnClient = true;
	bReplicates = true;
	SetNetUpdateFrequency(1.0f);

	//RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	RootComponent->Mobility = EComponentMobility::Movable;

	EnterTriggerComponent = CreateDefaultSubobject<UBoxComponent>("EnterTriggerComponent");
	EnterTriggerComponent->SetCollisionProfileName(TEXT("LadderTrigger"));
	EnterTriggerComponent->Mobility = EComponentMobility::Movable;
	EnterTriggerComponent->SetLineThickness(2.5f);
	EnterTriggerComponent->SetupAttachment(RootComponent);

	PathSplineComponent = CreateDefaultSubobject<UIDSplineComponent>(TEXT("PathSplineComponent"));
	PathSplineComponent->Mobility = EComponentMobility::Movable;
	PathSplineComponent->SetupAttachment(RootComponent);

	CustomLinkComponent = CreateDefaultSubobject<UIDNavLinkCustomComponent>(TEXT("CustomLinkComponent"));
	CustomLinkComponent->SetNavigationRelevancy(true);
	CustomLinkComponent->SetLinkFilter(this, &ALadder_Spline::CustomLinkFilter);
	CustomLinkComponent->SetMoveReachedLink(this, &ALadder_Spline::NotifyCustomLinkReached);
	CustomLinkComponent->SetMoveFinishedLink(this, &ALadder_Spline::NotifyCustomLinkFinished);

#if WITH_EDITORONLY_DATA
	CustomLinkRenderComponent = CreateDefaultSubobject<UNavLinkRenderingComponent>(TEXT("CustomLinkRenderComponent"));
	CustomLinkRenderComponent->SetupAttachment(RootComponent);
#endif // WITH_EDITORONLY_DATA

#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet())
	{
		if (ArrowComponent)
		{
			ArrowComponent->ArrowColor = FColor(255, 0, 0);
			ArrowComponent->Mobility = EComponentMobility::Movable;
			ArrowComponent->SetupAttachment(RootComponent);
		}
	}
	bShowDebugCapsule = false;
	DebugCapsulePosition = 0.0f;
	DebugCollisionObjectTypes = { ObjectTypeQuery_WorldStatic, ObjectTypeQuery_WorldDynamic };
#endif // WITH_EDITORONLY_DATA

	InteractDuration = 0.0f;
	bFilterOnlyForTeams = true;

	CharacterCapsuleSize = { 30.0f, 90.0f };
	ClimbSpeedMul = 1.0f;
}

//~ Begin Editor
#if WITH_EDITOR
void ALadder_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, bShowDebugCapsule))
		{
			if (GetWorld() && !GetWorld()->IsPreviewWorld())
			{
				GetWorldTimerManager().ClearTimer(DebugCapsuleTraceTimerHandle);

				if (bShowDebugCapsule)
				{
					DebugCapsuleTraceTimerHandle = GetWorldTimerManager().SetTimerForNextTick(this, &ALadder_Spline::DebugCapsuleTraceTick);
				}
			}
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, DebugCapsulePosition))
		{
			OnUpdateSplineData();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void ALadder_Spline::PostRegisterAllComponents() // AActor
{
	Super::PostRegisterAllComponents();

#if WITH_EDITORONLY_DATA
	if (PathSplineComponent)
	{
		PathSplineComponent->OnUpdateDelegate.BindUObject(this, &ALadder_Spline::OnUpdateSplineData);
	}
#endif // WITH_EDITORONLY_DATA
}

void ALadder_Spline::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	OnUpdateSplineData();

#if WITH_EDITORONLY_DATA
	DebugCapsuleTrace();
#endif // WITH_EDITORONLY_DATA
}

void ALadder_Spline::BeginPlay() // AActor
{
	Super::BeginPlay();

	OnUpdateSplineData();
}
//~ End Initialize

//~ Begin Interact
bool ALadder_Spline::CanCharacterInteractWithLadder(const AIDCharacter_Base* InCharacter, const bool bCheckEnabledState) const
{
	if ((!bCheckEnabledState || bEnabled) && CheckTeamFilter(InCharacter) && CheckOcclusionForCharacter(InCharacter))
	{
		const AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		if (InCharacter->GetActiveLadder() == this
			? IDGameState->BP_CanCharacterLeaveLadder(InCharacter, this)
			: IDGameState->BP_CanCharacterEnterLadder(InCharacter, this))
		{
			return true;
		}
	}
	return false;
}

bool ALadder_Spline::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const
{
	if (const AIDCharacter_Base* SourceCharacter = Cast<const AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		if (CanCharacterInteractWithLadder(SourceCharacter))
		{
			if (bEnabled)
			{
				OutInteractDuration = InteractDuration;
				return true;
			}
		}
	}
	return false;
}

bool ALadder_Spline::OnReceiveInteractFailed(TScriptInterface<IInteractInterface> InSourceInteractInterface) // IInteractInterface
{
	if (HasAuthority())
	{
		if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
		{
			NetMulticast_OnUseDisabled(SourceCharacter);
			return true;
		}
	}
	return false;
}

bool ALadder_Spline::OnReceiveInteractFinish(const bool bInWasCancelled)
{
	if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (CanCharacterInteractWithLadder(SourceCharacter))
		{
			if (!bInWasCancelled && HasAuthority())
			{
				if (SourceCharacter->GetActiveLadder() == this)
				{
					SourceCharacter->TryLeaveActiveLadder();
				}
				else
				{
					SourceCharacter->TryEnterLadder(this);
				}
				return true;
			}
		}
	}
	return false;
}

void ALadder_Spline::NetMulticast_OnUseDisabled_Implementation(AIDCharacter_Base* InUsedCharacter)
{
	OnUseDisabledDelegate.Broadcast(InUsedCharacter);
}

bool ALadder_Spline::CheckTeamFilter(const AIDCharacter_Base* InCharacter) const
{
	const FName& TeamName = InCharacter->GetTeamName();
	return TeamFilterArray.IsEmpty() || bFilterOnlyForTeams == TeamFilterArray.Contains(TeamName);
}
//~ End Interact

//~ Begin Ladder
bool ALadder_Spline::CheckOcclusionForCharacter_Implementation(const AIDCharacter_Base* InCharacter) const
{
	UCapsuleComponent* CapsuleComponent = InCharacter->GetCapsuleComponent();

	FVector StartLocation = CapsuleComponent->GetComponentLocation();
	FVector EndLocation = PathSplineComponent->FindLocationClosestToWorldLocation(StartLocation, ESplineCoordinateSpace::World);

	FVector TraceDirection = EndLocation - StartLocation;
	float DistanceSquared = TraceDirection.SizeSquared();
	TraceDirection.Normalize();

	float CheckRadius = CapsuleComponent->GetScaledCapsuleRadius() * 0.8f;

	if (DistanceSquared < CheckRadius * CheckRadius)
	{
		return true;
	}
	EndLocation -= TraceDirection * CheckRadius;

	FHitResult HitResult;
	return !UKismetSystemLibrary::SphereTraceSingleByProfile(GetWorld(), StartLocation, EndLocation, CheckRadius, CapsuleComponent->GetCollisionProfileName(), false, { const_cast<AIDCharacter_Base*>(InCharacter) }, EDrawDebugTrace::None/*EDrawDebugTrace::ForDuration*/, HitResult, false);
}

FVector ALadder_Spline::GetCharacterSplineLocation(const AIDCharacter_Base* InCharacter) const
{
	return PathSplineComponent->FindLocationClosestToWorldLocation(InCharacter->GetActorLocation(), ESplineCoordinateSpace::World);
}

bool ALadder_Spline::TryGetCharacterLeaveLocation(AIDCharacter_Base* InCharacter, FVector& OutLocation)/* const*/
{
	FVector CharacterOffset = FVector(0.0f, 0.0f, InCharacter->GetDefaultHalfHeight());
	FVector FeetLocation = InCharacter->GetBaseCMC()->GetActorFeetLocation();

	if (InCharacter->IsBotControlled())
	{
		check(HasAuthority());

		FVector StartPoint = CustomLinkComponent->GetStartPoint();
		FVector EndPoint = CustomLinkComponent->GetEndPoint();

		const float DistanceSquaredToLinkStart = (FeetLocation - StartPoint).SizeSquared();
		const float DistanceSquaredToLinkEnd = (FeetLocation - EndPoint).SizeSquared();

		const float MaxDistanceSquared = FMath::Square(CharacterCapsuleSize.Y + CharacterCapsuleSize.X);
		if (DistanceSquaredToLinkStart < MaxDistanceSquared || DistanceSquaredToLinkEnd < MaxDistanceSquared)
		{
			OutLocation = (DistanceSquaredToLinkStart < DistanceSquaredToLinkEnd ? StartPoint : EndPoint) + CharacterOffset;
			return true;
		}
	}
	else
	{
		FVector Velocity = InCharacter->GetVelocity();
		Velocity.Z = 0.0f;
		FVector LeaveLocation = InCharacter->GetActorLocation()
			+ (Velocity.SizeSquared() > UE_KINDA_SMALL_NUMBER ? Velocity.GetSafeNormal() : InCharacter->GetActorForwardVector())
			* CharacterCapsuleSize.X;
		LeaveLocation.Z += 5.0f;

		UCapsuleComponent* CapsuleComponent = InCharacter->GetCapsuleComponent();
		TArray<FOverlapResult> Overlaps;
		FCollisionQueryParams QueryParams = FCollisionQueryParams::DefaultQueryParam;
		QueryParams.bIgnoreBlocks = false;
		QueryParams.bIgnoreTouches = true;

		if (!GetWorld()->OverlapMultiByProfile(
			Overlaps,
			LeaveLocation,
			FQuat::Identity,
			CapsuleComponent->GetCollisionProfileName(),
			FCollisionShape::MakeCapsule(CapsuleComponent->GetScaledCapsuleRadius(), CapsuleComponent->GetScaledCapsuleHalfHeight()),
			QueryParams
		))
		{
			OutLocation = LeaveLocation;
			return true;
		}
	}
	return false;
}

FVector ALadder_Spline::GetLadderDirectionAtLocation(const FVector& InLocation)
{
	float CurrentKey = PathSplineComponent->FindInputKeyClosestToWorldLocation(InLocation);
	return PathSplineComponent->GetDirectionAtSplineInputKey(CurrentKey, ESplineCoordinateSpace::World);
}

FVector ALadder_Spline::GetLadderFrontAtLocation(const FVector& InLocation)
{
	float CurrentKey = PathSplineComponent->FindInputKeyClosestToWorldLocation(InLocation);
	return PathSplineComponent->GetUpVectorAtSplineInputKey(CurrentKey, ESplineCoordinateSpace::World);
}

FVector ALadder_Spline::GetVelocityMovedAlongLadderLocation(const FVector& InLocation, float InDeltaSeconds, FVector InVelocity, bool& bOutHitEnd)
{
	float CurrentKey = PathSplineComponent->FindInputKeyClosestToWorldLocation(InLocation);
	float CurrentDistance = PathSplineComponent->GetDistanceAlongSplineAtSplineInputKey(CurrentKey);

	FVector LadderUpDirection = PathSplineComponent->GetDirectionAtSplineInputKey(CurrentKey, ESplineCoordinateSpace::World);
	FVector VelocityDirection = InVelocity.GetSafeNormal();

	float VelocityDirectionMul = VelocityDirection | LadderUpDirection;

	if (ClimbAngleSpeedMulCurve)
	{
		VelocityDirectionMul = ClimbAngleSpeedMulCurve->GetFloatValue(VelocityDirectionMul);
	}
	float DeltaDistance = InVelocity.Size() * VelocityDirectionMul * ClimbSpeedMul * InDeltaSeconds;

	if ((CurrentKey == 0.0f && DeltaDistance < 0.0f) || (CurrentKey == LadderSplineKeyMax && DeltaDistance > 0.0f))
	{
		bOutHitEnd = true;
	}
	return PathSplineComponent->GetLocationAtDistanceAlongSpline(CurrentDistance + DeltaDistance, ESplineCoordinateSpace::World);
}

void ALadder_Spline::NotifyActorBeginOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorBeginOverlap(InOtherActor);

	if (HasAuthority())
	{
		if (AIDCharacter_Base* OverlappingCharacter = Cast<AIDCharacter_Base>(InOtherActor))
		{
			OverlappingCharacter->TryEnterLadder(this);
		}
	}
}

void ALadder_Spline::NotifyActorEndOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorEndOverlap(InOtherActor);

	
}

void ALadder_Spline::OnUpdateSplineData()
{
	LadderSplineKeyMax = (float)PathSplineComponent->GetNumberOfSplineSegments();

#if WITH_EDITORONLY_DATA
	DebugCapsulePosition = FMath::Min(DebugCapsulePosition, LadderSplineKeyMax);
#endif // WITH_EDITORONLY_DATA
}
//~ End Ladder

//~ Begin AI
bool ALadder_Spline::GetNavigationLinksClasses(TArray<TSubclassOf<UNavLinkDefinition>>& OutClasses) const
{
	return false;
}

bool ALadder_Spline::GetNavigationLinksArray(TArray<FNavigationLink>& OutLinks, TArray<FNavigationSegmentLink>& OutSegments) const
{
	const bool bIsSmartLinkActive = (CustomLinkComponent && CustomLinkComponent->IsNavigationRelevant());
	if (bIsSmartLinkActive)
	{
		OutLinks.Add(CustomLinkComponent->GetLinkModifier());
	}
	return bIsSmartLinkActive;
}

void ALadder_Spline::ResumePathFollowing(AController* InController)
{
	if (InController == nullptr)
	{
		return;
	}
	if (UPathFollowingComponent* PathFollowingComponent = InController->FindComponentByClass<UPathFollowingComponent>())
	{
		PathFollowingComponent->FinishUsingCustomLink(CustomLinkComponent);
	}
}

void ALadder_Spline::UpdateLadderMovementDirectionForAI(AIDCharacter_Base* InControlledCharacter)
{
	if (UIDCMC_Base* BaseCMC = InControlledCharacter->GetBaseCMC())
	{
		FVector StartPoint = CustomLinkComponent->GetStartPoint();
		FVector EndPoint = CustomLinkComponent->GetEndPoint();
		FVector FeetLocation = InControlledCharacter->GetBaseCMC()->GetActorFeetLocation();

		const float DistanceSquaredToLinkStart = (FeetLocation - StartPoint).SizeSquared();
		const float DistanceSquaredToLinkEnd = (FeetLocation - EndPoint).SizeSquared();

		BaseCMC->SetLadderMovementDirectionForAI(DistanceSquaredToLinkStart < DistanceSquaredToLinkEnd);
	}
}

bool ALadder_Spline::CustomLinkFilter(const UIDNavLinkCustomComponent* InLinkComponent, const UObject* InQuerier) const
{
	const AIDCharacter_Base* BaseCharacter = nullptr;

	if (const AAIController* QuerierController = Cast<const AAIController>(InQuerier))
	{
		BaseCharacter = QuerierController->GetPawn<const AIDCharacter_Base>();
	}
	else
	{
		BaseCharacter = Cast<const AIDCharacter_Base>(InQuerier);
	}
	return BaseCharacter ? CanCharacterInteractWithLadder(BaseCharacter) : false;
}

void ALadder_Spline::NotifyCustomLinkReached(UNavLinkCustomComponent* InLinkComponent, UObject* InPathingAgent, const FVector& InDestinationPoint)
{
	if (UPathFollowingComponent* PathFollowingComponent = Cast<UPathFollowingComponent>(InPathingAgent))
	{
		if (AController* PathingController = Cast<AController>(PathFollowingComponent->GetOwner()))
		{
			if (AIDCharacter_Base* PathingCharacter = PathingController->GetPawn<AIDCharacter_Base>())
			{
				PathingCharacter->TryEnterLadder(this);
			}
		}
	}
}

void ALadder_Spline::NotifyCustomLinkFinished(UIDNavLinkCustomComponent* InLinkComponent, UObject* InPathingAgent)
{
	if (UPathFollowingComponent* PathFollowingComponent = Cast<UPathFollowingComponent>(InPathingAgent))
	{
		if (AController* PathingController = Cast<AController>(PathFollowingComponent->GetOwner()))
		{
			if (AIDCharacter_Base* PathingCharacter = PathingController->GetPawn<AIDCharacter_Base>())
			{
				if (PathingCharacter->GetActiveLadder() == this)
				{
					PathingCharacter->TryLeaveActiveLadder();
				}
			}
		}
	}
}
//~ End AI

//~ Begin Debug
#if WITH_EDITORONLY_DATA
void ALadder_Spline::DebugCapsuleTraceTick()
{
	constexpr float TickInterval = 0.2f;

	DebugCapsuleTrace(TickInterval);
	GetWorldTimerManager().SetTimer(DebugCapsuleTraceTimerHandle, this, &ALadder_Spline::DebugCapsuleTraceTick, TickInterval, false);
}

void ALadder_Spline::DebugCapsuleTrace(float InDuration)
{
	if (bShowDebugCapsule && GetWorld() && !GetWorld()->IsGameWorld())
	{
		FVector DrawLocation = PathSplineComponent->GetLocationAtSplineInputKey(DebugCapsulePosition, ESplineCoordinateSpace::World);

		TArray<FHitResult> DebugHitResults;
		UKismetSystemLibrary::CapsuleTraceMultiForObjects(GetWorld(), DrawLocation, DrawLocation, CharacterCapsuleSize.X, CharacterCapsuleSize.Y, DebugCollisionObjectTypes, true, TArray<AActor*>(), EDrawDebugTrace::ForDuration, DebugHitResults, false, FLinearColor::Green, FLinearColor::Red, InDuration);
	}
}
#endif // WITH_EDITORONLY_DATA
//~ End Debug
