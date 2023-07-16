// Scientific Ways

#include "Mapping/Volumes/IDTriggerVolume_Base.h"

AIDTriggerVolume_Base::AIDTriggerVolume_Base()
{
	PrimaryActorTick.bCanEverTick = false;

	GetBrushComponent()->bReceivesDecals = false;
	GetBrushComponent()->SetCollisionProfileName(TEXT("Trigger"));

	bReplicates = true;
	NetUpdateFrequency = 1.0f;
	MinNetUpdateFrequency = 0.1f;
	SetReplicatingMovement(true);

	bEnableAutoLODGeneration = false;

#if WITH_EDITORONLY_DATA
	bIsSpatiallyLoaded = false;

	GetBrushComponent()->bEnableAutoLODGeneration = false;

	bDisplayShadedVolume = true;
	ShadedVolumeOpacityValue = 0.1f;
#endif // WITH_EDITORONLY_DATA

	bEnabled = true;
}

//~ Begin Initialize
void AIDTriggerVolume_Base::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();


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

	if (bEnabled)
	{
		GetBrushComponent()->SetGenerateOverlapEvents(true);
		OnEnabledDelegate.Broadcast();
	}
	else
	{
		GetBrushComponent()->SetGenerateOverlapEvents(false);
		OnDisabledDelegate.Broadcast();
	}
}
//~ End Common
