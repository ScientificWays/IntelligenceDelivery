// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDCMC_Base.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDCMC_Base : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:

	UIDCMC_Base();
	
//~ Begin Initialize
protected:
	void BeginPlay() override; // UActorComponent
//~ End Initialize
	
//~ Begin Tick
protected:
	void TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) override; // UActorComponent
//~ End Tick

//~ Begin Repulsion
protected:
	void ApplyRepulsionForce(float InDeltaTime) override; // UCharacterMovementComponent

	UPROPERTY(Category = Repulsion, EditDefaultsOnly, BlueprintReadWrite)
	float RepulsionCharacterScale;
//~ End Repulsion

//~ Begin Jump
protected:
	bool DoJump(bool bReplayingMoves) override; // UCharacterMovementComponent
	void ProcessLanded(const FHitResult& InHitResult, float InRemainingTime, int32 InIterations) override; // UCharacterMovementComponent
//~ End Jump
	
//~ Begin Impact
protected:
	void HandleImpact(const FHitResult& InHitResult, float InTimeSlice = 0.0f, const FVector& InMoveDelta = FVector::ZeroVector) override; // UMovementComponent

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Impact)
	float ImpactFXVelocityThreshold;
//~ End Impact

public:

	bool IsActiveCustomMovementMode(uint8 InIDCustomMovementMode);

	virtual bool CanAttemptJump() const override;

	virtual void OnMovementModeChanged(EMovementMode InPreviousMovementMode, uint8 InPreviousCustomMode) override;

	virtual void ApplyVelocityBraking(float DeltaTime, float Friction, float BrakingDeceleration) override;

	//float CurrentCustomFriction;

	//float CurrentCustomBrakingDeceleration;

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
