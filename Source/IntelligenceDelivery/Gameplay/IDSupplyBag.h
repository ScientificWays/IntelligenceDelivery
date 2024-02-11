// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Interfaces/InteractInterface.h"

#include "IDSupplyBag.generated.h"

USTRUCT(BlueprintType)
struct FSupplyBagStateData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Mesh", BlueprintReadOnly, EditDefaultsOnly)
	TArray<TObjectPtr<UStaticMesh>> MeshArray;
};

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
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Mesh
public:
	
	UFUNCTION(Category = "Mesh", BlueprintCallable)
	const TArray<UStaticMeshComponent*>& GetStateMeshComponentArray() const { return StateMeshComponentArray; }

	UFUNCTION(Category = "Mesh", BlueprintCallable)
	void UpdateStateMeshes(const TArray<UStaticMesh*>& InArray);

protected:
	
	UPROPERTY(Category = "Mesh", BlueprintReadOnly)
	TArray<TObjectPtr<UStaticMeshComponent>> StateMeshComponentArray;
//~ End Mesh

//~ Begin Charges
protected:
	void HandleCharacterUse(class AIDCharacter_Base* InCharacter);
	void HandleChargesExpired();
	
	UFUNCTION(Category = "Charges", BlueprintCallable)
	void SetCurrentCharges(int32 InCharges);
	
	UFUNCTION(Category = "Charges", BlueprintNativeEvent, meta = (DisplayName = "CanCharacterUse"))
	bool BP_CanCharacterUse(const class AIDCharacter_Base* InCharacter) const;
	
	UFUNCTION(Category = "Charges", BlueprintImplementableEvent, meta = (DisplayName = "OnCharacterUse"))
	void BP_OnCharacterUse(class AIDCharacter_Base* InCharacter);
	
	UFUNCTION(Category = "Charges", BlueprintImplementableEvent, meta = (DisplayName = "OnChargesExpired"))
	void BP_OnChargesExpired();

	UPROPERTY(Category = "Charges", BlueprintReadOnly, EditDefaultsOnly)
	TMap<int32, FSupplyBagStateData> StateDataForChargesNumMap;
	
	UPROPERTY(Category = "Charges", BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "0"))
	int32 InitialCharges;
	
	UPROPERTY(Category = "Charges", BlueprintReadOnly, EditAnywhere, meta = (ClampMin = "1"))
	int32 MaxCharges;

	UPROPERTY(Category = "Charges", Transient, BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentCharges)
	int32 CurrentCharges;

	UFUNCTION()
	virtual void OnRep_CurrentCharges();
//~ End Charges

//~ Begin Interact
public:

protected:
	virtual bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const override; // IInteractInterface
	virtual bool OnReceiveInteractFinish(const bool bInWasCancelled) override; // IInteractInterface
	
	UPROPERTY(Category = "Interact", BlueprintReadOnly, EditDefaultsOnly)
	float InteractDelay;
//~ End Interact

//~ Begin Focus
protected:
	virtual bool CanHaveLocalFocus() const override { return true; } // IInteractInterface
	virtual void OnReceiveLocalFocus() override; // IInteractInterface
	virtual void OnLostLocalFocus() override; // IInteractInterface
//~ End Focus
};
