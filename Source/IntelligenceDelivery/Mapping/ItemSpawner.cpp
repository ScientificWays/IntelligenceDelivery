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
		PreviewMeshComponent->Mobility = EComponentMobility::Movable;
		RootComponent = PreviewMeshComponent;
	}
	bSpawnOnBeginPlay = false;
	bSimulatePhysics = false;
	bUnLimitedPickUp = false;
	bRemoveSpawnerAfterSpawn = false;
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
		bUnLimitedPickUp = OldItemSpawnerActor->bUnLimitedPickUp;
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

//~ Begin Filter
bool AItemSpawner::CheckPassesFilters(const FItemSpawnerFilterData& InData) const
{
	if (InData.bFilterItemName && InData.ItemName != GetItemName())
	{
		return false;
	}
	if (InData.bFilterUnLimitedPickUp && IsUnLimitedPickUp() != InData.bUnLimitedPickUp)
	{
		return false;
	}
	if (InData.bFilterOccupied && K2_IsOccupied() == InData.bFilterOccupied)
	{
		return false;
	}
	if (InData.bFilterLocation && (GetActorLocation() - InData.Location).SizeSquared() >= InData.RadiusSquared)
	{
		return false;
	}
	if (InData.bFilterPawnVisibility && !UGameplayFunctionLibrary::CheckPawnHasLineOfSightTo(InData.VisibilityTestPawn, this))
	{
		return false;
	}
	return true;
}
//~ End Filter

//~ Begin Item
bool AItemSpawner::K2_IsOccupied_Implementation() const
{
	return GetSpawnedItems().Num() > 0;
}

void AItemSpawner::SpawnItem()
{
	AIDItem* SpawnedItem = UGameplayFunctionLibrary::SpawnItem(this, FInventoryItem(ItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, ItemName)), GetActorTransform(), ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn, ShouldSimulatePhysics(), IsUnLimitedPickUp());
	OnSpawnItem(SpawnedItem);
}

void AItemSpawner::SetItemAsSpawned(AIDItem* InItem)
{
	InItem->SetActorTransform(GetActorTransform());
	InItem->GetItemMeshComponent()->SetSimulatePhysics(ShouldSimulatePhysics());
	InItem->SetUnLimitedPickUp(IsUnLimitedPickUp());
	OnSpawnItem(InItem);
}

void AItemSpawner::OnSpawnItem(AIDItem* InItem)
{
	if (bRemoveSpawnerAfterSpawn)
	{
		Destroy();
	}
	else
	{
		InItem->OnDestroyed.AddDynamic(this, &AItemSpawner::OnSpawnedItemDestroyed);
		SpawnedItems.Add(InItem);
	}
}

void AItemSpawner::OnSpawnedItemDestroyed(AActor* InActor)
{
	SpawnedItems.Remove((AIDItem*)InActor);
}
//~ End Item
