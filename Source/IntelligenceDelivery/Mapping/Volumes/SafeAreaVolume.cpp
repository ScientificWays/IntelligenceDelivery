// Scientific Ways

#include "Mapping/Volumes/SafeAreaVolume.h"

#include "Framework/FrameworkFunctionLibrary.h"

ASafeAreaVolume::ASafeAreaVolume()
{
	
}

void ASafeAreaVolume::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UFrameworkFunctionLibrary::SafeAreaActorArray.Add(this);
}
