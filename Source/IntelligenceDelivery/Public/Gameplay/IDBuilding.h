// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/GameplayTypes.h"

#include "Framework/FrameworkTypes.h"

#include "Interfaces/TeamInterface.h"

#include "IDBuilding.generated.h"

/**
 *
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDBuilding : public APawn, public ITeamInterface, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:	

	AIDBuilding();
	
//~ Begin UObject Interface
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
//~ End UObject Interface

//~ Begin Initialize
protected:
	//virtual bool IsNetRelevantFor(const AActor* InRealViewer, const AActor* InViewTarget, const FVector& InSourceLocation) const;
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Tick
protected:
	virtual void Tick(float InDeltaTime) override; // AActor
//~ End Tick
	
//~ Begin Controller
protected:
	void PossessedBy(AController* InController) override; // APawn
	
	UPROPERTY(Category = "Controller", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UBehaviorTree> ControllerBehaviorTree;
//~ End Controller

//~ Begin AbilitySystem
public:
	UAbilitySystemComponent* GetAbilitySystemComponent() const override; // IAbilitySystemInterface
	
protected:
	virtual float TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) override; // AActor

	UPROPERTY(Category = "AbilitySystem", VisibleAnywhere, BlueprintReadOnly)
	class UIDASC_Building* AbilitySystemComponent;

	UPROPERTY(Category = "AbilitySystem", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class UIDAttributeSet_Base> AttributeSetClass;
//~ End AbilitySystem
	
//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	class UIDAnimInstance_Building* GetBuildingAnimInstance() const;
//~ End Animation

//~ Begin Components
public:
	
	UFUNCTION(Category = Components, BlueprintCallable)
	USkeletalMeshComponent* GetMeshComponent() const { return MeshComponent; }

	UFUNCTION(Category = Components, BlueprintCallable)
	UBoxComponent* GetBoundsComponent() const { return BoundsComponent; }

protected:

	UPROPERTY(Category = Components, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> MeshComponent;

	UPROPERTY(Category = Components, VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> BoundsComponent;
//~ End Components

//~ Begin Owner
//~ End Owner

//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	const bool IsEnemy(AController* InController) const override; // ITeamInterface
//~ End Team
};
