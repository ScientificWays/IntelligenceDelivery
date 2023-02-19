// Scientific Ways

#include "Mapping/MeshMovable_Base.h"

#include "Framework/IDGameMode.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Interfaces/CharacterInterface.h"

AMeshMovable_Base::AMeshMovable_Base(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")))
{
	SetHidden(false);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Movable;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->bRenderCustomDepth = false;
	StaticMeshComponent->CustomDepthStencilValue = 8;
	StaticMeshComponent->Mobility = EComponentMobility::Movable;
	StaticMeshComponent->bUseDefaultCollision = true;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetupAttachment(RootComponent);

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

	StopFractionSet = { 1.0f };
}

//~ Begin Editor
#if WITH_EDITOR
void AMeshMovable_Base::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AMeshMovable_Base, StopFractionSet))
		{
			StopFractionSet.Add(1.0f);
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AMeshMovable_Base::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	SetMeshPositionFraction(StartFraction, false);
}

void AMeshMovable_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Move
	DOREPLIFETIME(AMeshMovable_Base, CurrentFraction);
	DOREPLIFETIME(AMeshMovable_Base, bIsMoving);
//~ End Move
}

void AMeshMovable_Base::BeginPlay() // AActor
{
	Super::BeginPlay();

	StopFractionSet.Add(0.0f);
}
//~ End Initialize

//~ Begin Interact
bool AMeshMovable_Base::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (bInteractable)
	{
		if (TScriptInterface<ICharacterInterface> SourceCharacterInterface = InSourceInteractInterface.GetObject())
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

			check(IDGameMode);

			if (IDGameMode->K2_CanCharacterUseMovableMesh(SourceCharacterInterface, this))
			{
				OutInteractDuration = InteractDuration;

				return true;
			}
		}
	}
	return false;
}

bool AMeshMovable_Base::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (bInteractable)
	{
		if (TScriptInterface<ICharacterInterface> UsingCharacterInterface = NativeInteractData.SourceActor)
		{
			if (!bWasCancelled)
			{
				ToggleMove(GetInteractStartMoveDirection());
			}
			return true;
		}
	}
	return false;
}

void AMeshMovable_Base::OnReceiveLocalFocus() // IInteractInterface
{
	StaticMeshComponent->SetRenderCustomDepth(true);
}

void AMeshMovable_Base::OnLostLocalFocus() // IInteractInterface
{
	StaticMeshComponent->SetRenderCustomDepth(false);
}
//~ End Interact

//~ Begin Move
void AMeshMovable_Base::StartMove(const EMoveDirection InMoveDirection)
{
	check(HasAuthority());

	if (AllowedMoveDirection != EMoveDirection::Any && InMoveDirection != AllowedMoveDirection)
	{
		return;
	}
	const bool bStartMoveForward = InMoveDirection != EMoveDirection::Backward;

	if (bIsMoving && bStartMoveForward == bMoveForward)
	{
		return;
	}
	if (bStartMoveForward && CurrentFraction == 1.0f)
	{
		return;
	}
	if (!bStartMoveForward && CurrentFraction == 0.0f)
	{
		return;
	}
	TArray<float> StopFractionSortedArray = StopFractionSet.Array();

	StopFractionSortedArray.Sort();

	TargetFraction = UFrameworkFunctionLibrary::RoundFloatBySortedFloatArray(StopFractionSortedArray, CurrentFraction, bStartMoveForward);
	
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	LastTickTime = TimeSeconds;

	SetIsMoving(true);

	bMoveForward = bStartMoveForward;

	if (!MoveTickTimerHandle.IsValid())
	{
		MoveTick();
	}
}

void AMeshMovable_Base::StopMove()
{
	check(HasAuthority());

	if (!bIsMoving)
	{
		return;
	}
	SetIsMoving(false);

	GetWorldTimerManager().ClearTimer(MoveTickTimerHandle);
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

void AMeshMovable_Base::K2_SetMeshPositionFraction(float InFraction, const bool bSweep, FHitResult& OutSweepHitResult)
{
	SetMeshPositionFraction(InFraction, bSweep, bSweep ? &OutSweepHitResult : nullptr);
}

void AMeshMovable_Base::SetMeshPositionFraction(float InFraction, const bool bSweep, FHitResult* OutSweepHitResult)
{
	check(HasAuthority());

	CurrentFraction = InFraction;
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

EMoveDirection AMeshMovable_Base::GetInteractStartMoveDirection()
{
	if (CurrentFraction == 0.0f)
	{
		return EMoveDirection::Forward;
	}
	else if (CurrentFraction == 1.0f)
	{
		return EMoveDirection::Backward;
	}
	else
	{
		return EMoveDirection::Any;
	}
}

void AMeshMovable_Base::MoveTick()
{
	check(HasAuthority());

	if (!bIsMoving)
	{
		return;
	}
	float TimeSeconds = GetWorld()->GetTimeSeconds();

	float DeltaTime = TimeSeconds - LastTickTime;

	float DeltaFraction = DeltaTime / MoveTime;

	if (!bMoveForward)
	{
		DeltaFraction = -DeltaFraction;
	}
	CurrentFraction += DeltaFraction;

	if (bMoveForward ? (CurrentFraction > TargetFraction) : (CurrentFraction < TargetFraction))
	{
		CurrentFraction = TargetFraction;

		SetMeshPositionFraction(CurrentFraction);

		StopMove();
	}
	else
	{
		FHitResult MoveHitResult;

		SetMeshPositionFraction(CurrentFraction, bStopIfBlocked, &MoveHitResult);

		if (bStopIfBlocked && MoveHitResult.bBlockingHit)
		{
			return;
		}
		MoveTickTimerHandle = GetWorldTimerManager().SetTimerForNextTick(this, &AMeshMovable_Base::MoveTick);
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
	SetMeshPositionFraction(CurrentFraction);
}

void AMeshMovable_Base::OnRep_IsMoving()
{
	SetIsMoving(bIsMoving);
}
//~ End Move
