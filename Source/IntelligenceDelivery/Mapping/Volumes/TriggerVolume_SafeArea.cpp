// Scientific Ways

#include "Mapping/Volumes/TriggerVolume_SafeArea.h"

ATriggerVolume_SafeArea::ATriggerVolume_SafeArea()
{
	BrushColor.R = 240;
	BrushColor.G = 140;
	BrushColor.B = 255;
	BrushColor.A = 255;

	bCheckForAllTeamMembers = true;
}

void ATriggerVolume_SafeArea::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	
}
