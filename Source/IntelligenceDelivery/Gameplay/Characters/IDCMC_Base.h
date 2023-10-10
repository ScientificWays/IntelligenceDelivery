// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"
#include "Framework/Types_Delegates.h"

#include "IDCMC_Base.generated.h"

USTRUCT(BlueprintType)
struct FAheadObstacleData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	bool bObstacleFound = false;

	UPROPERTY(BlueprintReadWrite)
	FVector OutDirectionToObstacle = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	FVector OutClingedClawsLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	FVector OutClingedCharacterLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	float OutClearanceAboveObstacle = 0.0f;

	UPROPERTY(BlueprintReadWrite)
	bool bHasCloseWallOnFoundLedge = false;

	UPROPERTY(BlueprintReadWrite)
	FVector OutStandOnCharacterLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite)
	bool bLedgeDepthLessCapsuleRadius = false;

	UPROPERTY(BlueprintReadWrite)
	float OutClingedCharacterToGroundDistance = 0.0f;
};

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
	virtual void OnRegister() override; // UActorComponent
	virtual void BeginPlay() override; // UActorComponent
//~ End Initialize
	
//~ Begin Tick
protected:
	virtual void TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) override; // UActorComponent
//~ End Tick

//~ Begin Character Movement: Physics Interaction
protected:
	virtual void Launch(const FVector& InVelocity) override; // UCharacterMovementComponent
	virtual void ApplyRepulsionForce(float InDeltaTime) override; // UCharacterMovementComponent

	UPROPERTY(Category = "Character Movement: Physics Interaction", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float MinLaunchVelocity;

	UPROPERTY(Category = "Character Movement: Physics Interaction", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float IncappedMinLaunchVelocity;

	UPROPERTY(Category = "Character Movement: Physics Interaction", EditDefaultsOnly, BlueprintReadWrite, meta = (ClampMin = "0.001"))
	float RepulsionCharacterScale;
//~ End Character Movement: Physics Interaction

//~ Begin Movement
protected:
	virtual void OnMovementModeChanged(EMovementMode InPreviousMovementMode, uint8 InPreviousCustomMode) override; // UCharacterMovementComponent
	//virtual void PerformMovement(float InDeltaTime) override; // UCharacterMovementComponent
//~ End Movement

//~ Begin Jump
protected:
	virtual bool CanAttemptJump() const override;
	virtual bool DoJump(bool bReplayingMoves) override; // UCharacterMovementComponent
	virtual void ProcessLanded(const FHitResult& InHitResult, float InRemainingTime, int32 InIterations) override; // UCharacterMovementComponent
//~ End Jump

//~ Begin Capsule
protected:
	void LerpCapsuleHalfHeightTo(float InHalfHeight, float InSpeed); // TODO: Integrate this with crouch/uncrouch logic
	void LerpCapsuleHalfHeightTick();

	float LerpCapsuleHalfHeightTarget;
	float LerpCapsuleHalfHeightSpeed;

	float LerpCapsuleHalfHeightLastTickTime;
	FTimerHandle LerpCapsuleHalfHeightTickTimerHandle;
//~ End Capsule
	
//~ Begin Impact
protected:
	virtual void HandleImpact(const FHitResult& InHitResult, float InTimeSlice = 0.0f, const FVector& InMoveDelta = FVector::ZeroVector) override; // UMovementComponent

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Impact)
	float ImpactFXVelocityThreshold;
//~ End Impact

//~ Begin Velocity
protected:
	virtual void ApplyVelocityBraking(float InDeltaTime, float InFriction, float InBrakingDeceleration) override; // UCharacterMovementComponent

	//float CurrentCustomFriction;
	//float CurrentCustomBrakingDeceleration;
//~ End Velocity

//~ Begin Vehicle
public:

	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	bool IsInVehicle() const;
//~ End Vehicle

//~ Begin Ladder
public:
	
	UFUNCTION(Category = "Ladder", BlueprintCallable)
	bool IsOnLadder() const;
	
	//UFUNCTION(Category = "Ladder", BlueprintCallable)
	//float GetLadderInputForwardValue() const { return LadderInputForwardValue; }
	
	//UFUNCTION(Category = "Ladder", BlueprintCallable)
	//float GetLadderInputRightValue() const { return LadderInputRightValue; }
	
	UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0", ForceUnits = "cm/s"))
	float LadderMovementVerticalSpeed; // Units/sec

	UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0", ForceUnits = "cm/s"))
	float LadderMovementHorizontalSpeed; // Units/sec

	UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite)
	float LadderJumpOffVelocity;

	//UPROPERTY(Category = "Ladder", EditAnywhere, BlueprintReadWrite)
	//float LadderEnterCooldown;
	
	virtual void SetLadderInput_Replicated(float InForwardValue, float InRightValue);

protected:

	UFUNCTION(Server, Reliable)
	void Server_SetLadderInput(float InForwardValue, float InRightValue);

	virtual void ProcessLadder(float InDeltaTime);

	float LadderInputForwardValue;
	float LadderInputRightValue;
//~ End Ladder

//~ Begin Cling
public:
	
	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool IsClinging() const;
	
	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool CanCling(FAheadObstacleData& OutAheadObstacleData, float InCharacterToClingedClawsHeight = 120.0f, float InMaxDistanceToBringOnPlace = 200.0f);

	UFUNCTION(Category = "Cling", BlueprintCallable)
	bool CanClimb(FAheadObstacleData& OutAheadObstacleData, bool& bNeedCrouchAfterCling, float InCharacterToClingedClawsHeight = 120.0f, float InMaxDistanceToBringOnPlace = 200.0f);

	//UFUNCTION(BlueprintCallable)
	//bool CanClimbOver(FAheadObstacleData& OutAheadObstacleData, float InCharacterToClingedClawsHeight = 120.0f);

	UPROPERTY(Category = "Cling", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0", ForceUnits = "cm/s"))
	float ClingedMovementHorizontalSpeed; // Units/sec

	UPROPERTY(Category = "Cling", EditAnywhere, BlueprintReadWrite)
	float ClingJumpOffVelocity;
	
	virtual void SetClingInput(float InForwardValue, float InRightValue);
protected:
	// @return true, if found obstacle close ahead
	// @return false, if haven't obstacle close ahead
	UFUNCTION()
	bool GetAheadObstacleData(FAheadObstacleData& OutAheadObstacleData, float InCharacterToClingedClawsHeight);

	virtual void ProcessCling(float InDeltaTime);

#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Cling", EditDefaultsOnly)
	bool bDrawClingDebug;
#endif // WITH_EDITORONLY_DATA

	float ClingInputForwardValue;
	float ClingInputRightValue;
//~ End Cling

//~ Begin Cached
protected:

	UPROPERTY()
	TObjectPtr<class AIDCharacter_Base> IDCharacterOwner;

	UPROPERTY()
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
