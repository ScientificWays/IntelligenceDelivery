// Scientific Ways

#include "Mapping/MapRandomCase_DestroyActors.h"

#include "Framework/FrameworkFunctionLibrary.h"

AMapRandomCase_DestroyActors::AMapRandomCase_DestroyActors(const FObjectInitializer& InObjectInitializer)
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_MapRandomCase_DestroyActors.T_MapRandomCase_DestroyActors'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Cases
void AMapRandomCase_DestroyActors::GetKeyArray(TArray<FName>& OutArray) const // AMapRandomCase_Base
{
	CaseDestroyActorsMap.GenerateKeyArray(OutArray);
}

void AMapRandomCase_DestroyActors::GetWeightArray(TArray<float>& OutArray) const // AMapRandomCase_Base
{
	for (const TPair<FName, FMapRandomCaseData_DestroyActors>& SamplePair : CaseDestroyActorsMap)
	{
		OutArray.Add(SamplePair.Value.CaseWeight);
	}
}

void AMapRandomCase_DestroyActors::OnRandomCaseTrigger(const FName& InCase) // AMapRandomCase
{
	if (FMapRandomCaseData_DestroyActors* SampleDestroyActorsData = CaseDestroyActorsMap.Find(InCase))
	{
		for (TObjectPtr<AActor> SampleActor : SampleDestroyActorsData->ActorsToDestroyArray)
		{
			if (SampleActor)
			{
				SampleActor->Destroy();
			}
		}
	}
}
//~ End Cases
