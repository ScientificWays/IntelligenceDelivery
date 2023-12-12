// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MapRandomCase_Base.h"

#include "MapRandomCase_DestroyActors.generated.h"

USTRUCT(BlueprintType)
struct FMapRandomCaseData_DestroyActors
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Case", BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "0"))
	float CaseWeight = 1.0f;
		
	UPROPERTY(Category = "Case", BlueprintReadOnly, EditAnywhere)
	TArray<TObjectPtr<AActor>> ActorsToDestroyArray = TArray<TObjectPtr<AActor>>();
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapRandomCase_DestroyActors : public AMapRandomCase_Base
{
	GENERATED_BODY()

public:

	AMapRandomCase_DestroyActors(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Cases
public:
	
	UFUNCTION(Category = "Cases", BlueprintCallable)
	const TMap<FName, FMapRandomCaseData_DestroyActors>& GetCaseDestroyActorsMap() const { return CaseDestroyActorsMap; }
	
protected:
	virtual void GetKeyArray(TArray<FName>& OutArray) const override; // AMapRandomCase_Base
	virtual void GetWeightArray(TArray<float>& OutArray) const override; // AMapRandomCase_Base

	virtual void OnRandomCaseTrigger(const FName& InCase); // AMapRandomCase_Base

	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	TMap<FName, FMapRandomCaseData_DestroyActors> CaseDestroyActorsMap;
//~ End Cases
};
