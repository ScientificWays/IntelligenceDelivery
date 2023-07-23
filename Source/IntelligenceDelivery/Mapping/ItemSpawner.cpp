// Scientific Ways

#include "Mapping/ItemSpawner.h"

#include "Framework/IDGameState.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "Mapping/MappingFunctionLibrary.h"

AItemSpawner::AItemSpawner(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("RootComponent")).DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	PreviewMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PreviewMeshComponent"));

	if (PreviewMeshComponent)
	{
		PreviewMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		PreviewMeshComponent->Mobility = EComponentMobility::Static;
		RootComponent = PreviewMeshComponent;
	}
	bRemoveSpawnerAfterSpawn = true;
}

//~ Begin Editor
#if WITH_EDITOR
void AItemSpawner::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		
	}
}

void AItemSpawner::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (AItemSpawner* OldItemSpawnerActor = Cast<AItemSpawner>(InOldActor))
	{
		PreviewMeshComponent->SetStaticMesh(OldItemSpawnerActor->PreviewMeshComponent->GetStaticMesh());
		ItemName = OldItemSpawnerActor->ItemName;
		bSpawnOnBeginPlay = OldItemSpawnerActor->bSpawnOnBeginPlay;
		bSimulatePhysics = OldItemSpawnerActor->bSimulatePhysics;
		bUnlimitedPickUp = OldItemSpawnerActor->bUnlimitedPickUp;
		bRemoveSpawnerAfterSpawn = OldItemSpawnerActor->bRemoveSpawnerAfterSpawn;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AItemSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (bSpawnOnBeginPlay)
	{
		SpawnItem();
	}
}

void AItemSpawner::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	
}
//~ End Initialize

//~ Begin Item
void AItemSpawner::SpawnItem()
{
	UGameplayFunctionLibrary::SpawnItem(this, FInventoryItem(ItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, ItemName)), GetActorTransform(), ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn, bSimulatePhysics, bUnlimitedPickUp);

	if (bRemoveSpawnerAfterSpawn)
	{
		Destroy();
	}
}
//~ End Item
