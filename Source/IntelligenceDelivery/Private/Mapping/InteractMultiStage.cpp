// Scientific Ways

#include "Mapping/InteractMultiStage.h"

#include "Interfaces/CharacterInterface.h"

AInteractMultiStage::AInteractMultiStage(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	SetHidden(false);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Movable;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->Mobility = EComponentMobility::Movable;

	InteractSubTaskNum = 4;

	InteractSubTaskDuration = 5.0f;

	InteractCurrentStage = 0;
}

//~ Begin Initialize
void AInteractMultiStage::OnConstruction(const FTransform& InTransform) // AActor
{
	
}

void AInteractMultiStage::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	
}

void AInteractMultiStage::BeginPlay() // AActor
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Interact
bool AInteractMultiStage::K2_CanInteract_Implementation(const TScriptInterface<ICharacterInterface>& InSourceCharacterInterface) const
{
	return true;
}

bool AInteractMultiStage::TryFinishInteractSubTask(const TScriptInterface<ICharacterInterface>& InSourceCharacterInterface)
{
	if (InteractCurrentStage >= InteractSubTaskNum - 1 || !K2_CanInteract(InSourceCharacterInterface))
	{
		return false;
	}
	++InteractCurrentStage;

	OnStageFinishDelegate.Broadcast();

	if (InteractCurrentStage >= InteractSubTaskNum)
	{
		OnAllStagesFinishDelegate.Broadcast();
	}
	return true;
}

bool AInteractMultiStage::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (TScriptInterface<ICharacterInterface> UsingCharacterInterface = InSourceInteractInterface.GetObject())
	{
		if (InteractCurrentStage < InteractSubTaskNum && K2_CanInteract(UsingCharacterInterface))
		{
			OutInteractDuration = InteractSubTaskDuration;

			return true;
		}
	}
	return false;
}

bool AInteractMultiStage::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (TScriptInterface<ICharacterInterface> UsingCharacterInterface = NativeInteractData.SourceActor)
	{
		if (!bWasCancelled)
		{
			TryFinishInteractSubTask(UsingCharacterInterface);
		}
		return true;
	}
	return false;
}
//~ End Interact
