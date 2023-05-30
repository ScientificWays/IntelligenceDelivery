// Scientific Ways

#include "Mapping/ItemSpawnTemplate.h"

#include "Mapping/ItemSpawn.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/FrameworkFunctionLibrary.h"

AItemSpawnTemplate::AItemSpawnTemplate(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_ItemSpawnTemplate.T_ItemSpawnTemplate'"));

		BillboardComponent->SetSprite(BillboardTextureObject.Get());

		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Initialize
void AItemSpawnTemplate::BeginPlay()
{
	Super::BeginPlay();

	if (bSpawnOnBeginPlay)
	{
		SpawnTemplate();
	}
}

void AItemSpawnTemplate::PostInitializeComponents()
{
	Super::PostInitializeComponents();


}

void AItemSpawnTemplate::SpawnTemplate()
{
	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

	check(IDGameMode);

	AAnalyst* Analyst = IDGameMode->GetAnalyst();

	TArray<float> ItemWeightArray;

	TArray<AItemSpawn*> ItemActorArray;

	for (FItemSpawnTemplateVariantData& SampleVariantData : TemplateVariantArray)
	{
		float SampleWeigth = SampleVariantData.BaseProbability + SampleVariantData.BonusAffectedProbabilityAdditive * Analyst->GetCurrentItemSpawnBonus();

		ItemWeightArray.Add(SampleWeigth);
	}
	int32 TemplateIndex = UFrameworkFunctionLibrary::GetRandomIndexFromWeightArray(ItemWeightArray);

	check(TemplateVariantArray.IsValidIndex(TemplateIndex));

	FItemSpawnTemplateVariantData& FinalVariantData = TemplateVariantArray[TemplateIndex];

	for (AItemSpawn* SampleItemSpawn : FinalVariantData.ActorArray)
	{
		SampleItemSpawn->SpawnItem();
	}
	if (bRemoveTemplateAfterSpawn)
	{
		Destroy();
	}
}
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
void AItemSpawnTemplate::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent)
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		
	}
}
#endif // WITH_EDITOR
//~ End Editor	
