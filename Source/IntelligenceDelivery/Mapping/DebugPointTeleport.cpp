// Scientific Ways

#include "Mapping/DebugPointTeleport.h"

ADebugPointTeleport::ADebugPointTeleport()
{
	TeleportDebugLabel = TEXT("TestLabel");
}

//~ Begin Editor
#if WITH_EDITOR
void ADebugPointTeleport::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (ADebugPointTeleport* OldBaseMappingActor = Cast<ADebugPointTeleport>(InOldActor))
	{
		TeleportDebugLabel = OldBaseMappingActor->TeleportDebugLabel;
	}
}
#endif // WITH_EDITOR
//~ End Editor
