// Scientific Ways

#include "Mapping/MapSettings.h"

#include "Framework/FrameworkFunctionLibrary.h"

AMapSettings::AMapSettings(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_MapSettings.T_MapSettings'"));

		BillboardComponent->SetSprite(BillboardTextureObject.Get());

		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

void AMapSettings::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UFrameworkFunctionLibrary::MapSettingsActor = this;
}
