// Scientific Ways

#include "Mapping/NavHint.h"

ANavHint::ANavHint()
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_NavHint.T_NavHint'"));

		BillboardComponent->SetSprite(BillboardTextureObject.Get());

		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Initialize
void ANavHint::PostInitializeComponents()
{
	Super::PostInitializeComponents();


}
//~ End Initialize
