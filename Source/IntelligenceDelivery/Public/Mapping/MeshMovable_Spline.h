// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "MeshMovable_Spline.generated.h"

/**
 *
 */
UCLASS(NotBlueprintable)
class INTELLIGENCEDELIVERY_API AMeshMovable_Spline : public AActor
{
	GENERATED_BODY()
	
public:	

	AMeshMovable_Spline();
	
//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Mesh
public:
	
	UPROPERTY(Category = Mesh, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USplineComponent> SplineComponent;
	
	UPROPERTY(Category = Mesh, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
//~ End Mesh

//~ Begin Move
public:
	
	UFUNCTION(Category = Move, BlueprintCallable)
	bool IsMoving() const { return bMoving; }
	
	UFUNCTION(Category = Move, BlueprintCallable)
	bool IsMovingForward() const { return IsMoving() && bMoveForward; }
	
	UFUNCTION(Category = Move, BlueprintCallable)
	bool IsMovingBackward() const { return IsMoving() && !bMoveForward; }
	
	UFUNCTION(Category = Move, BlueprintCallable, BlueprintAuthorityOnly)
	void StartMove(const bool bForward = true);
	
	UFUNCTION(Category = Move, BlueprintCallable, BlueprintAuthorityOnly)
	void StopMove();
	
	UFUNCTION(Category = Move, BlueprintCallable, BlueprintAuthorityOnly)
	void ToggleMove();
	
	UFUNCTION(Category = Move, BlueprintCallable)
	float GetPositionFraction() const { return CurrentFraction; }

	UFUNCTION(Category = Move, BlueprintCallable)
	void SetPositionFraction(float InFraction);

protected:
	void MoveTick();
	
	UPROPERTY(Category = Move, EditInstanceOnly, BlueprintReadWrite)
	bool bStopIfBlocked;

	UPROPERTY(Category = Move, EditInstanceOnly, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float MoveTime;
	
	UPROPERTY(Category = Move, EditInstanceOnly, BlueprintReadWrite, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float StartFraction;
	
	UPROPERTY(ReplicatedUsing = OnRep_CurrentFraction)
	float CurrentFraction;

	UFUNCTION()
	virtual void OnRep_CurrentFraction();

	bool bMoving;
	bool bMoveForward;
	float MoveStartTime;
	float MoveEndTime;
	FTimerHandle MoveTickTimerHandle;
//~ End Move
};
