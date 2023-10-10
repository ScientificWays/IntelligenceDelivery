// Scientific Ways

#include "Mapping/MapPointSpawn.h"

#include "Framework/FrameworkFunctionLibrary.h"

AMapPointSpawn::AMapPointSpawn(const FObjectInitializer& InObjectInitializer)
{
	MinPercentage = 0.0f;
	MaxPercentage = 100.0f;
	bSkipForProcedural = false;

#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_MapPointSpawn.T_MapPointSpawn'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Editor
#if WITH_EDITOR
void AMapPointSpawn::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);
	
	if (AMapPointSpawn* OldMapPointSpawn = Cast<AMapPointSpawn>(InOldActor))
	{
		TeamSet = OldMapPointSpawn->TeamSet;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void AMapPointSpawn::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	
}
//~ End Initialize
