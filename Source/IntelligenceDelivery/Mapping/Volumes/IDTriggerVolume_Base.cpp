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

//~ Begin Overlaps
bool AIDTriggerVolume_Base::IsActorInsideVolume(const AVolume* InVolume, AActor* InActor)
{
	return (InVolume && InActor) ? InVolume->EncompassesPoint(InActor->GetActorLocation()) : false;
}

bool AIDTriggerVolume_Base::IsAllActorsInsideVolume(const AVolume* InVolume, TArray<AActor*> InActorArray)
{
	if (InVolume == nullptr)
	{
		return false;
	}
	for (AActor* SampleActor : InActorArray)
	{
		if (!InVolume->EncompassesPoint(SampleActor->GetActorLocation()))
		{
			return false;
		}
	}
	return true;
}

bool AIDTriggerVolume_Base::IsAnyActorInsideVolume(const AVolume* InVolume, TArray<AActor*> InActorArray)
{
	if (InVolume == nullptr)
	{
		return false;
	}
	for (AActor* SampleActor : InActorArray)
	{
		if (InVolume->EncompassesPoint(SampleActor->GetActorLocation()))
		{
			return true;
		}
	}
	return false;
}

bool AIDTriggerVolume_Base::IsAllActorsOverlapVolume(const AVolume* InVolume, TArray<AActor*> InActorArray)
{
	if (InVolume == nullptr)
	{
		return false;
	}
	for (AActor* SampleActor : InActorArray)
	{
		if (!InVolume->IsOverlappingActor(SampleActor))
		{
			return false;
		}
	}
	return true;
}

bool AIDTriggerVolume_Base::IsAnyActorOverlapsVolume(const AVolume* InVolume, TArray<AActor*> InActorArray)
{
	if (InVolume == nullptr)
	{
		return false;
	}
	for (AActor* SampleActor : InActorArray)
	{
		if (InVolume->IsOverlappingActor(SampleActor))
		{
			return true;
		}
	}
	return false;
}
//~ End Overlaps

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
