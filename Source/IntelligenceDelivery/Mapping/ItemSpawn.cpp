// Scientific Ways

#include "Mapping/ItemSpawn.h"

#include "Framework/IDGameState.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "Mapping/MappingFunctionLibrary.h"

AItemSpawn::AItemSpawn(const FObjectInitializer& InObjectInitializer)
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
void AItemSpawn::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		
	}
}

void AItemSpawn::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (AItemSpawn* OldItemSpawnActor = Cast<AItemSpawn>(InOldActor))
	{
		PreviewMeshComponent->SetStaticMesh(OldItemSpawnActor->PreviewMeshComponent->GetStaticMesh());
		ItemName = OldItemSpawnActor->ItemName;
		bSpawnOnBeginPlay = OldItemSpawnActor->bSpawnOnBeginPlay;
		bSimulatePhysics = OldItemSpawnActor->bSimulatePhysics;
		bUnlimitedPickUp = OldItemSpawnActor->bUnlimitedPickUp;
		bRemoveSpawnerAfterSpawn = OldItemSpawnActor->bRemoveSpawnerAfterSpawn;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AItemSpawn::BeginPlay()
{
	Super::BeginPlay();

	if (bSpawnOnBeginPlay)
	{
		SpawnItem();
	}
}

void AItemSpawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	
}
//~ End Initialize

//~ Begin Item
void AItemSpawn::SpawnItem()
{
	UGameplayFunctionLibrary::SpawnItem(this, FInventoryItem(ItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, ItemName)), GetActorTransform(), ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn, bSimulatePhysics, bUnlimitedPickUp);

	if (bRemoveSpawnerAfterSpawn)
	{
		Destroy();
	}
}
//~ End Item
