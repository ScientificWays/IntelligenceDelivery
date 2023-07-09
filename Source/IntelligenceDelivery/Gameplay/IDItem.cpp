// Scientific Ways

#include "Gameplay/IDItem.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Widgets/IDWidget_ItemHint.h"

AIDItem::AIDItem()
{
	PrimaryActorTick.bCanEverTick = false;

	SetCanBeDamaged(false);

	bReplicates = true;

	InstigatorDropImpulseBase = 250.0f;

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

//~ Begin Replication
void AIDItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, StaticMesh);
	DOREPLIFETIME(ThisClass, bLockPickUp);
}
//~ End Replication

//~ Begin Initialize
void AIDItem::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	
}

void AIDItem::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (Item.ItemName.IsNone())
	{
		UE_LOG(LogGameplay, Error, TEXT("AIDItem::BeginPlay() item name is None!"));
	}
	if (HasAuthority())
	{
		if (InstigatorDropImpulseMul > 0.0f)
		{
			ApplyInstigatorDropImpulse();
		}
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
		check(IDGameMode);

		IDGameMode->K2_OnItemSpawn(this);

		UE_LOG(LogGameplay, Log, TEXT("AIDItem::BeginPlay() item spawned"));
	}
	UpdateItemHintWidget();
}

void AIDItem::Destroyed() // AActor
{
	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		if (HasAuthority())
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
			check(IDGameMode);

			IDGameMode->K2_OnItemDestroyed(this);

			UE_LOG(LogServer, Log, TEXT("AIDItem::Destroyed() item destroyed"));
		}
	}
	Super::Destroyed();
}
//~ End Initialize

//~ Begin Interact
bool AIDItem::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) // IInteractInterface
{
	if (AIDCharacter_Base* PickingCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		if (!bLockPickUp && IDGameState->K2_CanCharacterPickUpItem(PickingCharacter, this))
		{
			if (!HasAuthority() || PickingCharacter->CanPickUpItem(Item))
			{
				OutInteractDuration = 0.0f;
				return true;
			}
		}
	}
	return false;
}

bool AIDItem::TryFinishReceiveInteract(const bool bWasCancelled) // IInteractInterface
{
	if (AIDCharacter_Base* PickingCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bWasCancelled)
		{
			AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
			check(IDGameState);

			if (!bLockPickUp && IDGameState->K2_CanCharacterPickUpItem(PickingCharacter, this))
			{
				if (!HasAuthority() || PickingCharacter->TryGiveItem(Item))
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

	if (!IsUnlimitedPickUp())
	{
		Destroy();
	}
}

void AIDItem::ApplyInstigatorDropImpulse()
{
	if (GetInstigator())
	{
		FVector ImpulseDirection = GetInstigator()->GetViewRotation().Vector();
		float FinalImpulseMagnitude = InstigatorDropImpulseBase * InstigatorDropImpulseMul;
		GetItemMeshComponent()->AddImpulse(ImpulseDirection * FinalImpulseMagnitude, NAME_None, true);
	}
}

void AIDItem::UpdateItem()
{
	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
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
	if (UIDWidget_ItemHint* HintWidget = Cast<UIDWidget_ItemHint>(HintWidgetComponent->GetWidget()))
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
void AIDItem::SetHintWidgetClass(const TSubclassOf<UIDWidget_ItemHint>& InHintWidgetClass)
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
