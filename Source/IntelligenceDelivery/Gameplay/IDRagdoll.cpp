// Scientific Ways

#include "Gameplay/IDRagdoll.h"

#include "Gameplay/Types_Physics.h"

AIDRagdoll::AIDRagdoll()
{
	RagdollMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("RagdollMesh"));
	RagdollMesh->SetCollisionProfileName(FDefaultCollisionProfiles::Ragdoll);
	RootComponent = RagdollMesh;
}

//~ Begin Initialize
void AIDRagdoll::BeginPlay() // AActor
{
	Super::BeginPlay();

	
}

void AIDRagdoll::InitializeFromSkeletalMeshComponent(USkeletalMeshComponent* InSkeletalMeshComponent)
{
	if (InSkeletalMeshComponent == nullptr || RagdollMesh == nullptr)
	{
		return;
	}
	RagdollMesh->SetSkeletalMeshAsset(InSkeletalMeshComponent->GetSkeletalMeshAsset());
	ReferenceSkeletalMesh = InSkeletalMeshComponent;
}
//~ End Initialize

//~ Begin Mesh
void AIDRagdoll::SetEnablePawnCollision(const bool bNewValue)
{
	if (bEnablePawnCollision == bNewValue)
	{
		return;
	}
	bEnablePawnCollision = bNewValue;
	if (bEnablePawnCollision)
	{
		RagdollMesh->SetCollisionProfileName(FDefaultCollisionProfiles::RagdollPawnCollide);
	}
	else
	{
		RagdollMesh->SetCollisionProfileName(FDefaultCollisionProfiles::Ragdoll);
	}
}
//~ End Mesh
