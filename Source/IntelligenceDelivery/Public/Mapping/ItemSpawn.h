// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "ItemSpawn.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AItemSpawn : public AMappingActor_Base
{
	GENERATED_BODY()

public:	

	AItemSpawn(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
protected:
#if WITH_EDITORONLY_DATA
	
	UPROPERTY(Category = "Editor", VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* PreviewMeshComponent;
#endif WITH_EDITORONLY_DATA // WITH_EDITORONLY_DATA

#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override;
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
public:

	UFUNCTION(Category = "Initialize", BlueprintCallable)
	void SpawnItem();

protected:
	void BeginPlay() override; // AActor
	void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Properties
protected:

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	FName ItemName;

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bSpawnOnBeginPlay;
	
	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bSimulatePhysics;

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bUnlimitedPickup;

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bRemoveSpawnerAfterSpawn;
//~ End Properties
};
