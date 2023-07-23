// Scientific Ways

#include "Mapping/MapRandomCase_Generic.h"

AMapRandomCase_Generic::AMapRandomCase_Generic(const FObjectInitializer& InObjectInitializer)
{
	
}

//~ Begin Cases
void AMapRandomCase_Generic::GetKeyArray(TArray<FName>& OutArray) const // AMapRandomCase_Base
{
	CaseWeightMap.GenerateKeyArray(OutArray);
}

void AMapRandomCase_Generic::GetWeightArray(TArray<float>& OutArray) const // AMapRandomCase_Base
{
	for (TPair<FName, FMapRandomCaseData_Generic> SamplePair : CaseWeightMap)
	{
		OutArray.Add(SamplePair.Value.CaseWeight);
	}
}
//~ End Cases
