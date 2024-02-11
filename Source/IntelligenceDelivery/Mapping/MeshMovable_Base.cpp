// Scientific Ways

#include "Mapping/MeshMovable_Base.h"

#include "Framework/IDGameState.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

AMeshMovable_Base::AMeshMovable_Base(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	SetHidden(false);

	bNetLoadOnClient = true;
	bReplicates = true;
	NetUpdateFrequency = 10.0f;
	MinNetUpdateFrequency = 10.0f;
	SetReplicatingMovement(true);

	RootComponent->Mobility = EComponentMobility::Movable;

	PivotComponent = CreateDefaultSubobject<USceneComponent>(TEXT("PivotComponent"));
	PivotComponent->Mobility = EComponentMobility::Movable;
	PivotComponent->SetupAttachment(RootComponent);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->bRenderCustomDepth = false;
	StaticMeshComponent->CustomDepthStencilValue = 8;
	StaticMeshComponent->Mobility = EComponentMobility::Movable;
	StaticMeshComponent->bUseDefaultCollision = true;
	StaticMeshComponent->SetCanEverAffectNavigation(true);
	StaticMeshComponent->SetupAttachment(PivotComponent);

	bReplicates = true;

	bEnableAutoLODGeneration = false;

	NetUpdateFrequency = 10.0f;

#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet())
	{
		if (ArrowComponent)
		{
			ArrowComponent->SetupAttachment(RootComponent);
			ArrowComponent->ArrowColor = FColor(255, 255, 0, 255);
		}
	}
	bIsSpatiallyLoaded = false;
#endif // WITH_EDITORONLY_DATA

	InteractDuration = 0.2f;

	StopFractionArray = { 0.0f, 1.0f };
}

//~ Begin Editor
#if WITH_EDITOR
void AMeshMovable_Base::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, StopFractionArray))
		{
			StopFractionArray.AddUnique(0.0f);
			StopFractionArray.AddUnique(1.0f);
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AMeshMovable_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Move
	DOREPLIFETIME(ThisClass, CurrentFraction);
	DOREPLIFETIME(ThisClass, bIsMoving);
//~ End Move

//~ Begin Lock
	DOREPLIFETIME(ThisClass, bIsLocked);
//~ End Lock
}

void AMeshMovable_Base::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	if (HasAuthority())
	{
		CurrentFraction_Linear = CurrentFraction;
		SetCurrentFraction(CurrentFraction);
	}
}

void AMeshMovable_Base::BeginPlay() // AActor
{
	Super::BeginPlay();

	CurrentFraction_Linear = CurrentFraction;
	PrepareStopFractionArray();
}
//~ End Initialize

//~ Begin Tick
void AMeshMovable_Base::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);

	if (IsMoving())
	{
		MoveTick(InDeltaSeconds);
	}
	else
	{
		SetActorTickEnabled(false);
	}
}
//~ End Tick

