// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "ItemSpawner.generated.h"

USTRUCT(BlueprintType)
struct FItemSpawnerFilterData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bFilterAsset = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	TObjectPtr<const class UItemDataAsset> Asset = nullptr;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bFilterLocation = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	FVector Location = FVector::ZeroVector;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	float RadiusSquared = 256.0f * 256.0f;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bFilterPawnVisibility = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	mutable TObjectPtr<APawn> VisibilityTestPawn = TObjectPtr<APawn>();

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bFilterUnlimitedPickup = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bUnlimitedPickup = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bFilterOccupied = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bOccupied = false;
};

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
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Visibility
protected:
	virtual FVector GetTargetLocation(AActor* InRequestedBy) const override; // AActor
//~ End Visibility

//~ Begin Componentss
protected:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> PreviewMeshComponent;
//~ End Components
	
//~ Begin Filter
public:
	
	UFUNCTION(Category = "Filter", BlueprintCallable)
	bool CheckPassesFilters(const FItemSpawnerFilterData& InData) const;
//~ End Filter

//~ Begin Item
public:
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	const FName& GetItemName() const { return ItemName; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool ShouldSpawnOnBeginPlay() const { return bSpawnOnBeginPlay; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool ShouldSimulatePhysics() const { return bSimulatePhysics; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool IsUnlimitedPickup() const { return bUnlimitedPickup; }

	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintNativeEvent)
	bool BP_IsOccupied() const;
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	bool ShouldRemoveSpawnerAfterSpawn() const { return bRemoveSpawnerAfterSpawn; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	const TArray<class AIDItem*>& GetSpawnedItems() const { return SpawnedItems; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void SpawnItem();

	UFUNCTION(Category = "Item", BlueprintCallable)
	void SetItemAsSpawned(class AIDItem* InItem);

protected:
	FORCEINLINE void InitializeEditorPreview();
	void OnSpawnItem(class AIDItem* InItem);

	UFUNCTION()
	void OnSpawnedItemEndPlay(AActor* InActor, EEndPlayReason::Type InReason);

	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	FName ItemName;

	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bSpawnOnBeginPlay;
	
	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bSimulatePhysics;

	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bUnlimitedPickup;

	UPROPERTY(Category = "Properties | Item", EditAnywhere, meta = (EditCondition = "!bUnlimitedPickup"))
	bool bFullAmmo;

	/**
	 * Spawner will be removed when item is spawned. Keeping actor useful if you want to use occupation feature
	 * (when player nearby drops the item same as the spawner's, it will go to this spawner's position)
	 * You can use inactive spawners just for that feature
	 */
	UPROPERTY(Category = "Properties | Item", EditAnywhere)
	bool bRemoveSpawnerAfterSpawn;

	UPROPERTY()
	TArray<TObjectPtr<class AIDItem>> SpawnedItems;
//~ End Item
};
