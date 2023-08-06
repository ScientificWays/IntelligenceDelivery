// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "MapRandomCase_Base.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRandomCaseSignature, const FName&, InCase);

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AMapRandomCase_Base : public AMappingActor_Base
{
	GENERATED_BODY()

public:

	AMapRandomCase_Base(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Cases
public:
	
	UFUNCTION(Category = "Cases", BlueprintCallable)
	bool ShouldPickOnBeginPlay() const { return bPickOnBeginPlay; }
	
	UFUNCTION(Category = "Cases", BlueprintCallable, meta = (KeyWords = "SpawnItems"))
	const FName& PickRandom();

	UPROPERTY(Category = "Cases", BlueprintAssignable, meta = (DisplayName = "On Random Case Pick"))
	FRandomCaseSignature OnRandomCasePickDelegate;

protected:
	virtual void GetKeyArray(TArray<FName>& OutArray) const {}
	virtual void GetWeightArray(TArray<float>& OutArray) const {}

	virtual void OnRandomCasePick(const FName& InCase) {}

	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	bool bPickOnBeginPlay;

	UPROPERTY(Category = "Properties | Cases", EditAnywhere, meta = (EditCondition = "!bForceRandomSeed"))
	bool bUseSessionSeed;

	// If bUseSessionSeed is true, this is used as additive, otherwise it is used as static seed
	UPROPERTY(Category = "Properties | Cases", EditAnywhere, meta = (EditCondition = "!bForceRandomSeed"))
	int32 BaseSeed;
	
	UPROPERTY(Category = "Properties | Cases", EditAnywhere)
	bool bForceRandomSeed;
//~ End Cases
};
