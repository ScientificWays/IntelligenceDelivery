// Scientific Ways

#include "Mapping/ItemAcceptor.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

#include "GAS/IDASC_Character.h"

AItemAcceptor::AItemAcceptor(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("RootComponent")).DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	SetHidden(false);

	bNetLoadOnClient = true;
	bReplicates = true;
	SetNetUpdateFrequency(10.0f);
	SetMinNetUpdateFrequency(10.0f);

	AcceptorMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("AcceptorMeshComponent"));
	AcceptorMeshComponent->Mobility = EComponentMobility::Movable;
	RootComponent = AcceptorMeshComponent;

	ItemAttachmentSocket = FName(TEXT("AcceptedItemAttachment"));

	ToggleDuration = 0.25f;
	AcceptDuration = 0.5f;

	bStartOpen = true;
	bLockReturnOnClose = true;
}

//~ Begin Editor
#if WITH_EDITOR
void AItemAcceptor::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();


	}
}

void AItemAcceptor::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (AItemAcceptor* OldItemAcceptor = Cast<AItemAcceptor>(InOldActor))
	{
		AcceptorMeshComponent->SetSkeletalMeshAsset(OldItemAcceptor->AcceptorMeshComponent->GetSkeletalMeshAsset());
		ItemAttachmentSocket = OldItemAcceptor->ItemAttachmentSocket;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Replication
void AItemAcceptor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, bOpen);
	DOREPLIFETIME(ThisClass, bLocked);
	DOREPLIFETIME(ThisClass, ItemActor);
}
//~ End Replication

//~ Begin Initialize
void AItemAcceptor::OnConstruction(const FTransform& InTransform) // AActor
{

}

void AItemAcceptor::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		if (bStartOpen)
		{
			bOpen = true;
			UpdateOpen();
		}
		if (bStartLocked)
		{
			bLocked = true;
			UpdateLocked();
		}
	}
}
//~ End Initialize

//~ Begin Interact
bool AItemAcceptor::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const
{
	if (IsLocked())
	{
		return false;
	}
	if (const AIDCharacter_Base* GivingCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		const FItemPickupData& WeaponPickupData = FItemPickupData(GivingCharacter->GetCharacterASC()->GetWeaponBySlotType(ESlotType::Active));

		if (WeaponPickupData.Asset && BP_CanAcceptItem(WeaponPickupData, GivingCharacter))
		{
			OutInteractDuration = AcceptDuration;
			return true;
		}
		else if (IsOpen() ? BP_CanClose() : BP_CanOpen())
		{
			OutInteractDuration = ToggleDuration;
			return true;
		}
	}
	return false;
}

bool AItemAcceptor::OnReceiveInteractFinish(const bool bInWasCancelled)
{
	if (IsLocked())
	{
		return false;
	}
	if (AIDCharacter_Base* GivingCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (HasAuthority() && !bInWasCancelled)
		{
			UIDASC_Character* GivingCharacterASC = GivingCharacter->GetCharacterASC();
			check(GivingCharacterASC);

			const FItemPickupData& WeaponPickupData = FItemPickupData(GivingCharacter->GetCharacterASC()->GetWeaponBySlotType(ESlotType::Active));

			if (TryAcceptItem(WeaponPickupData, GivingCharacter) == ETryResult::Success)
			{
				GivingCharacterASC->SetWeaponBySlotType(ESlotType::Active, FInventoryWeapon::None);
			}
			else if (TryOpen() == ETryResult::Failure)
			{
				TryClose();
			}
		}
		return true;
	}
	return false;
}
//~ End Interact

//~ Begin Open
bool AItemAcceptor::BP_CanOpen_Implementation() const
{
	return !IsLocked() && !IsOpen();
}

bool AItemAcceptor::BP_CanClose_Implementation() const
{
	return !IsLocked() && IsOpen();
}

ETryResult AItemAcceptor::TryOpen()
{
	check(HasAuthority());

	if (!BP_CanOpen())
	{
		return ETryResult::Failure;
	}
	bOpen = true;
	UpdateOpen();
	return ETryResult::Success;
}

ETryResult AItemAcceptor::TryClose()
{
	check(HasAuthority());

	if (!BP_CanClose())
	{
		return ETryResult::Failure;
	}
	bOpen = false;
	UpdateOpen();
	return ETryResult::Success;
}

