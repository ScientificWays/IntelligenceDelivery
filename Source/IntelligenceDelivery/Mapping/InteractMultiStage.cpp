// Scientific Ways

#include "Mapping/InteractMultiStage.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

AInteractMultiStage::AInteractMultiStage(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("RootComponent")).DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	SetHidden(false);

	bNetLoadOnClient = true;
	bReplicates = true;
	SetNetUpdateFrequency(1.0f);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->Mobility = EComponentMobility::Static;
	RootComponent = StaticMeshComponent;

	InteractSubTaskNum = 4;
	InteractSubTaskDuration = 5.0f;
	InteractCurrentStage = 0;
}

//~ Begin Editor
#if WITH_EDITOR
void AInteractMultiStage::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		
	}
}

void AInteractMultiStage::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (AInteractMultiStage* OldInteractMultiStage = Cast<AInteractMultiStage>(InOldActor))
	{
		StaticMeshComponent->SetStaticMesh(OldInteractMultiStage->StaticMeshComponent->GetStaticMesh());
		InteractSubTaskNum = OldInteractMultiStage->InteractSubTaskNum;
		InteractSubTaskDuration = OldInteractMultiStage->InteractSubTaskDuration;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Replication
void AInteractMultiStage::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);


}
//~ End Replication

//~ Begin Initialize
void AInteractMultiStage::OnConstruction(const FTransform& InTransform) // AActor
{
	
}

void AInteractMultiStage::BeginPlay() // AActor
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Interact
bool AInteractMultiStage::BP_CanInteract_Implementation(const AIDCharacter_Base* InSourceCharacter) const
{
	return true;
}

bool AInteractMultiStage::TryFinishInteractSubTask(AIDCharacter_Base* InSourceCharacter)
{
	if (InteractCurrentStage >= InteractSubTaskNum || !BP_CanInteract(InSourceCharacter))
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

bool AInteractMultiStage::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const
{
	if (const AIDCharacter_Base* UsingCharacter = Cast<const AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		if (InteractCurrentStage < InteractSubTaskNum && BP_CanInteract(UsingCharacter))
		{
			OutInteractDuration = InteractSubTaskDuration;
			return true;
		}
	}
	return false;
}

bool AInteractMultiStage::OnReceiveInteractFinish(const bool bInWasCancelled)
{
	if (AIDCharacter_Base* UsingCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bInWasCancelled)
		{
			TryFinishInteractSubTask(UsingCharacter);
		}
		return true;
	}
	return false;
}
//~ End Interact
