// Scientific Ways

#include "AI/IDCrowdManagerSettings.h"

//~ Begin Editor
#if WITH_EDITOR
void UIDCrowdManagerSettings::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	//SaveConfig(CPF_Config, TEXT("C:/Users/stac8/Documents/Settings.ini"));
}
#endif // WITH_EDITOR
//~ End Editor
