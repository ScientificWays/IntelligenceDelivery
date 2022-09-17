// Scientific Ways

#include "Gameplay/IDItem.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "UI/ItemHintWidget.h"

#include "Interfaces/CharacterInterface.h"

AIDItem::AIDItem()
{
	PrimaryActorTick.bCanEverTick = false;

	SetCanBeDamaged(false);

	bReplicates = true;

	ItemMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMeshComponent"));
	ItemMeshComponent->bRenderCustomDepth = false;
	ItemMeshComponent->CustomDepthStencilValue = 8;
	ItemMeshComponent->SetCollisionProfileName(FName("Item"));
	ItemMeshComponent->bFillCollisionUnderneathForNavmesh = false;
	ItemMeshComponent->SetSimulatePhysics(true);

	RootComponent = ItemMeshComponent;

	HintWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HintWidgetComponent"));

	HintWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);

	HintWidgetComponent->SetupAttachment(ItemMeshComponent);
}

//~ Begin Initialize
void AIDItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AIDItem, StaticMesh);
}

void AIDItem::OnConstruction(const FTransform& InTransform)
{
	Super::OnConstruction(InTransform);

	UpdateItem();
}

void AIDItem::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		IDGameMode->K2_OnItemSpawn(this);
	}
	UpdateItemHintWidget();
}

void AIDItem::Destroyed()
{
	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		if (HasAuthority())
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

			check(IDGameMode);

			IDGameMode->K2_OnItemDestroyed(this);
		}
	}
	Super::Destroyed();
}
//~ End Initialize

//~ Begin Interact
bool AIDItem::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) // IInteractInterface
{
	if (TScriptInterface<ICharacterInterface> PickingCharacterInterface = InSourceInteractInterface.GetObject())
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		if (IDGameMode->K2_CanCharacterPickupItem(PickingCharacterInterface, this))
		{
			OutInteractDuration = 0.0f;

			return true;
		}
	}
	return false;
}

bool AIDItem::TryFinishReceiveInteract(const bool bWasCancelled) // IInteractInterface
{
	if (TScriptInterface<ICharacterInterface> PickingCharacterInterface = NativeInteractData.SourceActor)
	{
		if (!bWasCancelled)
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

			check(IDGameMode);

			if (IDGameMode->K2_CanCharacterPickupItem(PickingCharacterInterface, this))
			{
				UIDASC_Character* PickingCharacterASC = PickingCharacterInterface->GetASC();

				if (PickingCharacterASC->TryGiveItem(Item))
				{
					OnPickUp();
				}
			}
		}
		return true;
	}
	return false;
}

void AIDItem::OnReceiveLocalFocus() // IInteractInterface
{
	ItemMeshComponent->SetRenderCustomDepth(true);
}

void AIDItem::OnLostLocalFocus() // IInteractInterface
{
	ItemMeshComponent->SetRenderCustomDepth(false);
}
//~ End Interact

//~ Begin Item
void AIDItem::SetItem(const FInventoryItem& InItem)
{
	Item = InItem;

	UpdateItem();

	UpdateItemHintWidget();
}

void AIDItem::OnPickUp()
{
	OnPickUpDelegate.Broadcast();

	if (!bUnlimitedPickup)
	{
		Destroy();
	}
}

void AIDItem::UpdateItem()
{
	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	UE_LOG(LogGameplay, Log, TEXT("UpdateItem() item name: %s"), *Item.ItemName.ToString());

	if (Item.ItemName.IsNone())
	{
		return;
	}
	AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();

	check(IDGameState);

	const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;

	check(ItemDataTable);

	const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(Item.ItemName, FString());

	check(ItemData);

	SetStaticMesh(ItemData->StaticMesh);

	SetHintWidgetClass(ItemData->HintWidgetClass);
	
	SetOutlineData(ItemData->OutlineData);
}

void AIDItem::UpdateItemHintWidget()
{
	if (UItemHintWidget* HintWidget = Cast<UItemHintWidget>(HintWidgetComponent->GetWidget()))
	{
		HintWidget->SetItem(Item);
	}
}
//~ End Item

//~ Begin Mesh
void AIDItem::SetStaticMesh(UStaticMesh* InStaticMesh)
{
	StaticMesh = InStaticMesh;

	ItemMeshComponent->SetStaticMesh(StaticMesh);
}

void AIDItem::OnRep_StaticMesh()
{
	SetStaticMesh(StaticMesh);
}
//~ End Mesh

//~ Begin Hint
void AIDItem::SetHintWidgetClass(const TSubclassOf<UItemHintWidget>& InHintWidgetClass)
{
	if (InHintWidgetClass)
	{
		HintWidgetComponent->SetWidgetClass(InHintWidgetClass);

		UpdateItemHintWidget();
	}
	else
	{
		HintWidgetComponent->SetWidgetClass(nullptr);
	}
}
//~ End Hint

//~ Begin Outline
const FOutlineData& AIDItem::GetOutlineData() const
{
	return OutlineData ? *OutlineData : FDefaultOutlineData::Empty;
}

void AIDItem::SetOutlineData(const FOutlineData& InOutlineData)
{
	OutlineData = &InOutlineData;
}
//~ End Outline
