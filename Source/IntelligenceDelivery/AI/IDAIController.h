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

	AIDAIController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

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

//~ Begin Team
public:
	virtual const FTeamIdentity& GetControllerTeamIdentity() const override { return GetTeamIdentity(); } // IControllerInterface
	virtual const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) override; // ITeamInderface
//~ End Team

//~ Begin AI
public:
	UIDAIPerceptionComponent* GetIDPerceptionComponent() const { return IDAIPerceptionComponent; }
protected:

	UPROPERTY(Category = "AI", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDAIPerceptionComponent> IDAIPerceptionComponent;
//~ End AI

public:

	UFUNCTION(BlueprintCallable)
	bool IsAIDisabled() const { return bAIDisabled; }

	UFUNCTION(BlueprintCallable)
	void UpdateAIDisabled();

	UFUNCTION(BlueprintCallable)
	bool CanShoot();

	virtual void UpdateControlRotation(float DeltaTime, bool bUpdatePawn) override;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<class UIDCrowdManager> CrowdManager;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UCrowdFollowingComponent> CrowdFollowingComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UAISenseConfig_Sight> SightConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UAISenseConfig_Hearing> HearingConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UAISenseConfig_Damage> DamageConfig;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<class ASquadHint_Defence> StoredDefenceTarget;

	struct FTacticTask* StoredTacticTask;

protected:

	UPROPERTY()
	bool bAIDisabled;
};
