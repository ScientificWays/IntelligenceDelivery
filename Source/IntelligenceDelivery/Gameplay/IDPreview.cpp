// Scientific Ways

#include "Gameplay/IDPreview.h"

#include "Gameplay/GameplayFunctionLibrary.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDAbilitySystemGlobals.h"

#include "Net/Core/PushModel/PushModel.h"

AIDPreview::AIDPreview()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	BoundsComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoundsComponent"));
	BoundsComponent->SetBoxExtent({ 32.0f, 32.0f, 32.0f });
	BoundsComponent->SetCollisionProfileName(TEXT("Preview"));
	BoundsComponent->SetupAttachment(RootComponent);

	bReplicates = true;
	bOnlyRelevantToOwner = true;
	SetReplicatingMovement(false);

	bInFrontPlacement = false;
	bUsingControllerYaw = true;

	MaxEmplaceDistance = 500.0f;
	SetValidFloorAngle(45.0f);
	bCanBePlaced = true; // Set to true to show valid state in editor
}

//~ Begin Editor
#if WITH_EDITOR
void AIDPreview::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, PreviewMeshMaterial))
		{
			UpdateCanBePlacedState();
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, ValidFloorAngle))
		{
			SetValidFloorAngle(ValidFloorAngle);
			UpdatePreviewState();
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Replication
void AIDPreview::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams SharedParams;
	SharedParams.bIsPushBased = true;

	DOREPLIFETIME_WITH_PARAMS_FAST(ThisClass, PreviewTransform, SharedParams);
	DOREPLIFETIME_WITH_PARAMS_FAST(ThisClass, bCanBePlaced, SharedParams);
}
//~ End Replication

//~ Begin Initialize
void AIDPreview::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	UpdateCanBePlacedState();
}

void AIDPreview::BeginPlay() // AActor
{
	Super::BeginPlay();

	check(GetInstigator());
	InFrontTraceDownDistance = GetInstigator()->GetDefaultHalfHeight() * 2.0f;

	GetWorldTimerManager().SetTimer(UpdatePreviewStateHandle, this, &AIDPreview::UpdatePreviewState, 0.1f, true);
	bCanBePlaced = false; // Set to false from constructor's true value

	UpdatePreviewState();
	SetActorTransform(PreviewTransform);

	UpdateCanBePlacedState();
}

void AIDPreview::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	GetWorldTimerManager().ClearTimer(UpdatePreviewStateHandle);
	Super::EndPlay(InReason);
}
//~ End Initialize

//~ Begin Tick
void AIDPreview::Tick(float InDeltaSeconds)
{
	Super::Tick(InDeltaSeconds);

	PreviewTransformLerp(InDeltaSeconds);
}

void AIDPreview::PreviewTransformLerp(float InDeltaSeconds)
{
	FTransform LerpTransform;
	LerpTransform.Blend(GetActorTransform(), PreviewTransform, 5.0f * InDeltaSeconds);
	SetActorTransform(LerpTransform);
}
//~ End Tick

//~ Begin Transform
void AIDPreview::UpdatePreviewState()
{
	check(GetInstigator());

	FRotator TraceRotation = GetInstigator()->GetBaseAimRotation();
	FVector TraceStart = GetInstigator()->GetPawnViewLocation();
	FVector TraceEnd = TraceStart;

	if (bInFrontPlacement)
	{
		TraceRotation.Pitch = 0.0f;
		TraceEnd += TraceRotation.Vector() * MaxEmplaceDistance - FVector(0.0f, 0.0f, InFrontTraceDownDistance);
	}
	else
	{
		TraceEnd += TraceRotation.Vector() * MaxEmplaceDistance;
	}
	EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::None;
	FHitResult TraceHitResult;

	const bool bBlockingHit = UKismetSystemLibrary::SphereTraceSingle(this, TraceStart, TraceEnd, 32.0f, TraceTypeQuery_Interact, false, { this, GetInstigator() }, DrawDebugTraceType, TraceHitResult, true, FLinearColor::Yellow, FLinearColor::Green, 1.0f);
	FQuat OutQuat = FQuat(FRotator(0.0f, bUsingControllerYaw ? TraceRotation.Yaw : 0.0f, 0.0f) + PreviewRotationOffset);

	FVector OutLocation = TraceEnd;
	bool bPreviewOverlap = false;

	if (bBlockingHit)
	{
		//const bool bNormalX = FVector::DotProduct(TraceHitResult.ImpactNormal, FVector::ForwardVector) > 0.5f;
		//const FVector& RotatedNormal = (bNormalX ? FRotator(-90.0f, 0.0f, 0.0f) : FRotator(0.0f, 0.0f, 90.0f)).RotateVector(TraceHitResult.ImpactNormal);

		const FQuat& NormalQuat = TraceHitResult.ImpactNormal.ToOrientationQuat();
		const FQuat& RotatedNormalQuat = NormalQuat * FQuat(FRotator(-90.0f, 0.0f, 0.0f));

		OutQuat = RotatedNormalQuat * OutQuat;
		OutLocation = TraceHitResult.ImpactPoint + TraceHitResult.ImpactNormal;

		//DrawDebugLine(GetWorld(), OutLocation, OutLocation + RotatedNormalQuat.Vector() * 50.0f, FColor::Green, false, 15.0f);

		TSet<UPrimitiveComponent*> OverlappingComponentSet;
		BoundsComponent->GetOverlappingComponents(OverlappingComponentSet);
		bPreviewOverlap = !OverlappingComponentSet.IsEmpty();
	}
	PreviewTransform = FTransform(OutQuat, OutLocation);
	MARK_PROPERTY_DIRTY_FROM_NAME(ThisClass, PreviewTransform, this);

	const bool bOldCanBePlaced = bCanBePlaced;
	bCanBePlaced = bBlockingHit && !bPreviewOverlap && FVector::DotProduct(TraceHitResult.ImpactNormal, FVector::UpVector) > ValidFloorZ;

	if (HasAuthority())
	{
		if (bCanBePlaced != bOldCanBePlaced)
		{
			UpdateCanBePlacedState();
			MARK_PROPERTY_DIRTY_FROM_NAME(ThisClass, bCanBePlaced, this);
		}
	}
}
//~ End Transform

//~ Begin Offset
//~ End Offset

//~ Begin Conditions
void AIDPreview::SetValidFloorAngle(float InValidFloorAngle)
{
	ValidFloorAngle = FMath::Clamp(InValidFloorAngle, 0.0f, 90.0f);
	ValidFloorZ = FMath::Cos(FMath::DegreesToRadians(ValidFloorAngle));
}

void AIDPreview::SetValidFloorZ(float InValidFloorZ)
{
	ValidFloorZ = FMath::Clamp(InValidFloorZ, 0.0f, 1.0f);
	ValidFloorAngle = FMath::RadiansToDegrees(FMath::Acos(ValidFloorZ));
}
//~ End Conditions

//~ Begin State
void AIDPreview::UpdateCanBePlacedState()
{
	UMaterialInterface* NewMaterial = bCanBePlaced ? PreviewMeshMaterial : PreviewBlockedMeshMaterial;
	UGameplayFunctionLibrary::SetActorAllMaterials(this, NewMaterial);

	if (UIDASC_Base* OwnerASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(GetInstigator()))
	{
		OwnerASC->OnPreviewActorStateChanged.Broadcast();
	}
}

void AIDPreview::OnRep_CanBePlaced()
{
	UpdateCanBePlacedState();
}
//~ End State
