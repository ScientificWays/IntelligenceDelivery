// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDPhysicsCollisionHandler.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDPhysicsCollisionHandler : public UPhysicsCollisionHandler
{
	GENERATED_BODY()

public:

	UIDPhysicsCollisionHandler();
	
//~ Begin Initialize
protected:
	void InitCollisionHandler() override; // UPhysicsCollisionHandler
//~ End Initialize

//~ Begin Notifies
protected:
	void HandlePhysicsCollisions_AssumesLocked(TArray<FCollisionNotifyInfo>& InPendingCollisionNotifies) override; // UPhysicsCollisionHandler
//~ End Notifies

//~ Begin Impact
protected:
	void HandleSingleImpact(const FRigidBodyCollisionInfo& InInfo0, const FRigidBodyCollisionInfo& InInfo1, const FCollisionImpactData& InImpactData);
	
	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float ImpactVelocityThreshold;

	UPROPERTY(Category = "Impact", EditAnywhere, BlueprintReadWrite)
	float AngularImpactVelocityThreshold;
//~ End Impact

//~ Begin Cached
public:
	void SetIDGameState(class AIDGameState* InIDGameState) { IDGameState = InIDGameState; }
protected:

	UPROPERTY()
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
