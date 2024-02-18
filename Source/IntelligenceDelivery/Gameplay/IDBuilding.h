// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"
#include "Framework/Types_Framework.h"

#include "Interfaces/PawnInterface.h"
#include "Interfaces/TeamInterface.h"

#include "IDBuilding.generated.h"

/**
 *
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDBuilding : public APawn, public IPawnInterface, public ITeamInterface, public IAbilitySystemInterface, public IGameplayTagAssetInterface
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
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor
//~ End Initialize

//~ Begin Tick
protected:
	virtual void Tick(float InDeltaSeconds) override; // AActor
//~ End Tick
	
//~ Begin Controller
protected:
	void PossessedBy(AController* InController) override; // APawn
//~ End Controller

//~ Begin Team
public:
	virtual const FTeamIdentity& GetTeamIdentity() const override; // ITeamInterface
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) override; // ITeamInderface

	const FName& GetDefaultTeamIdentity() const { return DefaultTeamIdentity; }
protected:

	UPROPERTY(Category = "Team", EditAnywhere, BlueprintReadWrite)
	FTeamIdentity DefaultTeamIdentity;
//~ End Team

//~ Begin Info
public:
	const FText& GetPawnDisplayName() const override { return BuildingDisplayName; } // IPawnInterface
	TSoftObjectPtr<UTexture2D> GetPawnImage() const { return BuildingImage; } // IPawnInterface
	TSoftObjectPtr<UTexture2D> GetPawnImageDead() const { return BuildingImageDead; } // IPawnInterface
	const FString& GetPawnBotName() const { return BuildingBotName; } // IPawnInterface
protected:

	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	FText BuildingDisplayName;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	TSoftObjectPtr<UTexture2D> BuildingImage;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly, EditAnywhere)
	TSoftObjectPtr<UTexture2D> BuildingImageDead;
	
	UPROPERTY(Category = "Info", EditAnywhere, BlueprintReadOnly)
	FString BuildingBotName;
//~ End Info

//~ Begin AI
public:

	UFUNCTION(Category = "AI", BlueprintCallable)
	void GetOwnerStateSet(TSet<FName>& OutStateSet) const;

	UFUNCTION(Category = "AI", BlueprintImplementableEvent, meta = (DisplayName = "On AI state start"))
	void BP_OnAIStateStart(const FName& InStateName, const bool bInControllerChanged);

	UFUNCTION(Category = "AI", BlueprintImplementableEvent, meta = (DisplayName = "On AI state end"))
	void BP_OnAIStateEnd(const FName& InStateName, const bool bInControllerChanged);

protected:
	virtual void NotifyAIStateStart(const FName& InStateName, const bool bInControllerChanged) override; // IPawnInterface
	virtual void NotifyAIStateEnd(const FName& InStateName, const bool bInControllerChanged) override; // IPawnInterface
//~ End AI

//~ Begin AbilitySystem
public:
	UAbilitySystemComponent* GetAbilitySystemComponent() const override; // IAbilitySystemInterface	
protected:

	UPROPERTY(Category = "AbilitySystem", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDASC_Building> BuildingASC;

	UPROPERTY(Category = "AbilitySystem", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class UIDAttributeSet_Base> AttributeSetClass;
//~ End AbilitySystem
	
//~ Begin GameplayTags
public:
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& OutTagContainer) const override; // IGameplayTagAssetInterface
//~ End GameplayTags

//~ Begin Health
protected:
	virtual float TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) override; // AActor
	virtual void OnHealthChanged(float InOldHealth, float InNewHealth);
	virtual void OnMaxHealthChanged(float InMaxHealth);
	virtual void OnZeroHealth();
//~ End Health

//~ Begin Death
protected:
	virtual void Kill() override; // IPawnInterface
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
