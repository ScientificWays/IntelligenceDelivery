// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingTypes.h"
#include "Mapping/IDLevelActor.h"

#include "Framework/FrameworkTypes.h"

#include "Interfaces/InteractInterface.h"

#include "MeshMovable_Base.generated.h"

/**
 *
 */
UCLASS(Abstract, NotBlueprintable)
class INTELLIGENCEDELIVERY_API AMeshMovable_Base : public AIDLevelActor, public IInteractInterface
{
	GENERATED_BODY()
	
public:	

	AMeshMovable_Base(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Editor
protected:
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override;
#endif // WITH_EDITOR
//~ End Editor
	
//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Interact
public:
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	float GetInteractDuration() const { return InteractDuration; }
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	void SetInteractDuration(float InDuration) { InteractDuration = InDuration; }
	
protected:
	virtual bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface // IInteractInterface
	virtual bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface
	virtual void OnReceiveLocalFocus() override; // IInteractInterface
	virtual void OnLostLocalFocus() override; // IInteractInterface
	
	UPROPERTY(Category = "Properties|Interact", EditInstanceOnly, BlueprintReadWrite)
	bool bInteractable;

	UPROPERTY(Category = "Properties|Interact", EditInstanceOnly, meta = (EditCondition = "bInteractable"))
	float InteractDuration;
//~ End Interact

//~ Begin Mesh
public:
	
	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
//~ End Mesh

//~ Begin Move
public:
	
	UFUNCTION(Category = "Move", BlueprintCallable)
	bool IsMoving() const { return bIsMoving; }
	
	UFUNCTION(Category = "Move", BlueprintCallable)
	bool IsMovingForward() const { return IsMoving() && bMoveForward; }
	
	UFUNCTION(Category = "Move", BlueprintCallable)
	bool IsMovingBackward() const { return IsMoving() && !bMoveForward; }
	
	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly)
	void StartMove(const EMoveDirection InMoveDirection = EMoveDirection::Any);
	
	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly)
	void StopMove();
	
	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly)
	void ToggleMove(const EMoveDirection InStartMoveDirection = EMoveDirection::Any);
	
	UPROPERTY(Category = "Move", BlueprintAssignable, meta = (DisplayName = "On Start"))
	FDefaultEventSignature OnStartDelegate;
	
	UPROPERTY(Category = "Move", BlueprintAssignable, meta = (DisplayName = "On Stop"))
	FDefaultEventSignature OnStopDelegate;
	
	UFUNCTION(Category = "Move", BlueprintCallable)
	float GetPositionFraction() const { return CurrentFraction; }

	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "SetMeshPositionFraction", AdvancedDisplay = "bSweep, SweepHitResult, bTeleport"))
	void K2_SetMeshPositionFraction(float InFraction, const bool bSweep, FHitResult& OutSweepHitResult);
	
	virtual void SetMeshPositionFraction(float InFraction, const bool bSweep = false, FHitResult* OutSweepHitResult = nullptr);
	
	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly)
	void SetAllowedMoveDirection(EMoveDirection InAllowedMoveDirection, const bool bUpdateMove = false);
	
	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly)
	void SetStopFractionSet(const TSet<float>& InSet) { StopFractionSet = InSet; }
	
protected:
	virtual EMoveDirection GetInteractStartMoveDirection();
	void MoveTick();
	void SetIsMoving(const bool bNewIsMoving);
	
	UPROPERTY(Category = "Properties|Move", EditInstanceOnly, BlueprintReadWrite)
	bool bStopIfBlocked;
	
	UPROPERTY(Category = "Properties|Move", EditInstanceOnly, BlueprintReadWrite)
	EMoveDirection AllowedMoveDirection;

	UPROPERTY(Category = "Properties|Move", EditInstanceOnly, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float MoveTime;
	
	UPROPERTY(Category = "Properties|Move", EditInstanceOnly, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float StartFraction;
	
	UPROPERTY(Category = "Properties|Move", EditInstanceOnly, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	TSet<float> StopFractionSet;
	
	UPROPERTY(ReplicatedUsing = OnRep_CurrentFraction)
	float CurrentFraction;
	
	UPROPERTY(ReplicatedUsing = OnRep_CurrentFraction)
	bool bIsMoving;

	UFUNCTION()
	virtual void OnRep_CurrentFraction();
	
	UFUNCTION()
	virtual void OnRep_IsMoving();

	bool bMoveForward;
	float LastTickTime;
	float TargetFraction;
	FTimerHandle MoveTickTimerHandle;
//~ End Move
};
