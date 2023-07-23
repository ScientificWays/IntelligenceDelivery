// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MapRandomCase_Base.h"

#include "MapRandomCase_Generic.generated.h"

USTRUCT(BlueprintType)
struct FMapRandomCaseData_Generic
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Case", BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "0"))
	float CaseWeight = 1.0f;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapRandomCase_Generic : public AMapRandomCase_Base
{
	GENERATED_BODY()

public:

	AMapRandomCase_Generic(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Cases
public:
	
	UFUNCTION(Category = "Cases", BlueprintCallable)
	const TMap<FName, FMapRandomCaseData_Generic>& GetCaseWeightMap() const { return CaseWeightMap; }
	
protected:
	virtual void GetKeyArray(TArray<FName>& OutArray) const override; // AMapRandomCase_Base
	virtual void GetWeightArray(TArray<float>& OutArray) const override; // AMapRandomCase_Base

	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	TMap<FName, FMapRandomCaseData_Generic> CaseWeightMap;
//~ End Cases
};
