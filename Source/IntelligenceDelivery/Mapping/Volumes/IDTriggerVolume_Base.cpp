// Scientific Ways

#include "Mapping/Volumes/IDTriggerVolume_Base.h"

AIDTriggerVolume_Base::AIDTriggerVolume_Base()
{
	PrimaryActorTick.bCanEverTick = false;

	GetBrushComponent()->bReceivesDecals = false;
	GetBrushComponent()->SetCollisionProfileName(TEXT("Trigger"));

	bNetLoadOnClient = false;
	bReplicates = false;
	NetUpdateFrequency = 1.0f;
	MinNetUpdateFrequency = 0.1f;
	SetReplicatingMovement(false);

	bEnableAutoLODGeneration = false;

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false;

	GetBrushComponent()->bEnableAutoLODGeneration = false;

	bDisplayShadedVolume = true;
	ShadedVolumeOpacityValue = 0.1f;
#endif // WITH_EDITORONLY_DATA

	bEnabled = true;

	bDestroyAfterBeginOverlap = false;
	bDestroyAfterEndOverlap = false;
}

//~ Begin Initialize
void AIDTriggerVolume_Base::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();


}

void AIDTriggerVolume_Base::OnConstruction(const FTransform& InTransform) // AActor
{
	Super::OnConstruction(InTransform);

	OnSetEnabled();
}

void AIDTriggerVolume_Base::BeginPlay() // AActor
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Volume
bool AIDTriggerVolume_Base::IsActorInside(AActor* InActor) const
{
	return EncompassesPoint(InActor->GetActorLocation());
}
//~ End Volume

//~ Begin Common
void AIDTriggerVolume_Base::SetEnabled(const bool bNewEnabled)
{
	if (bEnabled == bNewEnabled)
	{
		return;
	}
	bEnabled = bNewEnabled;
	OnSetEnabled();

	if (bEnabled)
	{
		OnEnabledDelegate.Broadcast();
	}
	else
	{
		OnDisabledDelegate.Broadcast();
	}
}

void AIDTriggerVolume_Base::OnSetEnabled()
{
	GetBrushComponent()->SetGenerateOverlapEvents(bEnabled);
}
//~ End Common

//~ Begin Trigger
void AIDTriggerVolume_Base::NotifyActorBeginOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorBeginOverlap(InOtherActor);

	if (bDestroyAfterBeginOverlap)
	{
		Destroy();
	}
}

void AIDTriggerVolume_Base::NotifyActorEndOverlap(AActor* InOtherActor) // AActor
{
	Super::NotifyActorEndOverlap(InOtherActor);

	if (bDestroyAfterEndOverlap)
	{
		Destroy();
	}
}
//~ End Trigger
