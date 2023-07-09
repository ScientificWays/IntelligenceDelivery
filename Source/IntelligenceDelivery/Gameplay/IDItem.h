// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "Framework/Types_Delegates.h"

#include "Interfaces/InteractInterface.h"

#include "IDItem.generated.h"

/**
* 
*/
UCLASS(Abstract, NotPlaceable)
class INTELLIGENCEDELIVERY_API AIDItem : public AActor, public IInteractInterface
{
	GENERATED_BODY()
	
public:

	AIDItem();
	
//~ Begin Replication
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	void OnConstruction(const FTransform& InTransform) override; // AActor
	void BeginPlay() override; // AActor
	void Destroyed() override; // AActor
//~ End Initialize

//~ Begin Interact
protected:
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface
	void OnReceiveLocalFocus() override; // IInteractInterface
	void OnLostLocalFocus() override; // IInteractInterface
//~ End Interact

//~ Begin Item
public:
	const FInventoryItem& GetItem() const { return Item; }

	UFUNCTION(Category = "Item", BlueprintCallable)
	void SetItem(const FInventoryItem& InItem);
	
	const bool IsUnlimitedPickUp() const { return bUnlimitedPickUp; }

	UFUNCTION(Category = "Item", BlueprintCallable)
	void SetUnlimitedPickUp(const bool InValue) { bUnlimitedPickUp = InValue; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void SetLockPickUp(const bool InValue) { bLockPickUp = InValue; }
	
	void SetInstigatorDropImpulseMul(const float InValue) { InstigatorDropImpulseMul = InValue; }

	void OnPickUp();
	
	UPROPERTY(Category = "Item", BlueprintAssignable)
	FDefaultEventSignature OnPickUpDelegate;

protected:
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void ApplyInstigatorDropImpulse();
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void UpdateItem();
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void UpdateItemHintWidget();

	UPROPERTY(Category = "Item", BlueprintReadOnly, meta = (ExposeOnSpawn = "true"))
	FInventoryItem Item;

	UPROPERTY(Category = "Item", BlueprintReadOnly, meta = (ExposeOnSpawn = "true"))
	uint32 bUnlimitedPickUp:1;
	
	UPROPERTY(Category = "Item", BlueprintReadOnly, Replicated, meta = (ExposeOnSpawn = "true"))
	uint32 bLockPickUp:1;
	
	UPROPERTY(Category = "Item", BlueprintReadOnly, EditDefaultsOnly)
	float InstigatorDropImpulseBase;
	
	UPROPERTY(Category = "Item", BlueprintReadOnly, meta = (ExposeOnSpawn = "true"))
	float InstigatorDropImpulseMul;
//~ End Item

//~ Begin Mesh
public:
	
	UFUNCTION(Category = "Mesh", BlueprintCallable)
	UStaticMeshComponent* GetItemMeshComponent() const { return ItemMeshComponent; }

	UFUNCTION(Category = "Mesh", BlueprintCallable)
	void SetStaticMesh(UStaticMesh* InStaticMesh);

protected:

	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> ItemMeshComponent;

	UPROPERTY(Category = "Mesh", BlueprintReadOnly, ReplicatedUsing = OnRep_StaticMesh)
	TObjectPtr<UStaticMesh> StaticMesh;

	UFUNCTION()
	virtual void OnRep_StaticMesh();
//~ End Mesh

//~ Begin Hint
public:

	UFUNCTION(Category = "Hint", BlueprintCallable)
	void SetHintWidgetClass(const TSubclassOf<class UIDWidget_ItemHint>& InHintWidgetClass);

protected:

	UPROPERTY(Category = "Hint", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HintWidgetComponent;
//~ End Hint

//~ Begin Outline
public:

	UFUNCTION(Category = "Outline", BlueprintCallable)
	const FOutlineData& GetOutlineData() const;
	
	UFUNCTION(Category = "Outline", BlueprintCallable)
	void SetOutlineData(const FOutlineData& InOutlineData);

protected:
	const FOutlineData* OutlineData;
//~ End Outline
};
