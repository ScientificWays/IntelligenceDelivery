// Scientific Ways

#include "Gameplay/IDPreview.h"

#include "Gameplay/GameplayFunctionLibrary.h"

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

	bUsingControllerYaw = true;

	MaxEmplaceDistance = 500.0f;
	SetValidFloorAngle(45.0f);
	bCanBePlaced = true;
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

	DOREPLIFETIME(ThisClass, PreviewTransform);
	DOREPLIFETIME(ThisClass, bCanBePlaced);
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

	OwnerPawn = GetOwner<APawn>();
	check(OwnerPawn);

	GetWorldTimerManager().SetTimer(UpdatePreviewStateHandle, this, &AIDPreview::UpdatePreviewState, 0.1f, true);
	bCanBePlaced = false;

	UpdatePreviewState();
	SetActorTransform(PreviewTransform);

	UpdateCanBePlacedState();
}

void AIDPreview::Destroyed() // AActor
{
	GetWorldTimerManager().ClearTimer(UpdatePreviewStateHandle);

	Super::Destroyed();
}
//~ End Initialize

//~ Begin Tick
void AIDPreview::Tick(float InDeltaTime)
{
	Super::Tick(InDeltaTime);

	PreviewTransformLerp(InDeltaTime);
}

void AIDPreview::PreviewTransformLerp(float InDeltaTime)
{
	FTransform LerpTransform;
	LerpTransform.Blend(GetActorTransform(), PreviewTransform, 5.0f * InDeltaTime);
	SetActorTransform(LerpTransform);
}
//~ End Tick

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
void AIDPreview::UpdatePreviewState()
{
	check(OwnerPawn);

	bool bNewCanBePlaced = false;
	UGameplayFunctionLibrary::GetPreviewActorTransform(this, OwnerPawn, MaxEmplaceDistance, ValidFloorZ, TraceTypeQuery_Interact, PreviewTransform, bNewCanBePlaced);

	if (HasAuthority())
	{
		if (bNewCanBePlaced != bCanBePlaced)
		{
			bCanBePlaced = bNewCanBePlaced;
			UpdateCanBePlacedState();
		}
	}
}

void AIDPreview::UpdateCanBePlacedState()
{
	UMaterialInterface* NewMaterial = bCanBePlaced ? PreviewMeshMaterial : PreviewBlockedMeshMaterial;
	UGameplayFunctionLibrary::SetActorAllMaterials(this, NewMaterial);
}

void AIDPreview::OnRep_CanBePlaced()
{
	UpdateCanBePlacedState();
}
//~ End State
