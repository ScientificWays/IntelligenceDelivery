// Scientific Ways

#include "Mapping/ItemAcceptor.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/Characters/IDCharacter_Base.h"
#include "GAS/IDASC_Character.h"

AItemAcceptor::AItemAcceptor(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	SetHidden(false);

	bNetLoadOnClient = true;
	bReplicates = true;
	NetUpdateFrequency = 1.0f;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Movable;

	AcceptorMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("AcceptorMeshComponent"));
	AcceptorMeshComponent->SetupAttachment(RootComponent);
	AcceptorMeshComponent->Mobility = EComponentMobility::Movable;
}

//~ Begin Interact
bool AItemAcceptor::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (AIDCharacter_Base* GivingCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		const FInventoryItem& ActiveItem = GivingCharacter->GetCharacterASC()->GetItemBySlotType(ESlotType::Active);

		if (Item == nullptr && K2_CanAcceptItem(ActiveItem))
		{
			OutInteractDuration = InteractDuration;
			return true;
		}
	}
	return false;
}

bool AItemAcceptor::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (AIDCharacter_Base* GivingCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bWasCancelled)
		{
			UIDASC_Character* GivingCharacterASC = GivingCharacter->GetCharacterASC();

			const FInventoryItem& ActiveItem = GivingCharacterASC->GetItemBySlotType(ESlotType::Active);

			if (TryAcceptItem(ActiveItem))
			{
				GivingCharacterASC->SetInventoryItemBySlotType(ESlotType::Active, FDefaultInventoryItem::None);
			}
		}
		return true;
	}
	return false;
}
//~ End Interact

//~ Begin Item
bool AItemAcceptor::TryAcceptItem(const FInventoryItem& InItem)
{
	if (Item != nullptr || !K2_CanAcceptItem(InItem))
	{
		return false;
	}
	Item = UGameplayFunctionLibrary::SpawnItem(this, GetActorTransform(), InItem, false, false);

	check(Item);

	Item->AttachToComponent(AcceptorMeshComponent, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), ItemAttachmentSocket);

	Item->OnPickUpDelegate.AddDynamic(this, &AItemAcceptor::OnReturnItem);

	OnAcceptDelegate.Broadcast();

	return true;
}

bool AItemAcceptor::K2_CanAcceptItem_Implementation(const FInventoryItem& InItem) const
{
	return true;
}

void AItemAcceptor::OnReturnItem()
{
	Item = nullptr;

	OnReturnDelegate.Broadcast();
}
//~ End Item
