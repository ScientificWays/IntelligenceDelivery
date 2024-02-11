// Scientific Ways

#include "Gameplay/IDItem.h"

#include "Assets/Inventory/ItemDataAsset.h"
#include "Assets/Inventory/AmmoDataAsset.h"
#include "Assets/Inventory/FirearmDataAsset.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

#include "GAS/IDASC_Character.h"

#include "Widgets/IDWidget_ItemHint.h"

AIDItem::AIDItem()
{
	PrimaryActorTick.bCanEverTick = false;

	SetCanBeDamaged(false);

	bReplicates = true;
	SetReplicatingMovement(true);

	PickUpDuration = 0.0f;
	PickUpAmmoFromWeaponDuration = 0.4f;
	bCanBotsPickUpFromInAcceptor = false;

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

	DOREPLIFETIME(ThisClass, PickupData);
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

	if (PickupData.Asset == nullptr)
	{
		UE_LOG(LogGameplay, Error, TEXT("%s AIDItem::BeginPlay() item asset is null!"), *GetName());
	}
	UpdateFromPickupData();

	if (HasAuthority())
	{
		if (InstigatorDropImpulseMul > 0.0f)
		{
			ApplyInstigatorDropImpulse();
		}
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
		check(IDGameMode);

		IDGameMode->BP_ItemActorOnSpawn(this);
		UE_LOG(LogGameplay, Verbose, TEXT("%s AIDItem::BeginPlay() item spawned"), *GetName());
	}
}

void AIDItem::EndPlay(const EEndPlayReason::Type InReason) // AActor
{
	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		if (HasAuthority())
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
			check(IDGameMode);

			IDGameMode->BP_ItemActorPreEndPlay(this);
		}
	}
	UE_LOG(LogGameplay, Verbose, TEXT("%s AIDItem::EndPlay() item EndPlay"), *GetName());
	Super::EndPlay(InReason);
}
//~ End Initialize

//~ Begin Interact
bool AIDItem::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const // IInteractInterface
{
	if (const AIDCharacter_Base* PickingUpCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		if (bLockPickUp)
		{
			return false;
		}
		AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		AController* PickingUpController = PickingUpCharacter->GetController();
		if (!PickingUpController->IsPlayerController())
		{
			if ((!bCanBotsPickUpFromInAcceptor && IsInAcceptor())
				|| !BP_BotCanPickUpByItemType(PickingUpCharacter)
				|| !BP_BotCanPickUpByItemQuality(PickingUpCharacter))
			{
				return false;
			}
		}
		if (IDGameState->BP_CanCharacterPickUpItem(PickingUpCharacter, this))
		{
			UIDASC_Character* CharacterASC = PickingUpCharacter->GetCharacterASC();
			if (CharacterASC->CanPickUpItem(PickupData))
			{
				OutInteractDuration = PickUpDuration;
				return true;
			}
			else if (CharacterASC->CanPickUpAmmoFromWeapon(PickupData))
			{
				OutInteractDuration = PickUpAmmoFromWeaponDuration;
				return true;
			}
		}
	}
	return false;
}

bool AIDItem::OnReceiveInteractFailed(TScriptInterface<IInteractInterface> InSourceInteractInterface) // IInteractInterface
{
	if (const AIDCharacter_Base* PickingUpCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		
	}
	return false;
}

bool AIDItem::OnReceiveInteractFinish(const bool bInWasCancelled) // IInteractInterface
{
	if (AIDCharacter_Base* PickingUpCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bInWasCancelled)
		{
			AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
			check(IDGameState);

			/* No check for bots - pre-interact check is enough. */
			if (!bLockPickUp && IDGameState->BP_CanCharacterPickUpItem(PickingUpCharacter, this))
			{
				UIDASC_Character* CharacterASC = PickingUpCharacter->GetCharacterASC();
				if (HasAuthority())
				{
					FItemPickupData PrePickUpData = PickupData;
					if (CharacterASC->TryPickUpItem(PickupData))
					{
						if (IsUnlimitedPickup())
						{
							CharacterASC->TryPickUpAmmoFromWeapon(PrePickUpData, true);
						}
						OnPickUp(PickingUpCharacter);

						if (IsUnlimitedPickup())
						{
							PickupData = PrePickUpData;
						}
					}
					else if (CharacterASC->TryPickUpAmmoFromWeapon(PickupData, IsUnlimitedPickup()))
					{
						OnPickUp(PickingUpCharacter);

						if (IsUnlimitedPickup())
						{
							PickupData = PrePickUpData;
						}
					}
				}
				else if (CharacterASC->CanPickUpItem(PickupData) || CharacterASC->CanPickUpAmmoFromWeapon(PickupData))
				{
					OnPickUp(PickingUpCharacter);
				}
				return true;
			}
		}
	}
	return false;
}