//~ Begin Interact
bool AMeshMovable_Base::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const // IInteractInterface
{
	if (bInteractable)
	{
		if (const AIDCharacter_Base* SourceCharacter = Cast<const AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
		{
			AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
			check(IDGameState);

			if (IDGameState->BP_CanCharacterUseMovableMesh(SourceCharacter, this))
			{
				if (!bIsLocked)
				{
					OutInteractDuration = InteractDuration;
					return true;
				}
			}
		}
	}
	return false;
}

bool AMeshMovable_Base::OnReceiveInteractFailed(TScriptInterface<IInteractInterface> InSourceInteractInterface) // IInteractInterface
{
	if (HasAuthority())
	{
		if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
		{
			NetMulticast_OnUseLocked(SourceCharacter);
			return true;
		}
	}
	return false;
}

bool AMeshMovable_Base::OnReceiveInteractFinish(const bool bInWasCancelled) // IInteractInterface
{
	if (bInteractable)
	{
		if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
		{
			if (HasAuthority() && !bInWasCancelled)
			{
				ToggleMove(GetInteractStartMoveDirection());
			}
			return true;
		}
	}
	return false;
}
//~ End Interact

//~ Begin Focus
void AMeshMovable_Base::OnReceiveLocalFocus() // IInteractInterface
{
	StaticMeshComponent->SetRenderCustomDepth(true);
}

void AMeshMovable_Base::OnLostLocalFocus() // IInteractInterface
{
	StaticMeshComponent->SetRenderCustomDepth(false);
}
//~ End Focus

//~ Begin Move
void AMeshMovable_Base::StartMove(const EMoveDirection InMoveDirection)
{
	check(HasAuthority());

	if (bIsLocked)
	{
		NetMulticast_OnUseLocked();
		return;
	}
	if (AllowedMoveDirection != EMoveDirection::Any && InMoveDirection != AllowedMoveDirection)
	{
		return;
	}
	const bool bStartMoveForward = InMoveDirection != EMoveDirection::Backward;

	if (bIsMoving && bStartMoveForward == bMoveForward)
	{
		return;
	}
	if (bStartMoveForward && CurrentFraction_Linear == 1.0f)
	{
		return;
	}
	if (!bStartMoveForward && CurrentFraction_Linear == 0.0f)
	{
		return;
	}
	TargetFraction = UFrameworkFunctionLibrary::RoundFloatBySortedFloatArray(StopFractionArray, CurrentFraction_Linear, bStartMoveForward);
	
	SetIsMoving(true);

	bMoveForward = bStartMoveForward;
	SetActorTickEnabled(true);
}

void AMeshMovable_Base::StopMove()
{
	check(HasAuthority());

	if (!bIsMoving)
	{
		return;
	}
	SetIsMoving(false);
	SetActorTickEnabled(false);
}

void AMeshMovable_Base::ToggleMove(const EMoveDirection InStartMoveDirection)
{
	check(HasAuthority());

	if (bIsMoving)
	{
		StopMove();
	}
	else
	{
		StartMove(InStartMoveDirection);
	}
}

void AMeshMovable_Base::BP_SetCurrentFraction_Linear(float InFraction, const bool bSweep, FHitResult& OutSweepHitResult)
{
	CurrentFraction_Linear = InFraction;

	SetCurrentFraction(CurrentFraction_Linear, bSweep, bSweep ? &OutSweepHitResult : nullptr);
}

void AMeshMovable_Base::SetAllowedMoveDirection(EMoveDirection InAllowedMoveDirection, const bool bUpdateMove)
{
	check(HasAuthority());

	AllowedMoveDirection = InAllowedMoveDirection;

	if (bUpdateMove)
	{
		if (bIsMoving && AllowedMoveDirection != EMoveDirection::Any)
		{
			StartMove();
		}
	}
}

void AMeshMovable_Base::SetStopFractionArray(const TArray<float>& InArray)
{
	StopFractionArray = InArray;
	PrepareStopFractionArray();
}

EMoveDirection AMeshMovable_Base::GetInteractStartMoveDirection()
{
	if (CurrentFraction_Linear == 0.0f)
	{
		return EMoveDirection::Forward;
	}
	else if (CurrentFraction_Linear == 1.0f)
	{
		return EMoveDirection::Backward;
	}
	else
	{
		return EMoveDirection::Any;
	}
}

void AMeshMovable_Base::PrepareStopFractionArray()
{
	TSet<float> StopFractionSet = TSet<float>(StopFractionArray);
	StopFractionArray = StopFractionSet.Array();
	StopFractionArray.Sort();
}

void AMeshMovable_Base::SetCurrentFraction(float InFraction, const bool bSweep, FHitResult* OutSweepHitResult)
{
	check(HasAuthority());

	CurrentFraction = FractionRemapCurve ? FractionRemapCurve->GetFloatValue(InFraction) : InFraction;
	UpdatePivotTransform(bSweep, OutSweepHitResult);

	ForceNetUpdate();
}

void AMeshMovable_Base::MoveTick(float InDeltaSeconds)
{
	check(HasAuthority());

	if (!bIsMoving)
	{
		return;
	}
	float DeltaFraction = InDeltaSeconds / MoveTime;

	if (!bMoveForward)
	{
		DeltaFraction = -DeltaFraction;
	}
	CurrentFraction_Linear += DeltaFraction;

	if (bMoveForward ? (CurrentFraction_Linear > TargetFraction) : (CurrentFraction_Linear < TargetFraction))
	{
		CurrentFraction_Linear = TargetFraction;
		SetCurrentFraction(CurrentFraction_Linear);

		StopMove();
	}
	else
	{
		FHitResult MoveHitResult;
		SetCurrentFraction(CurrentFraction_Linear, bStopIfBlocked, &MoveHitResult);

		if (bStopIfBlocked && MoveHitResult.bBlockingHit)
		{
			return;
		}
	}
}

void AMeshMovable_Base::SetIsMoving(const bool bNewIsMoving)
{
	if (bIsMoving == bNewIsMoving)
	{
		return;
	}
	bIsMoving = bNewIsMoving;

	if (bIsMoving)
	{
		OnStartDelegate.Broadcast();
	}
	else
	{
		OnStopDelegate.Broadcast();
	}
}

void AMeshMovable_Base::OnRep_CurrentFraction()
{
	UpdatePivotTransform();
}

void AMeshMovable_Base::OnRep_IsMoving()
{
	SetIsMoving(bIsMoving);
}
//~ End Move

//~ Begin Lock
void AMeshMovable_Base::Lock()
{
	check(HasAuthority());

	SetIsLocked(true);
}

void AMeshMovable_Base::UnLock()
{
	check(HasAuthority());

	SetIsLocked(false);
}

void AMeshMovable_Base::SetIsLocked(const bool bNewIsLocked)
{
	if (bIsLocked == bNewIsLocked)
	{
		return;
	}
	bIsLocked = bNewIsLocked;

	if (bIsLocked)
	{
		OnLockDelegate.Broadcast();
	}
	else
	{
		OnUnLockDelegate.Broadcast();
	}
}

void AMeshMovable_Base::NetMulticast_OnUseLocked_Implementation(AIDCharacter_Base* InUsedCharacter)
{
	OnUseLockedDelegate.Broadcast(InUsedCharacter);
}

void AMeshMovable_Base::OnRep_IsLocked()
{
	SetIsLocked(bIsLocked);
}
//~ End Lock
