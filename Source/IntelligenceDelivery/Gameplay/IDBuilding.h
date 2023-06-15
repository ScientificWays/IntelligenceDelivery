// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"
#include "Framework/Types_Framework.h"

#include "Interfaces/TeamInterface.h"

#include "IDBuilding.generated.h"

/**
 *
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDBuilding : public APawn, public ITeamInterface, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
	friend class UIDASC_Building;

public:	

	AIDBuilding();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor
	
//~ Begin Replication
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	//virtual bool IsNetRelevantFor(const AActor* InRealViewer, const AActor* InViewTarget, const FVector& InSourceLocation) const;
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Destroyed() override; // AActor
//~ End Initialize

//~ Begin Tick
protected:
	virtual void Tick(float InDeltaTime) override; // AActor
//~ End Tick
	
//~ Begin Controller
protected:
	void PossessedBy(AController* InController) override; // APawn
//~ End Controller

//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	const FTeamIdentity& GetDefaultTeamIdentity() const { return DefaultTeamIdentity; }
protected:
	
	UPROPERTY(Category = "Team", EditAnywhere, BlueprintReadOnly)
	FTeamIdentity DefaultTeamIdentity;
//~ End Team

//~ Begin Info
public:
	const FText& GetBuildingDisplayName() const { return BuildingDisplayName; }
protected:

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditDefaultsOnly)
	FText BuildingDisplayName;
//~ End Info

//~ Begin AbilitySystem
public:
	UAbilitySystemComponent* GetAbilitySystemComponent() const override; // IAbilitySystemInterface
	
protected:

	UPROPERTY(Category = "AbilitySystem", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDASC_Building> BuildingASC;

	UPROPERTY(Category = "AbilitySystem", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDAttributeSet_Base> AttributeSetClass;
//~ End AbilitySystem
	
//~ Begin Health
protected:
	virtual float TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) override; // AActor
	virtual void OnHealthChanged(float InHealth);
	virtual void OnMaxHealthChanged(float InMaxHealth);
	virtual void OnZeroHealth();
//~ End Health

//~ Begin Death
protected:
	virtual void HandleDeath();
//~ End Death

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
	
//~ Begin AI
public:

	UFUNCTION(Category = "AI", BlueprintCallable)
	UBehaviorTree* GetDefaultBehaviorTree() const { return DefaultBehaviorTree; }

protected:
	
	UPROPERTY(Category = "AI", EditAnywhere)
	TObjectPtr<UBehaviorTree> DefaultBehaviorTree;
//~ End AI

//~ Begin Owner
//~ End Owner
};
