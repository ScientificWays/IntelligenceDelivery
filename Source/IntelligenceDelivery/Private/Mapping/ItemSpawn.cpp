// Scientific Ways

#include "Mapping/ItemSpawn.h"

#include "Framework/IDGameState.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "Mapping/MappingFunctionLibrary.h"

AItemSpawn::AItemSpawn(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
#if WITH_EDITORONLY_DATA
	PreviewMeshComponent = CreateEditorOnlyDefaultSubobject<UStaticMeshComponent>(TEXT("PreviewMeshComponent"));

	if (PreviewMeshComponent)
	{
		PreviewMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		PreviewMeshComponent->Mobility = EComponentMobility::Movable;

		RootComponent = PreviewMeshComponent;
	}
#endif // WITH_EDITORONLY_DATA

	SetActorHiddenInGame(true);

	SetCanBeDamaged(false);

	bRemoveSpawnerAfterSpawn = true;
}

//~ Begin Editor
#if WITH_EDITOR
void AItemSpawn::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		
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

void AItemSpawn::SpawnItem()
{
	UGameplayFunctionLibrary::SpawnItem(this, GetActorTransform(), FInventoryItem(ItemName, UGameplayFunctionLibrary::GetExtraDataForItem(this, ItemName)), bSimulatePhysics, bUnlimitedPickup);

	if (bRemoveSpawnerAfterSpawn)
	{
		Destroy();
	}
}
//~ End Initialize
