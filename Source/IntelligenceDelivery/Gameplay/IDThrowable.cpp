// Scientific Ways

#include "Gameplay/IDThrowable.h"

AIDThrowable::AIDThrowable()
{
	PrimaryActorTick.bCanEverTick = true;

	SetCanBeDamaged(false);

	bReplicates = true;
	SetReplicatingMovement(true);

	ThrowableMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ThrowableMesh"));
	ThrowableMesh->bFillCollisionUnderneathForNavmesh = false;
	ThrowableMesh->SetGenerateOverlapEvents(false);
	ThrowableMesh->SetNotifyRigidBodyCollision(true);
	RootComponent = ThrowableMesh;

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));

	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));
}

//~ Begin Initialize
void AIDThrowable::BeginPlay()
{
	Super::BeginPlay();

	ThrowableMesh->OnComponentHit.AddDynamic(this, &AIDThrowable::OnMeshHit);
}
//~ End Initialize

//~ Begin Movement
void AIDThrowable::OnMeshHit(UPrimitiveComponent* InHitComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComp, FVector InNormalImpulse, const FHitResult& InHitResult)
{
	ProjectileMovement->Deactivate();

	RotatingMovement->Deactivate();

	ThrowableMesh->OnComponentHit.RemoveDynamic(this, &AIDThrowable::OnMeshHit);
}
//~ End Movement
