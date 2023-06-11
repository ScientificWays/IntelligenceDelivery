// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "ItemSpawnTemplate.generated.h"

USTRUCT(BlueprintType)
struct FItemSpawnTemplateVariantData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<class AItemSpawn*> ActorArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BaseProbability;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BonusAffectedProbabilityAdditive;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AItemSpawnTemplate : public AMappingActor_Base
{
	GENERATED_BODY()
	
public:

	AItemSpawnTemplate(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Initialize
protected:
	void BeginPlay() override; // AActor
	void PostInitializeComponents() override; // AActor
	
	UFUNCTION(Category = "Initialize", BlueprintCallable)
	void SpawnTemplate();
//~ End Initialize

//~ Begin Editor
protected:
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Properties
protected:
	
	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	TArray<FItemSpawnTemplateVariantData> TemplateVariantArray;
	
	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bSpawnOnBeginPlay;

	UPROPERTY(Category = "Properties", BlueprintReadOnly, EditDefaultsOnly)
	bool bRemoveTemplateAfterSpawn;
//~ End Properties
};
