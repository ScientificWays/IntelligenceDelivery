// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "MapRandomCase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRandomCaseEventSignature, FName, InCaseIndex);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AMapRandomCase : public AMappingActor_Base
{
	GENERATED_BODY()

public:

	AMapRandomCase(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Cases
public:
	
	UFUNCTION(Category = "Cases", BlueprintCallable)
	const TMap<FName, float>& GetCaseWeightMap() const { return CaseWeightMap; }
	
	UFUNCTION(Category = "Cases", BlueprintCallable)
	bool ShouldPickOnBeginPlay() const { return bPickOnBeginPlay; }
	
	UFUNCTION(Category = "Cases", BlueprintCallable)
	void PickRandom();

	UPROPERTY(Category = "Cases", BlueprintAssignable)
	FRandomCaseEventSignature OnRandomCasePickDelegate;

protected:

	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	TMap<FName, float> CaseWeightMap;

	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	bool bPickOnBeginPlay;

	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	bool bUseGameModeSeed;

	UPROPERTY(Category = "Properties | Cases", EditAnywhere, meta = (EditCondition = "!bUseGameModeSeed"))
	bool bUseOverrideSeed;

	UPROPERTY(Category = "Properties | Cases", EditAnywhere, meta = (EditCondition = "!bUseGameModeSeed && bUseOverrideSeed"))
	int32 OverrideSeed;
//~ End Cases
};
