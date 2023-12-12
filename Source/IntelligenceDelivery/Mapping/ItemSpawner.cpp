// Scientific Ways

#include "Mapping/ItemSpawner.h"

#include "Framework/IDGameState.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/Types_Gameplay.h"
#include "Assets/Inventory/ItemDataAsset.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "Mapping/MappingFunctionLibrary.h"

AItemSpawner::AItemSpawner(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("RootComponent")).DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	PreviewMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PreviewMeshComponent"));
	PreviewMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PreviewMeshComponent->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	PreviewMeshComponent->SetHiddenInGame(true);
	PreviewMeshComponent->Mobility = EComponentMobility::Movable;
	RootComponent = PreviewMeshComponent;

	bSpawnOnBeginPlay = false;
	bSimulatePhysics = false;
	bUnlimitedPickup = false;
	bFullAmmo = true;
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

		if (PropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, ItemName))
		{
			InitializeEditorPreview();
		}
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
		bUnlimitedPickup = OldItemSpawnerActor->bUnlimitedPickup;
		bRemoveSpawnerAfterSpawn = OldItemSpawnerActor->bRemoveSpawnerAfterSpawn;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AItemSpawner::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);
}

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

//~ Begin Visibility
FVector AItemSpawner::GetTargetLocation(AActor* InRequestedBy) const // AActor
{
	FVector Origin, Extent;
	GetActorBounds(false, Origin, Extent, false);	
	return Origin;
}
//~ End Visibility

//~ Begin Filter
bool AItemSpawner::CheckPassesFilters(const FItemSpawnerFilterData& InData) const
{
	if (InData.bFilterAsset)
	{
		const UItemDataAsset* SpawnerItemAsset = UGameplayFunctionLibrary::GetItemAssetFromName(this, ItemName);

		if (SpawnerItemAsset != InData.Asset)
		{
			return false;
		}
	}
	if (InData.bFilterUnlimitedPickup && IsUnlimitedPickup() != InData.bUnlimitedPickup)
	{
		return false;
	}
	if (InData.bFilterOccupied && K2_IsOccupied() != InData.bOccupied)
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
	const UItemDataAsset* Asset = UGameplayFunctionLibrary::GetItemAssetFromName(this, ItemName);

	if (Asset == nullptr)
	{
		return;
	}
	AIDItem* SpawnedItem = UGameplayFunctionLibrary::SpawnItem(
		this,
		FItemPickupData(
			Asset,
			UGameplayFunctionLibrary::InitializeAmmoDataForItem(this, Asset, bFullAmmo)
		),
		GetActorTransform(),
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn,
		ShouldSimulatePhysics(),
		IsUnlimitedPickup()
	);
	OnSpawnItem(SpawnedItem);
}

void AItemSpawner::SetItemAsSpawned(AIDItem* InItem)
{
	InItem->SetActorTransform(GetActorTransform());
	InItem->GetItemMeshComponent()->SetSimulatePhysics(ShouldSimulatePhysics());
	InItem->SetUnlimitedPickup(IsUnlimitedPickup());
	OnSpawnItem(InItem);
}

void AItemSpawner::InitializeEditorPreview()
{
	UWorld* World = GetWorld();
	if (!World || World->IsGameWorld() || ItemName.IsNone())
	{
		return;
	}
	const FItemAssetData* PreviewAssetData = nullptr;

	AWorldSettings* WorldSettings = World->GetWorldSettings();

	if (WorldSettings && WorldSettings->DefaultGameMode)
	{
		if (TSubclassOf<AGameStateBase> GameStateClass = WorldSettings->DefaultGameMode.GetDefaultObject()->GameStateClass)
		{
			if (AIDGameState* IDGameStateDefaultObject = Cast<AIDGameState>(GameStateClass.GetDefaultObject()))
			{
				if (const UDataTable* DataTable = IDGameStateDefaultObject->GetClassData().ItemAssetDataTable)
				{
					PreviewAssetData = DataTable->FindRow<FItemAssetData>(ItemName, TEXT("ItemSpawner: Editor Preview"), false);
				}
			}
		}
	}
	if (PreviewAssetData)
	{
		if (const UItemDataAsset* PreviewAsset = PreviewAssetData->Asset.LoadSynchronous())
		{
			if (PreviewAsset->PickupStaticMesh)
			{
				PreviewMeshComponent->SetStaticMesh(PreviewAsset->PickupStaticMesh);
			}
		}
	}
}

void AItemSpawner::OnSpawnItem(AIDItem* InItem)
{
	if (bRemoveSpawnerAfterSpawn)
	{
		Destroy();
	}
	else
	{
		InItem->OnEndPlay.AddDynamic(this, &AItemSpawner::OnSpawnedItemEndPlay);
		SpawnedItems.Add(InItem);
	}
}

void AItemSpawner::OnSpawnedItemEndPlay(AActor* InActor, EEndPlayReason::Type InReason)
{
	SpawnedItems.Remove((AIDItem*)InActor);
}
//~ End Item
