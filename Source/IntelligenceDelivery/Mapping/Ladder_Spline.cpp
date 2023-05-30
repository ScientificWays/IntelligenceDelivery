// Scientific Ways

#include "Mapping/Ladder_Spline.h"

#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Mapping/IDSplineComponent.h"

ALadder_Spline::ALadder_Spline(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")))
{
	SetHidden(false);
	PrimaryActorTick.bCanEverTick = false;

	bNetLoadOnClient = true;
	bReplicates = true;
	NetUpdateFrequency = 1.0f;

	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	RootComponent->Mobility = EComponentMobility::Movable;

	TriggerComponent = CreateDefaultSubobject<UBoxComponent>("TriggerComponent");
	TriggerComponent->SetCollisionProfileName(TEXT("Ladder"));
	TriggerComponent->Mobility = EComponentMobility::Movable;
	TriggerComponent->SetupAttachment(RootComponent);

	PathSplineComponent = CreateDefaultSubobject<UIDSplineComponent>(TEXT("PathSplineComponent"));
	PathSplineComponent->Mobility = EComponentMobility::Movable;
	PathSplineComponent->SetupAttachment(RootComponent);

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
	DebugCapsuleSize = { 30.0f, 90.0f };
	DebugCapsulePosition = 0.0f;
	DebugObjectTypes = { ObjectTypeQuery_WorldStatic, ObjectTypeQuery_WorldDynamic };
#endif // WITH_EDITORONLY_DATA

	InteractDuration = 0.0f;
}

//~ Begin Editor
#if WITH_EDITOR
void ALadder_Spline::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ALadder_Spline, bShowDebugCapsule))
		{
			GetWorldTimerManager().ClearTimer(DebugCapsuleTraceTimerHandle);

			if (bShowDebugCapsule)
			{
				DebugCapsuleTraceTimerHandle = GetWorldTimerManager().SetTimerForNextTick(this, &ALadder_Spline::DebugCapsuleTraceTick);
			}
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ALadder_Spline, DebugCapsulePosition))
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

	DebugCapsuleTrace();
}

void ALadder_Spline::BeginPlay() // AActor
{
	Super::BeginPlay();

	OnUpdateSplineData();

	LadderOverlapDelegate.BindUFunction(this, TEXT("OnLadderOverlapCallback"));
	OnActorBeginOverlap.Add(LadderOverlapDelegate);
}
//~ End Initialize

//~ Begin Interact
bool ALadder_Spline::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		if (SourceCharacter->GetActiveLadder() == this
			? IDGameState->K2_CanCharacterLeaveLadder(SourceCharacter, this)
			: IDGameState->K2_CanCharacterEnterLadder(SourceCharacter, this))
		{
			if (bEnabled)
			{
				OutInteractDuration = InteractDuration;
				return true;
			}
			else
			{
				MulticastOnUseDisabled();
			}
		}
	}
	return false;
}

bool ALadder_Spline::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bWasCancelled && bEnabled)
		{
			if (SourceCharacter->GetActiveLadder() == this)
			{
				SourceCharacter->TryLeaveLadder();
			}
			else
			{
				SourceCharacter->TryEnterLadder(this);
			}
		}
		return true;
	}
	return false;
}

void ALadder_Spline::MulticastOnUseDisabled_Implementation()
{
	OnUseDisabledDelegate.Broadcast();
}

void ALadder_Spline::OnLadderOverlapCallback(AActor* InOverlappedActor, AActor* InOtherActor)
{
	if (AIDCharacter_Base* SampleCharacter = Cast<AIDCharacter_Base>(InOtherActor))
	{
		if (SampleCharacter->GetActiveLadder() == nullptr)
		{
			SampleCharacter->TryEnterLadder(this);
		}
	}
}
//~ End Interact

//~ Begin Ladder
bool ALadder_Spline::CheckOcclusionForCharacter_Implementation(AIDCharacter_Base* InCharacter) const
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
		return false;
	}
	EndLocation -= TraceDirection * CheckRadius;

	FHitResult HitResult;
	return UKismetSystemLibrary::SphereTraceSingleByProfile(GetWorld(), StartLocation, EndLocation, CheckRadius, CapsuleComponent->GetCollisionProfileName(), false, { InCharacter }, EDrawDebugTrace::ForDuration, HitResult, false);
}

FVector ALadder_Spline::GetCharacterSplineLocation(AIDCharacter_Base* InCharacter) const
{
	return PathSplineComponent->FindLocationClosestToWorldLocation(InCharacter->GetActorLocation(), ESplineCoordinateSpace::World);
}

FVector ALadder_Spline::ProcessCharacterLocation(AIDCharacter_Base* InCharacter, float InDeltaTime, float InForwardVelocity, float InRightVelocity)
{
	float CurrentKey = PathSplineComponent->FindInputKeyClosestToWorldLocation(InCharacter->GetCapsuleComponent()->GetComponentLocation());

	float CurrentDistance = PathSplineComponent->GetDistanceAlongSplineAtSplineInputKey(CurrentKey);

	FVector LadderForwardDirection = PathSplineComponent->GetDirectionAtSplineInputKey(CurrentKey, ESplineCoordinateSpace::World);
	FVector CharacterForwardDirection = InCharacter->GetViewRotation().Vector();

	float RelativeForwardValueMultiplier = FMath::Clamp((FVector::DotProduct(CharacterForwardDirection, LadderForwardDirection) + 0.5f) * 4.0f, -1.0f, 1.0f);
	float RelativeForwardVelocity = RelativeForwardValueMultiplier * InForwardVelocity;

	if ((CurrentKey == 0.0f && RelativeForwardVelocity < 0.0f) || (CurrentKey == LadderSplineKeyMax && RelativeForwardVelocity > 0.0f))
	{
		InCharacter->OnHitLadderEndDelegate.Broadcast();
	}
	return PathSplineComponent->GetLocationAtDistanceAlongSpline(CurrentDistance + RelativeForwardVelocity * InDeltaTime, ESplineCoordinateSpace::World);
}

void ALadder_Spline::OnUpdateSplineData()
{
	LadderSplineKeyMax = (float)PathSplineComponent->GetNumberOfSplineSegments();

	DebugCapsulePosition = FMath::Min(DebugCapsulePosition, LadderSplineKeyMax);
}
//~ End Ladder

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
		UKismetSystemLibrary::CapsuleTraceMultiForObjects(GetWorld(), DrawLocation, DrawLocation, DebugCapsuleSize.X, DebugCapsuleSize.Y, DebugObjectTypes, true, TArray<AActor*>(), EDrawDebugTrace::ForDuration, DebugHitResults, false, FLinearColor::Green, FLinearColor::Red, InDuration);
	}
}
#endif // WITH_EDITORONLY_DATA
//~ End Debug
