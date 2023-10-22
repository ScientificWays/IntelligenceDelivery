// Scientific Ways

#include "Gameplay/IDItem.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Widgets/IDWidget_ItemHint.h"

AIDItem::AIDItem()
{
	PrimaryActorTick.bCanEverTick = false;

	SetCanBeDamaged(false);

	bReplicates = true;
	SetReplicateMovement(true);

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

	DOREPLIFETIME(ThisClass, Item);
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
		UE_LOG(LogGameplay, Error, TEXT("%s AIDItem::BeginPlay() item name is None!"), *GetName());
	}
	if (HasAuthority())
	{
		if (InstigatorDropImpulseMul > 0.0f)
		{
			ApplyInstigatorDropImpulse();
		}
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
		check(IDGameMode);

		IDGameMode->K2_ItemActorOnSpawn(this);

		UE_LOG(LogGameplay, Verbose, TEXT("%s AIDItem::BeginPlay() item spawned"), *GetName());
	}
	UpdateItem();
}

void AIDItem::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		if (HasAuthority())
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
			check(IDGameMode);

			IDGameMode->K2_ItemActorPreEndPlay(this);
		}
	}
	UE_LOG(LogGameplay, Verbose, TEXT("%s AIDItem::EndPlay() item EndPlay"), *GetName());
	Super::EndPlay(InReason);
}
//~ End Initialize

//~ Begin Interact
bool AIDItem::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const // IInteractInterface
{
	if (const AIDCharacter_Base* PickingCharacter = Cast<const AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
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

bool AIDItem::OnReceiveInteractFinish(const bool bWasCancelled) // IInteractInterface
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

//~ Begin Filter
bool AIDItem::CheckPassesFilters(const FItemFilterData& InData) const
{
	if (InData.bFilterItemName && InData.ItemName != GetItem().ItemName)
	{
		return false;
	}
	if (InData.bFilterUnLimitedPickUp && IsUnLimitedPickUp() != InData.bUnLimitedPickUp)
	{
		return false;
	}
	if (InData.bFilterInAcceptor && IsInAcceptor() == InData.bInAcceptor)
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
void AIDItem::SetItem(const FInventoryItem& InItem)
{
	Item = InItem;
	UpdateItem();
}

void AIDItem::OnPickUp()
{
	OnPickUpDelegate.Broadcast();

	if (!IsUnLimitedPickUp())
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
	if (!HasActorBegunPlay())
	{
		return;
	}
	if (Item.ItemName.IsNone())
	{
		return;
	}
	AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState); // HasActorBegunPlay() ensures IDGameState was replicated
	
	const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;
	check(ItemDataTable);

	CachedItemData = ItemDataTable->FindRow<FItemData>(Item.ItemName, FString());
	check(CachedItemData);

	ItemMeshComponent->SetStaticMesh(CachedItemData->StaticMesh);
	SetHintWidgetClass(CachedItemData->HintWidgetClass);
	SetOutlineData(CachedItemData->OutlineData);
}

void AIDItem::OnRep_Item()
{
	UpdateItem();
}
//~ End Item

//~ Begin Mesh
//~ End Mesh

//~ Begin Hint
void AIDItem::SetHintWidgetClass(const TSubclassOf<UIDWidget_ItemHint>& InHintWidgetClass)
{
	if (InHintWidgetClass)
	{
		HintWidgetComponent->SetWidgetClass(InHintWidgetClass);
		TryUpdateItemHintWidget();
	}
	else
	{
		HintWidgetComponent->SetWidgetClass(nullptr);
	}
}

void AIDItem::TryUpdateItemHintWidget()
{
	if (UIDWidget_ItemHint* HintWidget = Cast<UIDWidget_ItemHint>(HintWidgetComponent->GetWidget()))
	{
		HintWidget->K2_SetItem(Item);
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

//~ Begin Acceptor
//~ End Acceptor
