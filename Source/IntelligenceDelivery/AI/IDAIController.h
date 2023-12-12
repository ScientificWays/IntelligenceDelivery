// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Interfaces/TeamInterface.h"

#include "IDAIController.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDAIController : public AAIController, public ITeamInterface
{
	GENERATED_BODY()

public:

	AIDAIController(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaSeconds) override; // AActor
//~ End Initialize

//~ Begin Interact
public:

	UFUNCTION(Category = "Interact", BlueprintCallable)
	bool CheckInteractTraceFailedWith(AActor* InTargetActor) const { return InteractFailedActorSet.Contains(InTargetActor); }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	void HandlePawnInteractTraceFailed();

protected:

	UPROPERTY(Category = "Interact", BlueprintReadOnly, EditDefaultsOnly)
	float InteractFailedActorResetTime;

	struct FInteractFailedActorData
	{
		TWeakObjectPtr<AActor> Actor;
		int32 FailedNum;

		FORCEINLINE bool operator==(const FInteractFailedActorData& InOther) const { return Actor == InOther.Actor; }
		FORCEINLINE bool operator!=(const FInteractFailedActorData& InOther) const { return !(*this == InOther); }
	};
	TSet<FInteractFailedActorData> InteractFailedActorSet;
//~ End Interact

//~ Begin Pawn
public:
	void AddControlRotationBlock(UObject* InObject) { ControlRotationBlockSet.Add(InObject); }
	void RemoveControlRotationBlock(UObject* InObject) { ControlRotationBlockSet.Remove(InObject); }
protected:
	virtual void OnPossess(APawn* InPawn) override; // AController
	virtual void OnUnPossess() override; // AController
	virtual void PawnPendingDestroy(APawn* InPawn) override; // AController
	void NoPerceptionAutoDestroyPawnTick(float InDeltaSeconds);

	UFUNCTION(Category = "Pawn", BlueprintNativeEvent, BlueprintPure, meta = (DisplayName = "NoPerceptionAutoDestroyPawnCheck"))
	bool BP_NoPerceptionAutoDestroyPawnCheck() const;

	UPROPERTY(Category = "Pawn", BlueprintReadOnly)
	TSet<UObject*> ControlRotationBlockSet;

	UPROPERTY(Category = "Pawn", EditDefaultsOnly, BlueprintReadOnly)
	bool bNoPerceptionAutoDestroyPawn;

	UPROPERTY(Category = "Pawn", BlueprintReadOnly)
	int32 NoPerceptionCounter;

	UPROPERTY(Category = "Pawn", EditDefaultsOnly, BlueprintReadOnly)
	int32 NoPerceptionCounterMax;

	UPROPERTY(Category = "Pawn", EditDefaultsOnly, BlueprintReadOnly)
	FVector2D NoPerceptionCheckTimeMinMax;

	bool bNoPerceptionAutoDestroyPawnTick;
	float NoPerceptionCheckTimeLeft;
//~ End Pawn

//~ Begin Path
protected:

	UPROPERTY(Category = "Path", BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<class UIDPFC_Base> BasePFC;
//~ End Path

//~ Begin Blackboard
protected:
	virtual bool InitializeBlackboard(UBlackboardComponent& InBlackboardComponent, UBlackboardData& InBlackboardAsset) override; // AAIController
//~ End Blackboard

//~ Begin View
public:

	UFUNCTION(Category = "View", BlueprintCallable)
	void ClearAllFocuses();

	UPROPERTY(Category = "View", EditAnywhere)
	float FocusInterpSpeed;

	virtual FVector GetFocalPointOnActor(const AActor* Actor) const override; // AAIController
protected:
	virtual void UpdateControlRotation(float InDeltaSeconds, bool bInUpdatePawn) override; // AAIController
//~ End View

//~ Begin Team
public:
	virtual const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) override; // ITeamInderface
//~ End Team

//~ Begin Perception
public:
	class UIDAIPerceptionComponent* GetIDPerceptionComponent() const { return IDAIPerceptionComponent; }
protected:

	UPROPERTY(Category = "Perception", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDAIPerceptionComponent> IDAIPerceptionComponent;
//~ End Perception

//~ Begin State
public:

	UFUNCTION(Category = "State", BlueprintCallable)
	const TSet<FName>& GetStateSet() const { return StateSet; }

	UFUNCTION(Category = "State", BlueprintImplementableEvent, meta = (DisplayName = "On AI state start"))
	void K2_OnAIStateStart(const FName& InStateName);

	UFUNCTION(Category = "State", BlueprintImplementableEvent, meta = (DisplayName = "On AI state end"))
	void K2_OnAIStateEnd(const FName& InStateName);

	virtual void NotifyAIStateStart(const FName& InStateName);
	virtual void NotifyAIStateEnd(const FName& InStateName);
protected:

	UPROPERTY()
	TSet<FName> StateSet;
//~ End State

//~ Begin Hints
public:

	UFUNCTION(Category = "Hints", BlueprintCallable)
	class AAIHint* GetOccupiedAIHint() const { return OccupiedAIHint; }

	UFUNCTION(Category = "Hints", BlueprintCallable)
	void TryOccupyAIHint(class AAIHint* InHint);

	UFUNCTION(Category = "Hints", BlueprintCallable)
	void TryUnOccupyCurrentAIHint();

protected:

	UPROPERTY()
	TObjectPtr<class AAIHint> OccupiedAIHint;
//~ End Hints
	
//~ Begin Firearm
protected:

	UPROPERTY(Category = "Firearm", EditDefaultsOnly, BlueprintReadOnly)
	float FirearmShootDelay;

	UPROPERTY(Category = "Firearm", EditDefaultsOnly, BlueprintReadOnly)
	float FirearmShootDuration;
//~ End Firearm

//~ Begin Debug
public:

	UFUNCTION(Category = "Debug", BlueprintCallable)
	bool IsAIDisabled() const { return bAIDisabled; }

	UFUNCTION(Category = "Debug", BlueprintCallable)
	void UpdateAIDisabled();

protected:

	UPROPERTY()
	bool bAIDisabled;
//~ End Debug

	//UPROPERTY(BlueprintReadWrite)
	//TObjectPtr<class UIDCrowdManager> CrowdManager;

	//struct FTacticTask* StoredTacticTask;
};
