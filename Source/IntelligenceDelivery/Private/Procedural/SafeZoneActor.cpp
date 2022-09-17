// Scientific Ways

#include "Procedural/SafeZoneActor.h"

ASafeZoneActor::ASafeZoneActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SetCanBeDamaged(false);

	bNetLoadOnClient = false;

	bReplicates = true;

	NetCullDistanceSquared = 20000.0f * 20000.0f;

	NetUpdateFrequency = 1.0f;

	MinNetUpdateFrequency = 0.1f;

	SafeZoneCurrentRootComponent = CreateDefaultSubobject<USceneComponent>("SafeZoneCurrentRootComponent");

	SetRootComponent(SafeZoneCurrentRootComponent);

	SafeZoneAreaTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("SafeZoneAreaTrigger"));

	SafeZoneAreaTrigger->SetupAttachment(RootComponent);

	SafeZoneNextRootComponent = CreateDefaultSubobject<USceneComponent>("SafeZoneNextRootComponent");

	SafeZoneNextRootComponent->SetupAttachment(RootComponent);
}

void ASafeZoneActor::Initialize(const bool bNextSafeZone)
{
	if (bNextSafeZone)
	{
		AddActorWorldOffset(SafeZoneCurrentRootComponent->GetComponentLocation() - SafeZoneNextRootComponent->GetComponentLocation());
	}
}
