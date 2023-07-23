// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "ItemSpawner.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AItemSpawner : public AMappingActor_Base
{
	GENERATED_BODY()

public:	

	AItemSpawner(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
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
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Componentss
protected:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> PreviewMeshComponent;
//~ End Components

//~ Begin Item
public:
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	const FName& GetItemName() const { return ItemName; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool ShouldSpawnOnBeginPlay() const { return bSpawnOnBeginPlay; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool ShouldSimulatePhysics() const { return bSimulatePhysics; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool HasUnlimitedPickUp() const { return bUnlimitedPickUp; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool ShouldRemoveSpawnerAfterSpawn() const { return bRemoveSpawnerAfterSpawn; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void SpawnItem();

protected:

	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	FName ItemName;

	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bSpawnOnBeginPlay;
	
	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bSimulatePhysics;

	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bUnlimitedPickUp;

	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bRemoveSpawnerAfterSpawn;
//~ End Item
};
