// Scientific Ways

#include "Gameplay/IDSupplyBag.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Interfaces/CharacterInterface.h"

AIDSupplyBag::AIDSupplyBag()
{
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;
	SetReplicateMovement(true);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	BagMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BagMeshComponent"));
	BagMeshComponent->bRenderCustomDepth = true;
	BagMeshComponent->CustomDepthStencilValue = 8;
	BagMeshComponent->SetCollisionProfileName(FName("Item"));
	BagMeshComponent->bFillCollisionUnderneathForNavmesh = false;
	BagMeshComponent->SetupAttachment(RootComponent);

	MaxCharges = 1;
	InitialCharges = 0;

	InteractDelay = 1.0f;
}

//~ Begin Initialize
void AIDSupplyBag::OnConstruction(const FTransform& InTransform) // AActor
{
#if WITH_EDITOR
	SetContentsMeshArray(ContentsMeshArray);

	SetCurrentCharges(InitialCharges);
#endif // WITH_EDITOR
}

void AIDSupplyBag::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AIDSupplyBag, CurrentCharges);
}

void AIDSupplyBag::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		SetCurrentCharges(InitialCharges);
	}
}
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
void AIDSupplyBag::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDSupplyBag, MaxCharges))
		{
			InitialCharges = MaxCharges;
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Mesh
void AIDSupplyBag::SetContentsMeshArray(const TArray<UStaticMesh*>& InArray)
{
	ContentsMeshArray = InArray;

	for (TObjectPtr<UStaticMeshComponent>& SampleComponent : ContentsComponentArray)
	{
		if (SampleComponent)
		{
			SampleComponent->DestroyComponent();
		}
	}
	ContentsComponentArray.Empty(ContentsMeshArray.Num());

	for (UStaticMesh* SampleMesh : ContentsMeshArray)
	{
		TObjectPtr<UStaticMeshComponent>& SampleComponent = ContentsComponentArray.Add_GetRef(NewObject<UStaticMeshComponent>(this));
		SampleComponent->SetStaticMesh(SampleMesh);
		SampleComponent->bRenderCustomDepth = true;
		SampleComponent->CustomDepthStencilValue = 8;
		SampleComponent->SetupAttachment(BagMeshComponent);

		SampleComponent->RegisterComponent();
	}
}
//~ End Mesh

//~ Begin SupplyBag
void AIDSupplyBag::HandleCharacterUse(const TScriptInterface<ICharacterInterface>& InCharacterInterface)
{
	SetCurrentCharges(CurrentCharges - 1);

	K2_OnCharacterUse(InCharacterInterface);

	if (CurrentCharges <= 0)
	{
		HandleChargesExpired();
	}
}

void AIDSupplyBag::HandleChargesExpired()
{
	K2_OnChargesExpired();
}

void AIDSupplyBag::SetCurrentCharges(int32 InCharges)
{
	CurrentCharges = FMath::Clamp(InCharges, 0, MaxCharges);

	float ChargePercentage = (float)CurrentCharges / (float)MaxCharges;

	int32 MinMeshComponentIndex = FMath::RoundHalfToEven((float)ContentsComponentArray.Num() * ChargePercentage) - 1;

	for (int32 SampleIndex = 0; SampleIndex < ContentsComponentArray.Num(); ++SampleIndex)
	{
		ContentsComponentArray[SampleIndex]->SetVisibility(SampleIndex <= MinMeshComponentIndex);
	}
}

bool AIDSupplyBag::K2_CanCharacterUse_Implementation(const TScriptInterface<class ICharacterInterface>& InCharacterInterface)
{
	return true;
}

void AIDSupplyBag::OnRep_CurrentCharges()
{
	SetCurrentCharges(CurrentCharges);
}
//~ End SupplyBag

//~ Begin Interact
bool AIDSupplyBag::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (TScriptInterface<ICharacterInterface> UsingCharacterInterface = InSourceInteractInterface.GetObject())
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		if (CurrentCharges > 0 && K2_CanCharacterUse(UsingCharacterInterface) && IDGameMode->K2_CanCharacterUseSupplyBag(UsingCharacterInterface, this))
		{
			OutInteractDuration = InteractDelay;

			return true;
		}
	}
	return false;
}

bool AIDSupplyBag::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (TScriptInterface<ICharacterInterface> UsingCharacterInterface = NativeInteractData.SourceActor)
	{
		if (!bWasCancelled)
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

			check(IDGameMode);

			if (CurrentCharges > 0 && K2_CanCharacterUse(UsingCharacterInterface) && IDGameMode->K2_CanCharacterUseSupplyBag(UsingCharacterInterface, this))
			{
				HandleCharacterUse(UsingCharacterInterface);
			}
		}
		return true;
	}
	return false;
}

void AIDSupplyBag::OnReceiveLocalFocus() // IInteractInterface
{
	BagMeshComponent->SetCustomDepthStencilValue(10);
}

void AIDSupplyBag::OnLostLocalFocus() // IInteractInterface
{
	BagMeshComponent->SetCustomDepthStencilValue(8);
}
//~ End Interact
