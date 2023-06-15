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
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
public:

	UFUNCTION(Category = "Initialize", BlueprintCallable)
	void SpawnItem();

protected:
	virtual void BeginPlay() override; // AActor
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Componentss
protected:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> PreviewMeshComponent;
//~ End Components

//~ Begin Properties
protected:

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	FName ItemName;

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bSpawnOnBeginPlay;
	
	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bSimulatePhysics;

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bUnlimitedPickUp;

	UPROPERTY(Category = "Properties", EditInstanceOnly, BlueprintReadOnly)
	bool bRemoveSpawnerAfterSpawn;
//~ End Properties
};
