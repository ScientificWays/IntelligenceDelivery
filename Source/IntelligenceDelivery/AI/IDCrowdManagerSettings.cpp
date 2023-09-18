// Scientific Ways

#include "AI/IDCrowdManagerSettings.h"

//~ Begin Editor
#if WITH_EDITOR
void UIDCrowdManagerSettings::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	SaveConfig();
}
#endif // WITH_EDITOR
//~ End Editor
