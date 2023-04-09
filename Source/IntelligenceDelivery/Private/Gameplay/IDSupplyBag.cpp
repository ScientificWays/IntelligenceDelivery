// Scientific Ways

#include "Gameplay/IDSupplyBag.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

AIDSupplyBag::AIDSupplyBag()
{
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;
	SetReplicateMovement(true);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	/*BagMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BagMeshComponent"));
	BagMeshComponent->bRenderCustomDepth = true;
	BagMeshComponent->CustomDepthStencilValue = 8;
	BagMeshComponent->SetCollisionProfileName(FName("Item"));
	BagMeshComponent->bFillCollisionUnderneathForNavmesh = false;
	BagMeshComponent->SetupAttachment(RootComponent);*/

	MaxCharges = 1;
	InitialCharges = 0;

	InteractDelay = 1.0f;
}

//~ Begin Initialize
void AIDSupplyBag::OnConstruction(const FTransform& InTransform) // AActor
{
#if WITH_EDITOR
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

		if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDSupplyBag, InitialCharges))
		{
			InitialCharges = FMath::Min(InitialCharges, MaxCharges);
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(AIDSupplyBag, MaxCharges))
		{
			InitialCharges = FMath::Min(InitialCharges, MaxCharges);
		}
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Mesh
void AIDSupplyBag::UpdateStateMeshes(const TArray<UStaticMesh*>& InArray)
{
	for (TObjectPtr<UStaticMeshComponent>& SampleComponent : StateMeshComponentArray)
	{
		if (SampleComponent)
		{
			SampleComponent->DestroyComponent();
		}
	}
	StateMeshComponentArray.Empty(InArray.Num());

	for (UStaticMesh* SampleMesh : InArray)
	{
		TObjectPtr<UStaticMeshComponent>& SampleComponent = StateMeshComponentArray.Add_GetRef(NewObject<UStaticMeshComponent>(this));
		SampleComponent->SetStaticMesh(SampleMesh);
		SampleComponent->bRenderCustomDepth = true;
		SampleComponent->CustomDepthStencilValue = 8;
		SampleComponent->SetCollisionProfileName(FName("Item"));
		SampleComponent->bFillCollisionUnderneathForNavmesh = false;
		SampleComponent->SetupAttachment(RootComponent);

		SampleComponent->RegisterComponent();
	}
	HasLocalFocus() ? OnReceiveLocalFocus() : OnLostLocalFocus();
}
//~ End Mesh

//~ Begin Charges
void AIDSupplyBag::HandleCharacterUse(AIDCharacter_Base* InCharacter)
{
	SetCurrentCharges(CurrentCharges - 1);

	K2_OnCharacterUse(InCharacter);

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

	if (FSupplyBagStateData* StateData = StateDataForChargesNumMap.Find(CurrentCharges))
	{
		UpdateStateMeshes(StateData->MeshArray);
	}
}

bool AIDSupplyBag::K2_CanCharacterUse_Implementation(AIDCharacter_Base* InCharacter)
{
	return true;
}

void AIDSupplyBag::OnRep_CurrentCharges()
{
	SetCurrentCharges(CurrentCharges);
}
//~ End Charges

//~ Begin Interact
bool AIDSupplyBag::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (AIDCharacter_Base* UsingCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		if (CurrentCharges > 0 && K2_CanCharacterUse(UsingCharacter) && IDGameMode->K2_CanCharacterUseSupplyBag(UsingCharacter, this))
		{
			OutInteractDuration = InteractDelay;

			return true;
		}
	}
	return false;
}

bool AIDSupplyBag::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (AIDCharacter_Base* UsingCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bWasCancelled)
		{
			AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

			check(IDGameMode);

			if (CurrentCharges > 0 && K2_CanCharacterUse(UsingCharacter) && IDGameMode->K2_CanCharacterUseSupplyBag(UsingCharacter, this))
			{
				HandleCharacterUse(UsingCharacter);
			}
		}
		return true;
	}
	return false;
}

void AIDSupplyBag::OnReceiveLocalFocus() // IInteractInterface
{
	for (TObjectPtr<UStaticMeshComponent>& SampleComponent : StateMeshComponentArray)
	{
		if (SampleComponent)
		{
			SampleComponent->SetCustomDepthStencilValue(10);
		}
	}
}

void AIDSupplyBag::OnLostLocalFocus() // IInteractInterface
{
	for (TObjectPtr<UStaticMeshComponent>& SampleComponent : StateMeshComponentArray)
	{
		if (SampleComponent)
		{
			SampleComponent->SetCustomDepthStencilValue(8);
		}
	}
}
//~ End Interact
