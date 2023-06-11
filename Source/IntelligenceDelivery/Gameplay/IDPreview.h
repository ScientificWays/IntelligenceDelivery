// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDPreview.generated.h"

/**
 *
 */
UCLASS(Abstract)
class AIDPreview : public AActor
{
	GENERATED_BODY()
		
public:

	AIDPreview();
	
//~ Begin Editor
#if WITH_EDITOR
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Replication
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	void BeginPlay() override; // AActor
	void EndPlay(const EEndPlayReason::Type InEndPlayReason) override; // AActor
//~ End Initialize

//~ Begin Tick
protected:
	void Tick(float InDeltaTime) override; // AActor
	void PreviewTransformLerp(float InDeltaTime);
//~ End Tick

//~ Begin Components
public:

	UFUNCTION(Category = Components, BlueprintCallable)
	UBoxComponent* GetBoundsComponent() const { return BoundsComponent; }

protected:

	//UPROPERTY(Category = Components, VisibleAnywhere, BlueprintReadOnly)
	//TObjectPtr<USkeletalMeshComponent> MeshComponent;

	UPROPERTY(Category = Components, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> BoundsComponent;
//~ End Components

//~ Begin Offset
public:
	UFUNCTION(Category = Offset, BlueprintCallable)
	bool UseControllerYaw() const { return bUseControllerYaw; }
	
	UFUNCTION(Category = Offset, BlueprintCallable)
	FRotator GetPreviewRotationOffset() const { return PreviewRotationOffset; }
	
	UFUNCTION(Category = Offset, BlueprintCallable)
	void SetPreviewRotationOffset(const FRotator& InRotation) { PreviewRotationOffset = InRotation; }

protected:

	UPROPERTY(EditDefaultsOnly)
	bool bUseControllerYaw;

	UPROPERTY()
	FRotator PreviewRotationOffset;
//~ End Offset

//~ Begin Conditions
protected:

	UFUNCTION(Category = Conditions, BlueprintCallable)
	float GetValidFloorAngle() const { return ValidFloorAngle; }

	UFUNCTION(Category = Conditions, BlueprintCallable)
	float GetValidFloorZ() const { return ValidFloorZ; }
	
	UFUNCTION(Category = Conditions, BlueprintCallable)
	void SetValidFloorAngle(float InValidFloorAngle);
	
	UFUNCTION(Category = Conditions, BlueprintCallable)
	void SetValidFloorZ(float InValidFloorZ);

	UPROPERTY(Category = Conditions, EditAnywhere)
	float MaxEmplaceDistance;

private:

	UPROPERTY(Category = Conditions, EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float ValidFloorAngle;

	UPROPERTY(Category = Conditions, VisibleAnywhere)
	float ValidFloorZ;
//~ End Conditions

//~ Begin State
public:
	
	UFUNCTION(Category = State, BlueprintCallable)
	const FTransform& GetPreviewTransform() const { return PreviewTransform; }
	
	UFUNCTION(Category = State, BlueprintCallable)
	const bool CanBePlaced() const { return bCanBePlaced; }

	UFUNCTION(Category = State, BlueprintCallable)
	void UpdatePreviewState();

protected:
	
	void UpdateCanBePlacedState();

	UPROPERTY(Category = State, BlueprintReadOnly, EditDefaultsOnly)
	UMaterialInterface* PreviewMeshMaterial;
	
	UPROPERTY(Category = State, BlueprintReadOnly, EditDefaultsOnly)
	UMaterialInterface* PreviewBlockedMeshMaterial;

	UPROPERTY(Replicated)
	FTransform PreviewTransform;

	UPROPERTY(ReplicatedUsing = OnRep_CanBePlaced)
	bool bCanBePlaced;

	FTimerHandle UpdatePreviewStateHandle;

	UFUNCTION()
	virtual void OnRep_CanBePlaced();
//~ End State
	
//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	AController* OwnerController;
//~ End Cached
};