void AItemAcceptor::UpdateOpen()
{
	if (IsOpen())
	{
		if (bLockReturnOnClose && ItemActor) // Enable accepted item pickup
		{
			ItemActor->SetLockPickUp(false);
		}
		BP_OnOpen();
		OnOpenDelegate.Broadcast();
	}
	else
	{
		if (bLockReturnOnClose && ItemActor) // Disable accepted item pickup
		{
			ItemActor->SetLockPickUp(true);
		}
		BP_OnClose();
		OnCloseDelegate.Broadcast();
	}
	ForceNetUpdate();
}

void AItemAcceptor::OnRep_Open()
{
	UpdateOpen();
}
//~ End Open

//~ Begin Lock
void AItemAcceptor::Lock()
{
	check(HasAuthority());

	bLocked = true;
	UpdateLocked();
}

void AItemAcceptor::UnLock()
{
	check(HasAuthority());

	bLocked = false;
	UpdateLocked();
}

void AItemAcceptor::UpdateLocked()
{
	if (IsLocked())
	{
		BP_OnLock();
		OnLockDelegate.Broadcast();
	}
	else
	{
		BP_OnUnLock();
		OnUnLockDelegate.Broadcast();
	}
	ForceNetUpdate();
}

void AItemAcceptor::OnRep_Locked()
{
	UpdateLocked();
}
//~ End Lock

//~ Begin Item
bool AItemAcceptor::BP_CanAcceptItem_Implementation(const FItemPickupData& InPickupData, const AIDCharacter_Base* FromCharacter) const
{
	return InPickupData.Asset && IsOpen() && ItemActor == nullptr;
}

const FItemPickupData& AItemAcceptor::GetItemPickupData() const
{
	return ItemActor ? ItemActor->GetPickupData() : FItemPickupData::None;
}

ETryResult AItemAcceptor::TryAcceptItem(const FItemPickupData& InPickupData, const AIDCharacter_Base* FromCharacter)
{
	check(HasAuthority());
	if (InPickupData.Asset && BP_CanAcceptItem(InPickupData, FromCharacter))
	{
		OverrideAcceptedItem(InPickupData, FromCharacter);
		return ETryResult::Success;
	}
	return ETryResult::Failure;
}

void AItemAcceptor::OverrideAcceptedItem(const FItemPickupData& InPickupData, const AIDCharacter_Base* FromCharacter)
{
	check(HasAuthority());

	TryDestroyItemActor();
	
	ItemActor = UGameplayFunctionLibrary::SpawnItem(this, InPickupData, GetActorTransform(), ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	check(ItemActor);
	ItemActor->AttachToComponent(AcceptorMeshComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale, ItemAttachmentSocket);
	ItemActor->OnPickUpDelegate.AddDynamic(this, &AItemAcceptor::OnReturnItem);
	ItemActor->OnDestroyed.AddDynamic(this, &AItemAcceptor::HandleRemoveItem);

	ItemActor->SetHoldingAcceptor(this);

	BP_OnAcceptItem(FromCharacter);
	OnAcceptDelegate.Broadcast(const_cast<AIDCharacter_Base*>(FromCharacter));

	ForceNetUpdate();
}

ETryResult AItemAcceptor::TryDestroyItemActor()
{
	check(HasAuthority());

	if (ItemActor)
	{
		ItemActor->Destroy(true); // HandleRemoveItem() will be called from OnDestroyed delegate
		return ETryResult::Success;
	}
	else
	{
		return ETryResult::Failure;
	}
}

void AItemAcceptor::OnReturnItem(AIDCharacter_Base* FromCharacter)
{
	check(HasAuthority());

	BP_OnReturnItem(FromCharacter);
	OnReturnDelegate.Broadcast(FromCharacter);
	HandleRemoveItem(ItemActor);
}

void AItemAcceptor::HandleRemoveItem(AActor* InItemActor)
{
	check(InItemActor == ItemActor);
	if (IsValid(ItemActor))
	{
		ItemActor->OnPickUpDelegate.RemoveDynamic(this, &AItemAcceptor::OnReturnItem);
		ItemActor->OnDestroyed.RemoveDynamic(this, &AItemAcceptor::HandleRemoveItem);

		ItemActor->SetHoldingAcceptor(nullptr);
	}
	ItemActor = nullptr;
}

void AItemAcceptor::OnRep_ItemActor()
{
	
}
//~ End Item
