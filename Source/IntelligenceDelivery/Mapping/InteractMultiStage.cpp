// Scientific Ways

#include "Mapping/InteractMultiStage.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

AInteractMultiStage::AInteractMultiStage(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	SetHidden(false);

	bNetLoadOnClient = true;
	bReplicates = true;
	NetUpdateFrequency = 1.0f;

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
bool AInteractMultiStage::K2_CanInteract_Implementation(AIDCharacter_Base* InSourceCharacter) const
{
	return true;
}

bool AInteractMultiStage::TryFinishInteractSubTask(AIDCharacter_Base* InSourceCharacter)
{
	if (InteractCurrentStage >= InteractSubTaskNum - 1 || !K2_CanInteract(InSourceCharacter))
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
	if (AIDCharacter_Base* UsingCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		if (InteractCurrentStage < InteractSubTaskNum && K2_CanInteract(UsingCharacter))
		{
			OutInteractDuration = InteractSubTaskDuration;
			return true;
		}
	}
	return false;
}

bool AInteractMultiStage::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (AIDCharacter_Base* UsingCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bWasCancelled)
		{
			TryFinishInteractSubTask(UsingCharacter);
		}
		return true;
	}
	return false;
}
//~ End Interact
