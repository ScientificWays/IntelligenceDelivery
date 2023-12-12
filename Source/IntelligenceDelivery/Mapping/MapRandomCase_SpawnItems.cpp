// Scientific Ways

#include "Mapping/MapRandomCase_SpawnItems.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Mapping/ItemSpawner.h"

AMapRandomCase_SpawnItems::AMapRandomCase_SpawnItems(const FObjectInitializer& InObjectInitializer)
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_MapRandomCase_SpawnItems.T_MapRandomCase_SpawnItems'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Cases
void AMapRandomCase_SpawnItems::GetKeyArray(TArray<FName>& OutArray) const // AMapRandomCase_Base
{
	CaseSpawnItemsMap.GenerateKeyArray(OutArray);
}

void AMapRandomCase_SpawnItems::GetWeightArray(TArray<float>& OutArray) const // AMapRandomCase_Base
{
	AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();
	check(IDGameMode);

	AAnalyst* Analyst = IDGameMode->GetAnalyst();
	check(Analyst);

	for (const TPair<FName, FMapRandomCaseData_SpawnItems>& SamplePair : CaseSpawnItemsMap)
	{
		float SampleWeigth = SamplePair.Value.CaseWeight + SamplePair.Value.CaseWeightBonusMul * Analyst->GetCurrentItemSpawnBonus();
		OutArray.Add(SampleWeigth);
	}
}

void AMapRandomCase_SpawnItems::OnRandomCaseTrigger(const FName& InCase) // AMapRandomCase
{
	if (FMapRandomCaseData_SpawnItems* SampleSpawnItemsData = CaseSpawnItemsMap.Find(InCase))
	{
		for (TObjectPtr<AItemSpawner> SampleItemSpawner : SampleSpawnItemsData->ItemSpawnerArray)
		{
			if (SampleItemSpawner)
			{
				SampleItemSpawner->SpawnItem();
			}
		}
	}
}
//~ End Cases
