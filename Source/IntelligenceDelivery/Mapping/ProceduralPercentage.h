// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "ProceduralPercentage.generated.h"

USTRUCT(BlueprintType)
struct FPercentageGenerationSettings
{
	GENERATED_BODY()

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	TSubclassOf<class AActor> TargetClass = nullptr;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	FName OptionalFilterTag = NAME_None;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere, meta = (ClampMin = "-100.0", ClampMax = "100.0"))
	float Offset = -20.0f;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float Span = 20.0f;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere, meta = (ClampMin = "0", ClampMax = "5"))
	int32 RoundDigits = 0;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AProceduralPercentage : public AMappingActor_Base
{
	GENERATED_BODY()

public:

	AProceduralPercentage(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize
	
//~ Begin Common
public:

#if WITH_EDITOR
	UFUNCTION(Category = "Properties", BlueprintCallable, CallInEditor)
	void UpdatePercentage();
#endif // WITH_EDITOR

protected:

	UPROPERTY(Category = "Properties", BlueprintReadWrite, EditAnywhere)
	FName ReferencePathNodeTag;

	UPROPERTY(Category = "Properties", BlueprintReadWrite, EditAnywhere)
	bool bSearchOnlyInCurrentLevel;
//~ End Common

//~ Begin Settings
protected:

	UPROPERTY(Category = "Properties", BlueprintReadWrite, EditAnywhere)
	TArray<FPercentageGenerationSettings> SettingsArray;
//~ End Settings
};
