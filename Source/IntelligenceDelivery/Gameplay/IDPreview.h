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
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Destroyed() override; // AActor
//~ End Initialize

//~ Begin Tick
protected:
	virtual void Tick(float InDeltaSeconds) override; // AActor
	virtual void PreviewTransformLerp(float InDeltaSeconds);
//~ End Tick

//~ Begin Components
public:

	UFUNCTION(Category = "Components", BlueprintCallable)
	UBoxComponent* GetBoundsComponent() const { return BoundsComponent; }

protected:

	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> BoundsComponent;
//~ End Components

//~ Begin Transform
public:

	UFUNCTION(Category = "Transform", BlueprintCallable)
	bool IsInFrontPlacement() const { return bInFrontPlacement; }

	UFUNCTION(Category = "Transform", BlueprintCallable)
	void SetInFrontPlacement(const bool bNewInFrontPlacement) { bInFrontPlacement = bNewInFrontPlacement; }

	UFUNCTION(Category = "Transform", BlueprintCallable)
	void UpdatePreviewTransform();
	 
protected:

	UPROPERTY(Category = "Transform", EditDefaultsOnly)
	uint32 bInFrontPlacement:1;

	float InFrontTraceDownDistance;
//~ End Transform

//~ Begin Offset
public:

	UFUNCTION(Category = "Offset", BlueprintCallable)
	bool IsUsingControllerYaw() const { return bUsingControllerYaw; }

	UFUNCTION(Category = "Offset", BlueprintCallable)
	void SetUsingControllerYaw(const bool bInUsingControllerYaw) { bUsingControllerYaw = bInUsingControllerYaw; }

	UFUNCTION(Category = "Offset", BlueprintCallable)
	FRotator GetPreviewRotationOffset() const { return PreviewRotationOffset; }
	
	UFUNCTION(Category = "Offset", BlueprintCallable)
	void SetPreviewRotationOffset(const FRotator& InRotation) { PreviewRotationOffset = InRotation; }

protected:

	UPROPERTY(Category = "Offset", EditDefaultsOnly)
	uint32 bUsingControllerYaw:1;

	UPROPERTY()
	FRotator PreviewRotationOffset;
//~ End Offset

//~ Begin Conditions
protected:

	UFUNCTION(Category = "Conditions", BlueprintCallable)
	float GetValidFloorAngle() const { return ValidFloorAngle; }

	UFUNCTION(Category = "Conditions", BlueprintCallable)
	float GetValidFloorZ() const { return ValidFloorZ; }
	
	UFUNCTION(Category = "Conditions", BlueprintCallable)
	void SetValidFloorAngle(float InValidFloorAngle);
	
	UFUNCTION(Category = "Conditions", BlueprintCallable)
	void SetValidFloorZ(float InValidFloorZ);

	UPROPERTY(Category = "Conditions", EditAnywhere)
	float MaxEmplaceDistance;

private:

	UPROPERTY(Category = "Conditions", EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "90.0", UIMin = "0.0", UIMax = "90.0", ForceUnits = "Degrees"))
	float ValidFloorAngle;

	UPROPERTY(Category = "Conditions", VisibleAnywhere)
	float ValidFloorZ;
//~ End Conditions

//~ Begin State
public:
	
	UFUNCTION(Category = "State", BlueprintCallable)
	const FTransform& GetPreviewTransform() const { return PreviewTransform; }
	
	UFUNCTION(Category = "State", BlueprintCallable)
	const bool CanBePlaced() const { return bCanBePlaced; }

	UFUNCTION(Category = "State", BlueprintCallable)
	void UpdatePreviewState();

protected:
	void UpdateCanBePlacedState();

	UPROPERTY(Category = "State", BlueprintReadOnly, EditDefaultsOnly)
	UMaterialInterface* PreviewMeshMaterial;
	
	UPROPERTY(Category = "State", BlueprintReadOnly, EditDefaultsOnly)
	UMaterialInterface* PreviewBlockedMeshMaterial;

	UPROPERTY(Replicated)
	FTransform PreviewTransform;

	UPROPERTY(ReplicatedUsing = "OnRep_CanBePlaced")
	uint32 bCanBePlaced:1;

	FTimerHandle UpdatePreviewStateHandle;

	UFUNCTION()
	virtual void OnRep_CanBePlaced();
//~ End State
	
//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<APawn> OwnerPawn;
//~ End Cached
};
