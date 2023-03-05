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
	void OnRegister() override; // UActorComponent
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
	virtual bool CanAttemptJump() const override;
	virtual bool DoJump(bool bReplayingMoves) override; // UCharacterMovementComponent
	virtual void ProcessLanded(const FHitResult& InHitResult, float InRemainingTime, int32 InIterations) override; // UCharacterMovementComponent
//~ End Jump
	
//~ Begin Impact
protected:
	void HandleImpact(const FHitResult& InHitResult, float InTimeSlice = 0.0f, const FVector& InMoveDelta = FVector::ZeroVector) override; // UMovementComponent

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Impact)
	float ImpactFXVelocityThreshold;
//~ End Impact

//~ Begin Mode
public:
	virtual bool IsActiveCustomMovementMode(uint8 InIDCustomMovementMode);
protected:
	virtual void OnMovementModeChanged(EMovementMode InPreviousMovementMode, uint8 InPreviousCustomMode) override; // UCharacterMovementComponent
//~ End Mode

//~ Begin Velocity
protected:
	virtual void ApplyVelocityBraking(float InDeltaTime, float InFriction, float InBrakingDeceleration) override; // UCharacterMovementComponent

	//float CurrentCustomFriction;
	//float CurrentCustomBrakingDeceleration;
//~ End Velocity

//~ Begin Ladder
public:
	virtual void AddLadderInput(float InForwardValue, float InRightValue);
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	float GetEnterLadderCooldownTimeLeft() const { return EnterLadderCooldownTimeLeft; }
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	bool CanEnterLadder() const { return GetEnterLadderCooldownTimeLeft() <= 0.0f; }
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	void ForceLeaveLadder();

	UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite)
	float LadderMovementVerticalSpeed; // Units/sec

	UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite)
	float LadderMovementHorizontalSpeed; // Units/sec

	UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite)
	float LadderJumpOffForceScale;

	UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite)
	float EnterLadderCooldown;

protected:
	float EnterLadderCooldownTimeLeft;
//~ End Ladder

//~ Begin Cling
public:
	virtual void AddClingInput(float InForwardValue, float InRightValue);
	
protected:

	UPROPERTY(Category = "Cling", EditAnywhere, BlueprintReadWrite)
	float ClingedMovementHorizontalSpeed; // Units/sec

	UPROPERTY(Category = "Cling", EditAnywhere, BlueprintReadWrite)
	float ClingJumpOffForceScale;
//~ End Cling

//~ Begin Cached
protected:

	UPROPERTY()
	class AIDCharacter_Base* IDCharacterOwner;

	UPROPERTY()
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
