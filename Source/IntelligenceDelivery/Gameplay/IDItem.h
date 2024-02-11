// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "Gameplay/Types_Inventory.h"

#include "Interfaces/InteractInterface.h"

#include "IDItem.generated.h"

USTRUCT(BlueprintType)
struct FItemFilterData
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
	TObjectPtr<APawn> VisibilityTestPawn = nullptr;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bFilterUnlimitedPickup = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bUnlimitedPickup = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bFilterInAcceptor = false;

	UPROPERTY(Category = "Data", BlueprintReadWrite, EditAnywhere)
	bool bInAcceptor = false;
};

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
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor
//~ End Initialize

//~ Begin Interact
public:
	virtual bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const override; // IInteractInterface
	virtual bool OnReceiveInteractFailed(TScriptInterface<IInteractInterface> InSourceInteractInterface) override; // IInteractInterface
	virtual bool OnReceiveInteractFinish(const bool bInWasCancelled) override; // IInteractInterface
protected:

	/*
	 *	Default implementation checks if item is firearm.
	 *	@param InCharacter			Bot-controlled character
	 *	@return						True if item passed filters.
	 */
	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "BotCanPickUpByItemType"))
	bool BP_BotCanPickUpByItemType(const class AIDCharacter_Base* InCharacter) const;

	/*
	 *	Default implementation checks if this item has better quality or current item (weapon) is depleted.
	 *	@param InCharacter			Bot-controlled character
	 *	@return						True if item passed filters.
	 */
	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "BotCanPickUpByItemQuality"))
	bool BP_BotCanPickUpByItemQuality(const class AIDCharacter_Base* InCharacter) const;

	UPROPERTY(Category = "Interact", EditDefaultsOnly, BlueprintReadOnly)
	float PickUpDuration;

	UPROPERTY(Category = "Interact", EditDefaultsOnly, BlueprintReadOnly)
	float PickUpAmmoFromWeaponDuration;

	UPROPERTY(Category = "Interact", EditDefaultsOnly, BlueprintReadOnly)
	bool bCanBotsPickUpFromInAcceptor;
//~ End Interact

//~ Begin Focus
protected:
	virtual bool CanHaveLocalFocus() const override { return true; } // IInteractInterface
	virtual void OnReceiveLocalFocus() override; // IInteractInterface
	virtual void OnLostLocalFocus() override; // IInteractInterface
//~ End Focus

//~ Begin Filter
public:
	
	UFUNCTION(Category = "Filter", BlueprintCallable)
	bool CheckPassesFilters(const FItemFilterData& InData) const;
//~ End Filter

//~ Begin Item
public:
	const FItemPickupData& GetPickupData() const { return PickupData; }

	UFUNCTION(Category = "Item", BlueprintCallable)
	void SetPickupData(const FItemPickupData& InPickupData);

	bool IsUnlimitedPickup() const { return bUnlimitedPickup; }

	UFUNCTION(Category = "Item", BlueprintCallable)
	void SetUnlimitedPickup(const bool bInUnlimitedPickup) { bUnlimitedPickup = bInUnlimitedPickup; }
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void SetLockPickUp(const bool bInLockPickUp) { bLockPickUp = bInLockPickUp; }

	/**
	 *	Called when item is picked up. In multiplayer, client-side called as part of prediction.
	 *	During this call, item actor still have valid pickup data, even if bUnlimitedPickup is false.
	 */
	UPROPERTY(Category = "Item", BlueprintAssignable)
	FCharacterSignature OnPickUpDelegate;

	void SetInstigatorDropImpulseMul(const float InImpulseMul) { InstigatorDropImpulseMul = InImpulseMul; }
protected:
	void OnPickUp(const class AIDCharacter_Base* InPickingUpCharacter);

	/**
	 *	Called when item is picked up. In multiplayer, client-side called as part of prediction.
	 *	During this call, item actor still have valid pickup data, even if bUnlimitedPickup is false.
	 *	Consider that client-side pickup data could be cleared by variable replication at this moment.
	 */
	UFUNCTION(Category = "Item", BlueprintImplementableEvent, meta = (DisplayName = "OnPickUp"))
	void BP_OnPickUp(const class AIDCharacter_Base* InPickingUpCharacter);

	UFUNCTION(Category = "Item", BlueprintCallable)
	void ApplyInstigatorDropImpulse();
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	void UpdateFromPickupData();
	
	UPROPERTY(Category = "Item", BlueprintReadOnly, ReplicatedUsing = "OnRep_PickupData", meta = (ExposeOnSpawn = "true"))
	FItemPickupData PickupData;

	UPROPERTY(Category = "Item", BlueprintReadOnly, meta = (ExposeOnSpawn = "true"))
	uint32 bUnlimitedPickup:1;
	
	UPROPERTY(Category = "Item", BlueprintReadOnly, Replicated, meta = (ExposeOnSpawn = "true"))
	uint32 bLockPickUp:1;
	
	UPROPERTY(Category = "Item", BlueprintReadOnly, EditDefaultsOnly)
	float InstigatorDropImpulseBase;
	
	UPROPERTY(Category = "Item", BlueprintReadOnly, meta = (ExposeOnSpawn = "true"))
	float InstigatorDropImpulseMul;

	UFUNCTION()
	virtual void OnRep_PickupData();
//~ End Item

//~ Begin Mesh
public:
	
	UFUNCTION(Category = "Mesh", BlueprintCallable)
	UStaticMeshComponent* GetItemMeshComponent() const { return ItemMeshComponent; }

protected:

	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> ItemMeshComponent;
//~ End Mesh

//~ Begin Hint
public:

	UFUNCTION(Category = "Hint", BlueprintCallable)
	void SetHintWidgetClass(const TSubclassOf<class UIDWidget_ItemHint>& InHintWidgetClass);

protected:
	
	UFUNCTION(Category = "Hint", BlueprintCallable)
	void TryUpdateItemHintWidget();

	UPROPERTY(Category = "Hint", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HintWidgetComponent;
//~ End Hint

//~ Begin Outline
public:

	UFUNCTION(Category = "Outline", BlueprintCallable)
	const FOutlineData& GetOutlineData() const;
//~ End Outline

//~ Begin Acceptor
public:

	UFUNCTION(Category = "Acceptor", BlueprintCallable)
	class AItemAcceptor* GetHoldingAcceptor() const { return HoldingAcceptor; }

	UFUNCTION(Category = "Acceptor", BlueprintCallable)
	bool IsInAcceptor() const { return GetHoldingAcceptor() != nullptr; }

	UFUNCTION(Category = "Acceptor", BlueprintCallable)
	void SetHoldingAcceptor(class AItemAcceptor* InAcceptor) { HoldingAcceptor = InAcceptor; }

protected:

	UPROPERTY()
	TObjectPtr<class AItemAcceptor> HoldingAcceptor;
//~ End Acceptor
};
