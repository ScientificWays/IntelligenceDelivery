// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Interfaces/InteractInterface.h"

#include "IDSupplyBag.generated.h"

/**
 *
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDSupplyBag : public AActor, public IInteractInterface
{
	GENERATED_BODY()
	
public:	

	AIDSupplyBag();
	
//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Mesh
public:
	
	UFUNCTION(Category = "Mesh", BlueprintCallable)
	const TArray<UStaticMeshComponent*>& GetContentsComponentArray() const { return ContentsComponentArray; }

	UFUNCTION(Category = "Mesh", BlueprintCallable)
	void SetContentsMeshArray(const TArray<UStaticMesh*>& InArray);

protected:
	
	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> BagMeshComponent;

	UPROPERTY(Category = "Mesh", BlueprintReadOnly)
	TArray<TObjectPtr<UStaticMeshComponent>> ContentsComponentArray;

	UPROPERTY(Category = "Mesh", EditDefaultsOnly, BlueprintReadOnly)
	TArray<TObjectPtr<UStaticMesh>> ContentsMeshArray;
//~ End Mesh

//~ Begin SupplyBag
protected:
	void HandleCharacterUse(const TScriptInterface<ICharacterInterface>& InCharacterInterface);
	void HandleChargesExpired();
	
	UFUNCTION(Category = SupplyBag, BlueprintCallable)
	void SetCurrentCharges(int32 InCharges);
	
	UFUNCTION(Category = SupplyBag, BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUse"))
	bool K2_CanCharacterUse(const TScriptInterface<class ICharacterInterface>& InCharacterInterface);
	
	UFUNCTION(Category = SupplyBag, BlueprintImplementableEvent, meta = (DisplayName = "OnCharacterUse"))
	void K2_OnCharacterUse(const TScriptInterface<class ICharacterInterface>& InCharacterInterface);
	
	UFUNCTION(Category = SupplyBag, BlueprintImplementableEvent, meta = (DisplayName = "OnChargesExpired"))
	void K2_OnChargesExpired();
	
	UPROPERTY(Category = SupplyBag, BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "0"))
	int32 InitialCharges;
	
	UPROPERTY(Category = SupplyBag, BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "1"))
	int32 MaxCharges;

	UPROPERTY(Category = SupplyBag, Transient, BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentCharges)
	int32 CurrentCharges;

	UFUNCTION()
	virtual void OnRep_CurrentCharges();
//~ End Place

//~ Begin Interact
public:

protected:
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface
	void OnReceiveLocalFocus() override; // IInteractInterface
	void OnLostLocalFocus() override; // IInteractInterface
	
	UPROPERTY(Category = "Interact", EditDefaultsOnly, BlueprintReadOnly)
	float InteractDelay;
//~ End Interact
};
