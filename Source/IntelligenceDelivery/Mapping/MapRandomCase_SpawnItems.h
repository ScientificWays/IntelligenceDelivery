// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MapRandomCase_Base.h"

#include "MapRandomCase_SpawnItems.generated.h"

USTRUCT(BlueprintType)
struct FMapRandomCaseData_SpawnItems
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Case", BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "0"))
	float CaseWeight = 1.0f;
		
	UPROPERTY(Category = "Case", BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "0"))
	float CaseWeightBonusMul = 1.0f;
		
	UPROPERTY(Category = "Case", BlueprintReadOnly, EditAnywhere)
	TArray<TObjectPtr<class AItemSpawner>> ItemSpawnerArray = TArray<TObjectPtr<class AItemSpawner>>();
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapRandomCase_SpawnItems : public AMapRandomCase_Base
{
	GENERATED_BODY()

public:

	AMapRandomCase_SpawnItems(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Cases
public:
	
	UFUNCTION(Category = "Cases", BlueprintCallable)
	const TMap<FName, FMapRandomCaseData_SpawnItems>& GetCaseSpawnItemsMap() const { return CaseSpawnItemsMap; }

protected:
	virtual void GetKeyArray(TArray<FName>& OutArray) const override; // AMapRandomCase_Base
	virtual void GetWeightArray(TArray<float>& OutArray) const override; // AMapRandomCase_Base

	virtual void OnRandomCaseTrigger(const FName& InCase); // AMapRandomCase_Base

	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	TMap<FName, FMapRandomCaseData_SpawnItems> CaseSpawnItemsMap;
//~ End Cases
};
