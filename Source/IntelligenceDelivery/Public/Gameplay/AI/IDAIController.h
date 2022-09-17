// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Interfaces/ControllerInterface.h"

#include "Mapping/SquadHint_Defence.h"

#include "IDAIController.generated.h"

class UCrowdFollowingComponent;
class UCrowdManager;
struct FAIGridPoint;

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDAIController : public AAIController, public IControllerInterface
{
	GENERATED_BODY()

public:

	AIDAIController();

//~ Begin Initialize
protected:
	void BeginPlay() override; // AActor
	void Tick(float InDeltaTime) override; // AActor
//~ End Initialize

//~ Begin Pawn
public:
	class UIDASC_Character* TryGetCharacterASC() const override; // IControllerInterface
protected:
	void OnPossess(APawn* InPawn) override; // AController
	void OnUnPossess() override; // AController
//~ End Pawn

//~ Begin Info
public:
	const FTeamIdentity& GetTeamIdentity() const override; // IControllerInterface
	bool IsAlive() const override; // IControllerInterface
//~ End Info

//~ Begin AI
public:
	UIDAIPerceptionComponent* GetIDPerceptionComponent() const { return IDAIPerceptionComponent; }
protected:

	UPROPERTY(Category = AI, VisibleAnywhere, BlueprintReadOnly)
	class UIDAIPerceptionComponent* IDAIPerceptionComponent;
//~ End AI

public:

	UFUNCTION(BlueprintCallable)
	bool IsAIDisabled() const
	{
		return bAIDisabled;
	}

	UFUNCTION(BlueprintCallable)
	void UpdateAIDisabled();

	UFUNCTION(BlueprintCallable)
	bool IsEnemy(AController* InController) const;

	UFUNCTION(BlueprintCallable)
	bool CanShoot();

	virtual void UpdateControlRotation(float DeltaTime, bool bUpdatePawn) override;

	UPROPERTY(BlueprintReadWrite)
	class UIDCrowdManager* CrowdManager;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UCrowdFollowingComponent* CrowdFollowingComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UAISenseConfig_Sight* SightConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UAISenseConfig_Hearing* HearingConfig;

	FAIGridPoint* StoredAIGridPoint;

	class ASquadHint_Defence* StoredDefenceTarget;

protected:

	UPROPERTY()
	bool bAIDisabled;
};
