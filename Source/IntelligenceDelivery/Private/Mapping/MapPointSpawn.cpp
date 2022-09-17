// Scientific Ways

#include "Mapping/MapPointSpawn.h"

#include "Framework/FrameworkFunctionLibrary.h"

AMapPointSpawn::AMapPointSpawn()
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_MapPointSpawn.T_MapPointSpawn'"));

		BillboardComponent->SetSprite(BillboardTextureObject.Get());

		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

void AMapPointSpawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UFrameworkFunctionLibrary::SpawnActorArray.Add(this);
}
