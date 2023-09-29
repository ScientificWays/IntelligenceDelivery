// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/SquadHint_Defence.h"

#include "Interfaces/TeamInterface.h"
#include "Interfaces/ControllerInterface.h"

#include "AI/IDCrowdManager.h"

#include "IDAIController.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDAIController : public AAIController, public IControllerInterface, public ITeamInterface
{
	GENERATED_BODY()

public:

	AIDAIController(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaTime) override; // AActor
//~ End Initialize

//~ Begin Pawn
public:
	virtual class UIDASC_Character* TryGetCharacterASC() const override; // IControllerInterface
protected:
	virtual void OnPossess(APawn* InPawn) override; // AController
	virtual void OnUnPossess() override; // AController
//~ End Pawn

//~ Begin Info
public:
	virtual bool IsAlive() const override; // IControllerInterface
//~ End Info
	
//~ Begin View
public:

	UFUNCTION(Category = "View", BlueprintCallable)
	void ClearAllFocuses();

	UPROPERTY(Category = "View", EditAnywhere)
	float FocusInterpSpeed;

protected:
	virtual void UpdateControlRotation(float InDeltaTime, bool bInUpdatePawn) override; // AAIController
//~ End View

//~ Begin Team
public:
	virtual const FTeamIdentity& GetControllerTeamIdentity() const override { return GetTeamIdentity(); } // IControllerInterface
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

public:

	UFUNCTION(BlueprintCallable)
	bool IsAIDisabled() const { return bAIDisabled; }

	UFUNCTION(BlueprintCallable)
	void UpdateAIDisabled();

	UFUNCTION(BlueprintCallable)
	bool CanShoot();

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<class UIDCrowdManager> CrowdManager;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UCrowdFollowingComponent> CrowdFollowingComponent;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<class ASquadHint_Defence> StoredDefenceTarget;

	struct FTacticTask* StoredTacticTask;

protected:

	UPROPERTY()
	bool bAIDisabled;
};