bool AIDItem::BP_BotCanPickUpByItemType_Implementation(const AIDCharacter_Base* InCharacter) const
{
	if (const UWeaponDataAsset* WeaponAsset = Cast<UWeaponDataAsset>(PickupData.Asset))
	{
		return PickupData.Asset->IsA(UFirearmDataAsset::StaticClass());
	}
	return PickupData.Asset->IsA(UAmmoDataAsset::StaticClass());
}

bool AIDItem::BP_BotCanPickUpByItemQuality_Implementation(const AIDCharacter_Base* InCharacter) const
{
	if (const UWeaponDataAsset* WeaponAsset = Cast<UWeaponDataAsset>(PickupData.Asset))
	{
		AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		UIDASC_Character* CharacterASC = InCharacter->GetCharacterASC();
		int32 TargetSlotIndex = CharacterASC->GetRelevantSlotIndexForWeaponAsset(WeaponAsset);

		float SampleWeaponQuality = IDGameState->BP_GetItemQualityOverrideForPawn(InCharacter, WeaponAsset);
		float CurrentWeaponQuality = CharacterASC->GetWeaponQualityBySlotIndex(TargetSlotIndex);

		/* New weapon has more quality. */
		if (SampleWeaponQuality > CurrentWeaponQuality)
		{

		}
		/* New weapon doesn't have more quality, but current weapon is depleted. */
		else if (CharacterASC->CheckIsWeaponDepletedBySlotIndex(TargetSlotIndex))
		{

		}
		else
		{
			return false;
		}
	}
	return true;
}
//~ End Interact

//~ Begin Focus
void AIDItem::OnReceiveLocalFocus() // IInteractInterface
{
	ItemMeshComponent->SetRenderCustomDepth(true);
}

void AIDItem::OnLostLocalFocus() // IInteractInterface
{
	ItemMeshComponent->SetRenderCustomDepth(false);
}
//~ End Focus

//~ Begin Filter
bool AIDItem::CheckPassesFilters(const FItemFilterData& InData) const
{
	if (InData.bFilterAsset && PickupData.Asset != InData.Asset)
	{
		return false;
	}
	if (InData.bFilterUnlimitedPickup && IsUnlimitedPickup() != InData.bUnlimitedPickup)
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
void AIDItem::SetPickupData(const FItemPickupData& InPickupData)
{
	PickupData = InPickupData;
	UpdateFromPickupData();
}

void AIDItem::OnPickUp(const AIDCharacter_Base* InPickingUpCharacter)
{
	BP_OnPickUp(InPickingUpCharacter);
	OnPickUpDelegate.Broadcast(const_cast<AIDCharacter_Base*>(InPickingUpCharacter));

	if (HasAuthority() && !IsUnlimitedPickup())
	{
		if (PickupData.Asset)
		{
			for (int32 SampleDataValue : PickupData.Data)
			{
				if (SampleDataValue > 0)
				{
					return;
				}
			}
		}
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

void AIDItem::UpdateFromPickupData()
{
	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	if (!HasActorBegunPlay())
	{
		return;
	}
	if (PickupData.Asset == nullptr)
	{
		return;
	}
	ItemMeshComponent->SetStaticMesh(PickupData.Asset->PickupStaticMesh);
	SetHintWidgetClass(PickupData.Asset->PickupHintWidgetClass);
}

void AIDItem::OnRep_PickupData()
{
	UpdateFromPickupData();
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
		HintWidget->BP_SetPickupData(PickupData);
	}
}
//~ End Hint

//~ Begin Outline
const FOutlineData& AIDItem::GetOutlineData() const
{
	return PickupData.Asset ? PickupData.Asset->PickupOutlineData : FOutlineData::None;
}
//~ End Outline

//~ Begin Acceptor
//~ End Acceptor
