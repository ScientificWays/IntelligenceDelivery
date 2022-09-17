// Scientific Ways

#include "Procedural/GeneratedDetailActor.h"

AGeneratedDetailActor::AGeneratedDetailActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SetCanBeDamaged(false);

	bNetLoadOnClient = false;

	/*bReplicates = true;

	NetCullDistanceSquared = 20000.0f * 20000.0f;

	NetUpdateFrequency = 1.0f;

	MinNetUpdateFrequency = 0.1f;*/
}
