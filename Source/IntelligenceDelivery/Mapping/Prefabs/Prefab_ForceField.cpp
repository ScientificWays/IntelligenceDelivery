// Scientific Ways

#include "Mapping/Prefabs/Prefab_ForceField.h"

APrefab_ForceField::APrefab_ForceField()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Static;

	LeftBaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftBaseMeshComponent"));
	LeftBaseMeshComponent->SetupAttachment(RootComponent);
	LeftBaseMeshComponent->Mobility = EComponentMobility::Static;

	RightBaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightBaseMeshComponent"));
	RightBaseMeshComponent->SetupAttachment(RootComponent);
	RightBaseMeshComponent->Mobility = EComponentMobility::Static;

	FieldMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FieldMeshComponent"));
	FieldMeshComponent->SetupAttachment(RootComponent);
	FieldMeshComponent->Mobility = EComponentMobility::Static;

	TouchAreaComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("TouchAreaComponent"));
	TouchAreaComponent->SetupAttachment(RootComponent);
	TouchAreaComponent->Mobility = EComponentMobility::Static;

	FieldWidth = 1000.0f;
	FieldHeight = 400.0f;
	TouchDistance = 50.0f;

	bActivated = true;
}

//~ Begin Initialize
void APrefab_ForceField::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Toggle
	DOREPLIFETIME(APrefab_ForceField, bActivated);
//~ End Toggle
}

void APrefab_ForceField::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	// Left
	LeftBaseMeshComponent->SetRelativeLocation(LeftBaseMeshOffset);
	// Left

	// Right
	RightBaseMeshComponent->SetRelativeLocation(RightBaseMeshOffset + FVector(FieldWidth, 0.0f, 0.0f));
	// Right

	// Field
	FieldMeshComponent->SetRelativeScale3D(FVector(FieldWidth * 0.01f, 0.01f, FieldHeight * 0.01f));

	FieldMeshComponent->SetRelativeLocation(FieldMeshOffset + FVector(FieldWidth * 0.5f, 0.0f, FieldHeight * 0.5f));
	// Field

	// Touch
	TouchAreaComponent->SetBoxExtent({ FieldWidth * 0.5f, TouchDistance, FieldHeight * 0.5f });

	TouchAreaComponent->SetRelativeLocation(TouchAreaOffset + FVector(FieldWidth * 0.5f, 0.0f, FieldHeight * 0.5f));
	// Touch

	UpdateActivated();
}

void APrefab_ForceField::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (!TouchAreaComponent->OnComponentBeginOverlap.Contains(this, GET_FUNCTION_NAME_CHECKED(APrefab_ForceField, OnBeginTouch)))
	{
		TouchAreaComponent->OnComponentBeginOverlap.AddDynamic(this, &APrefab_ForceField::OnBeginTouch);
	}
	if (!TouchAreaComponent->OnComponentEndOverlap.Contains(this, GET_FUNCTION_NAME_CHECKED(APrefab_ForceField, OnEndTouch)))
	{
		TouchAreaComponent->OnComponentEndOverlap.AddDynamic(this, &APrefab_ForceField::OnEndTouch);
	}
}
//~ End Initialize

//~ Begin Toggle
ETryResult APrefab_ForceField::TryActivate()
{
	check(HasAuthority());

	if (bActivated)
	{
		return ETryResult::Failure;
	}
	bActivated = true;

	UpdateActivated();

	return ETryResult::Success;
}

ETryResult APrefab_ForceField::TryDeactivate()
{
	check(HasAuthority());

	if (!bActivated)
	{
		return ETryResult::Failure;
	}
	bActivated = false;

	UpdateActivated();

	return ETryResult::Success;
}

ETryResult APrefab_ForceField::TryToggle()
{
	check(HasAuthority());

	if (bActivated)
	{
		return TryActivate();
	}
	else
	{
		return TryDeactivate();
	}
}

void APrefab_ForceField::UpdateActivated()
{
	if (bActivated)
	{
		FieldMeshComponent->SetVisibility(true);

		FieldMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

		OnActivateDelegate.Broadcast();
	}
	else
	{
		FieldMeshComponent->SetVisibility(false);

		FieldMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		OnDeactivateDelegate.Broadcast();
	}
}

void APrefab_ForceField::OnRep_Activated()
{
	UpdateActivated();
}
//~ End Toggle

//~ Begin Touch
void APrefab_ForceField::OnBeginTouch(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult)
{
	// TODO: Sound
}

void APrefab_ForceField::OnEndTouch(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComponent, int32 InOtherBodyIndex)
{
	// TODO: Sound
}
//~ End Touch
