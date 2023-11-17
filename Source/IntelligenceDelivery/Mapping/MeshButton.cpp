// Scientific Ways

#include "Mapping/MeshButton.h"

#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

AMeshButton::AMeshButton(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("RootComponent")).DoNotCreateDefaultSubobject(TEXT("BillboardComponent")).DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
	SetHidden(false);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->Mobility = EComponentMobility::Movable;
	RootComponent = StaticMeshComponent;

	bReplicates = true;
	NetUpdateFrequency = 10.0f;

	bEnableAutoLODGeneration = false;
#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false;
#endif // WITH_EDITORONLY_DATA

	InteractDuration = 0.2f;

	bToggle = true;
	bPressed = false;
	bAutoRelease = false;
	AutoReleaseDelay = 2.5f;
}

//~ Begin Editor
#if WITH_EDITOR
void AMeshButton::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();


	}
}

void AMeshButton::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (AMeshButton* OldMeshButton = Cast<AMeshButton>(InOldActor))
	{
		StaticMeshComponent->SetStaticMesh(OldMeshButton->StaticMeshComponent->GetStaticMesh());
		InteractDuration = OldMeshButton->InteractDuration;
		bToggle = OldMeshButton->bToggle;
		bAutoRelease = OldMeshButton->bAutoRelease;
		AutoReleaseDelay = OldMeshButton->AutoReleaseDelay;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Replication
void AMeshButton::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

//~ Begin Toggle
	DOREPLIFETIME(ThisClass, bPressed);
	DOREPLIFETIME(ThisClass, bLocked);
//~ End Toggle
}
//~ End Replication

//~ Begin Initialize
void AMeshButton::OnConstruction(const FTransform& InTransform) // AActor
{
	
}

void AMeshButton::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		if (bStartLocked)
		{
			bLocked = true;
			UpdateLocked();
		}
	}
}
//~ End Initialize

//~ Begin Interact
bool AMeshButton::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const
{
	if (const AIDCharacter_Base* UsingCharacter = Cast<const AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		if (!IsLocked() && IDGameState->K2_CanCharacterPressButton(UsingCharacter, this))
		{
			OutInteractDuration = InteractDuration;
			return true;
		}
	}
	return false;
}

bool AMeshButton::OnReceiveInteractFinish(const bool bInWasCancelled)
{
	if (AIDCharacter_Base* UsingCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bInWasCancelled)
		{
			if (bToggle)
			{
				TryToggle();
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
ETryResult AMeshButton::TryPress()
{
	check(HasAuthority());

	if (IsLocked() || IsPressed())
	{
		return ETryResult::Failure;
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
	return ETryResult::Success;
}

ETryResult AMeshButton::TryRelease()
{
	check(HasAuthority());

	if (IsLocked() || !IsPressed())
	{
		return ETryResult::Failure;
	}
	bPressed = false;

	FTimerManager& TimerManager = GetWorldTimerManager();
	TimerManager.ClearTimer(AutoReleaseDelayHandle);

	UpdatePressed();

	return ETryResult::Success;
}

ETryResult AMeshButton::TryToggle()
{
	check(HasAuthority());

	if (bPressed)
	{
		return TryRelease();
	}
	else
	{
		return TryPress();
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
		K2_OnPress();
		OnPressDelegate.Broadcast();
	}
	else
	{
		K2_OnRelease();
		OnReleaseDelegate.Broadcast();
	}
}

void AMeshButton::OnRep_Pressed()
{
	UpdatePressed();
}
//~ End Toggle

//~ Begin Lock
void AMeshButton::Lock()
{
	check(HasAuthority());

	bLocked = true;
	UpdateLocked();
}

void AMeshButton::UnLock()
{
	check(HasAuthority());

	bLocked = false;
	UpdateLocked();
}

void AMeshButton::UpdateLocked()
{
	if (IsLocked())
	{
		K2_OnLock();
		OnLockDelegate.Broadcast();
	}
	else
	{
		K2_OnUnLock();
		OnUnLockDelegate.Broadcast();
	}
	ForceNetUpdate();
}

void AMeshButton::OnRep_Locked()
{
	UpdateLocked();
}
//~ End Lock
