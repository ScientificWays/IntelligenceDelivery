// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingTypes.h"
#include "Mapping/MappingActor_Base.h"

#include "Framework/DelegateTypes.h"
//#include "Framework/FrameworkTypes.h"

#include "Interfaces/InteractInterface.h"

#include "MeshMovable_Base.generated.h"

/**
 *
 */
UCLASS(Abstract, NotBlueprintable)
class INTELLIGENCEDELIVERY_API AMeshMovable_Base : public AMappingActor_Base, public IInteractInterface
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
	
	UPROPERTY(Category = "Properties|Interact", EditAnywhere, BlueprintReadWrite)
	bool bInteractable;

	UPROPERTY(Category = "Properties|Interact", EditAnywhere, meta = (EditCondition = "bInteractable"))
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
	float GetCurrentFraction() const { return CurrentFraction; }

	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly, meta = (DisplayName = "SetCurrentFraction_Linear", AdvancedDisplay = "bSweep, OutSweepHitResult"))
	void K2_SetCurrentFraction_Linear(float InFraction, const bool bSweep, FHitResult& OutSweepHitResult);
	
	UFUNCTION(Category = "Move", BlueprintCallable, BlueprintAuthorityOnly)
	void SetAllowedMoveDirection(EMoveDirection InAllowedMoveDirection, const bool bUpdateMove = false);
	
	UFUNCTION(Category = "Move", BlueprintCallable)
	void SetStopFractionSet(const TSet<float>& InSet) { StopFractionSet = InSet; }
	
protected:
	virtual EMoveDirection GetInteractStartMoveDirection();
	virtual void UpdateMeshTransform(const bool bSweep = false, FHitResult* OutSweepHitResult = nullptr) {};
	void SetCurrentFraction(float InFraction, const bool bSweep = false, FHitResult* OutSweepHitResult = nullptr);
	void MoveTick();
	void SetIsMoving(const bool bNewIsMoving);
	
	UPROPERTY(Category = "Properties|Move", EditAnywhere, BlueprintReadWrite)
	bool bStopIfBlocked;
	
	UPROPERTY(Category = "Properties|Move", EditAnywhere, BlueprintReadWrite)
	EMoveDirection AllowedMoveDirection;

	UPROPERTY(Category = "Properties|Move", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float MoveTime;
	
	UPROPERTY(Category = "Properties|Move", EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	TSet<float> StopFractionSet;
	
	UPROPERTY(Category = "Properties|Move", ReplicatedUsing = "OnRep_CurrentFraction", EditAnywhere, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float CurrentFraction;

	UPROPERTY(Category = "Properties|Move", EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UCurveFloat> FractionRemapCurve;
	
	UPROPERTY(ReplicatedUsing = "OnRep_IsMoving")
	bool bIsMoving;

	UFUNCTION()
	virtual void OnRep_CurrentFraction();
	
	UFUNCTION()
	virtual void OnRep_IsMoving();

	bool bMoveForward;
	float CurrentFraction_Linear;
	float LastTickTime;
	float TargetFraction;
	FTimerHandle MoveTickTimerHandle;
//~ End Move

//~ Begin Lock
public:

	UFUNCTION(Category = "Lock", BlueprintCallable, BlueprintAuthorityOnly)
	void Lock();
	
	UFUNCTION(Category = "Lock", BlueprintCallable, BlueprintAuthorityOnly)
	void Unlock();

protected:
	void SetIsLocked(const bool bNewIsLocked);
	
	UFUNCTION(Category = "Lock", NetMulticast, Unreliable, BlueprintCallable, BlueprintCosmetic)
	void MulticastOnStartLocked();
	
	UPROPERTY(Category = "Lock", BlueprintAssignable, meta = (DisplayName = "On Lock"))
	FDefaultEventSignature OnLockDelegate;
	
	UPROPERTY(Category = "Lock", BlueprintAssignable, meta = (DisplayName = "On Unlock"))
	FDefaultEventSignature OnUnlockDelegate;
	
	UPROPERTY(Category = "Lock", BlueprintAssignable, meta = (DisplayName = "On Start Locked"))
	FDefaultEventSignature OnStartLocked;
	
	UPROPERTY(Category = "Properties|Lock", EditAnywhere, BlueprintReadOnly, ReplicatedUsing = "OnRep_IsLocked")
	bool bIsLocked;
	
	UFUNCTION()
	virtual void OnRep_IsLocked();
//~ End Lock
};
