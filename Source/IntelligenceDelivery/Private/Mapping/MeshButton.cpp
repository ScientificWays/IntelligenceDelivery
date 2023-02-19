// Scientific Ways

#include "Mapping/MeshButton.h"

#include "Framework/IDGameMode.h"

#include "Interfaces/CharacterInterface.h"

AMeshButton::AMeshButton()
{
	SetHidden(false);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent->Mobility = EComponentMobility::Movable;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->Mobility = EComponentMobility::Movable;
	StaticMeshComponent->SetCanEverAffectNavigation(false);

	bReplicates = true;
	NetUpdateFrequency = 10.0f;

	bEnableAutoLODGeneration = false;
#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false;
#endif // WITH_EDITORONLY_DATA

	InteractDuration = 0.2f;

	bToggle = true;
	AutoReleaseDelay = 2.5f;
}

//~ Begin Initialize
void AMeshButton::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Toggle
	DOREPLIFETIME(AMeshButton, bPressed);
//~ End Toggle
}

void AMeshButton::OnConstruction(const FTransform& InTransform) // AActor
{
	
}
void AMeshButton::BeginPlay() // AActor
{
	Super::BeginPlay();

	
}
//~ End Initialize

//~ Begin Interact
bool AMeshButton::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (TScriptInterface<ICharacterInterface> SourceCharacterInterface = InSourceInteractInterface.GetObject())
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		if (IDGameMode->K2_CanCharacterUseButton(SourceCharacterInterface, this))
		{
			OutInteractDuration = InteractDuration;

			return true;
		}
	}
	return false;
}

bool AMeshButton::TryFinishReceiveInteract(const bool bWasCancelled)
{
	if (TScriptInterface<ICharacterInterface> UsingCharacterInterface = NativeInteractData.SourceActor)
	{
		if (!bWasCancelled)
		{
			if (bToggle)
			{
				Toggle();
			}
			else
			{
				TryPress();
			}
		}
		return true;
	}
	return false;
}
//~ End Interact

//~ Begin Toggle
bool AMeshButton::TryPress()
{
	check(HasAuthority());

	if (bPressed)
	{
		return false;
	}
	bPressed = true;

	UpdatePressed();

	if (bAutoRelease)
	{
		FTimerManager& TimerManager = GetWorldTimerManager();

		check(!AutoReleaseDelayHandle.IsValid());

		TimerManager.ClearTimer(AutoReleaseDelayHandle);

		TimerManager.SetTimer(AutoReleaseDelayHandle, this, &AMeshButton::OnAutoRelease, AutoReleaseDelay, false);
	}
	return true;
}

bool AMeshButton::TryRelease()
{
	check(HasAuthority());

	if (!bPressed)
	{
		return false;
	}
	bPressed = false;

	FTimerManager& TimerManager = GetWorldTimerManager();

	TimerManager.ClearTimer(AutoReleaseDelayHandle);

	UpdatePressed();

	return true;
}

void AMeshButton::Toggle()
{
	check(HasAuthority());

	if (bPressed)
	{
		TryRelease();
	}
	else
	{
		TryPress();
	}
}

void AMeshButton::OnAutoRelease()
{
	TryRelease();
}

void AMeshButton::UpdatePressed()
{
	if (bPressed)
	{
		OnPressDelegate.Broadcast();
	}
	else
	{
		OnReleaseDelegate.Broadcast();
	}
}

void AMeshButton::OnRep_Pressed()
{
	UpdatePressed();
}
//~ End Toggle
