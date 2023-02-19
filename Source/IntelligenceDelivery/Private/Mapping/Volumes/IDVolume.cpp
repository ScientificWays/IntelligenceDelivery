// Scientific Ways

#include "Mapping/Volumes/IDVolume.h"

AIDVolume::AIDVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	GetBrushComponent()->bReceivesDecals = false;
	GetBrushComponent()->SetCollisionProfileName(TEXT("Trigger"));

	bReplicates = true;
	NetUpdateFrequency = 1.0f;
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
void AIDVolume::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();


}

void AIDVolume::BeginPlay() // AActor
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Area
bool AIDVolume::IsActorInside(AActor* InActor) const
{
	return EncompassesPoint(InActor->GetActorLocation());
}
//~ End Area
