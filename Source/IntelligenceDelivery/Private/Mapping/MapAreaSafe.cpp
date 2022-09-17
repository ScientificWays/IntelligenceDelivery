// Scientific Ways

#include "Mapping/MapAreaSafe.h"

#include "Framework/FrameworkFunctionLibrary.h"

AMapAreaSafe::AMapAreaSafe()
{
	
}

void AMapAreaSafe::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UFrameworkFunctionLibrary::SafeAreaActorArray.Add(this);
}
