// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Interfaces/TeamInterface.h"
#include "Interfaces/CharacterInterface.h"

#include "NonPlayableCharacter.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API ANonPlayableCharacter : public ACharacter, public ICharacterInterface, public ITeamInterface, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:

	ANonPlayableCharacter(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Initialize
public:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
	void Tick(float InDeltaTime) override; // AActor
	void InitializeAs(const FName& InType);
protected:

	UPROPERTY(ReplicatedUsing = OnRep_NPCType)
	FName NPCType;

	const FNPCTypeData* NPCTypeData;

	FTeamIdentity TeamIdentity;

	bool bInitialized;

	UFUNCTION()
	virtual void OnRep_NPCType();
//~ End Initialize

//~ Begin Input
public:

	UFUNCTION(BlueprintCallable)
	void SetMouseInputScale(float InValue) override { MouseInputScale = InValue; } // ICharacterInterface

protected:
	void SetupPlayerInputComponent(UInputComponent* InInputComponent) override; // APawn

	UPROPERTY(BlueprintReadOnly)
	float MouseInputScale;
//~ End Input

//~ Begin Info
public:
	bool IsPlayerCharacter() const override { return false; } // ICharacterInterface
	bool IsFullHealth() const override; // ICharacterInterface
	bool IsZeroHealth() const override; // ICharacterInterface
	const FName& GetCharacterType() const override { return NPCType; } // ICharacterInterface
//~ End Info
	
//~ Begin Team
public:
	const FTeamIdentity& GetCharacterTeamIdentity() const override { return GetTeamIdentity(); } // ICharacterInterface
	const FTeamIdentity& GetTeamIdentity() const override { return TeamIdentity; } // ITeamInterface
	const bool IsEnemy(AController* InController) const override; // ITeamInterface
//~ End Team
	
//~ Begin View
public:
	bool IsLocallyViewedFirstPerson() const override { return IsLocallyViewed(); } // ICharacterInterface
	FVector GetViewLocation() const override { return GetPawnViewLocation(); } // ICharacterInterface
//~ End View

//~ Begin ICharacterInterface Interface
public:

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	UIDASC_Character* GetASC() const override { return AbilitySystemComponent; }

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	TScriptInterface<class IControllerInterface> GetControllerInterface() const override { return nullptr; }

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	class UFirstPersonMeshComponent* GetFirstPersonArms() const override { return nullptr; }

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	USkeletalMeshComponent* GetCharacterMesh() const override { return GetMesh(); }

	FRotator GetAimRotation() const override { return GetBaseAimRotation(); } // ICharacterInterface
	
	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	UBehaviorTree* GetDefaultBehaviorTree() const override { return DefaultBehaviorTree; }

	void OnDie() override;

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	void OnHealthChanged(float InNewHealth) override;

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	void OnPickupItem(const FInventoryItem& InItem) {}

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	void OnDropItem(const FInventoryItem& InItem) {}

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	void ApplyFlash(float InDuration) override {}

	UFUNCTION(BlueprintCallable, Category = CharacterInterface)
	void OnTraceShootEvade(float InEvadedDamage) override {}
//~ End ICharacterInterface Interface

//~ Begin Incap
protected:
	void SetIncapCurrentNum(int32 InNum) override {} // ICharacterInterface
//~ End Incap
	
//~ Begin Flashlight
public:
	virtual USpotLightComponent* GetFlashlightComponent() const override { return K2_GetFlashlightComponent(); } // ICharacterInterface
	virtual void SetFlashlightRotateToView(const bool bNewState) override {} // ICharacterInterface
protected:
	
	UFUNCTION(Category = "Flashlight", BlueprintImplementableEvent, meta = (DisplayName = "GetFlashlightComponent"))
	USpotLightComponent* K2_GetFlashlightComponent() const;
//~ Begin Flashlight
	
//~ Begin Callbacks
public:
	
	//UPROPERTY(Category = Callbacks, BlueprintAssignable)
	//FDefaultEventSignature OnSwitchActiveItem;

	UPROPERTY(Category = Callbacks, BlueprintAssignable)
	FDefaultEventSignature OnDieDelegate;
//~ End Callbacks

//~ Begin AbilitySystem
public:

	UAbilitySystemComponent* GetAbilitySystemComponent() const override
	{
		return AbilitySystemComponent;
	}
protected:
	float TakeDamage(float InDamageAmount, FDamageEvent const& InDamageEvent, AController* InEventInstigator, AActor* InDamageCauser) override; // AActor

	UPROPERTY(Category = "AbilitySystem", VisibleAnywhere, BlueprintReadOnly)
	class UIDASC_Character* AbilitySystemComponent;
	
	UPROPERTY(Category = "AbilitySystem", VisibleDefaultsOnly, BlueprintReadOnly)
	USkeletalMeshComponent* ItemMesh;

	UPROPERTY()
	FGameplayAbilitySpecHandle PrimaryAbilitySpecHandle;

	UPROPERTY()
	FGameplayAbilitySpecHandle ReloadAbilitySpecHandle;

	FDelegateHandle HealthChangedDelegateHandle;

	FDelegateHandle MoveSpeedChangedDelegateHandle;
//~ End AbilitySystem
	
//~ Begin Cached
protected:
	
	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDCMC_Base> MovementComponent;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	class AIDGameMode* IDGameMode;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	class AIDGameState* IDGameState;
//~ End Cached
	
//~ Begin AI
protected:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UNavigationInvokerComponent* NavigationInvokerComponent;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	UBehaviorTree* DefaultBehaviorTree;
//~ End AI

//~ Begin Controller
protected:

	//UPROPERTY(Replicated, BlueprintReadOnly, Category = "Controller")
	//float ReplicatedControlPitch;

	//UPROPERTY(Replicated, BlueprintReadOnly, Category = "Controller")
	//float ReplicatedControlYaw;
//~ End Controller

//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void InitAnimationData();
//~ End Animation

//~ Begin Vehicle
protected:
	class AIDVehicle* GetActiveVehicle() const override { return nullptr; } // ICharacterInterface
	bool TryEnterVehicle(class AIDVehicle* InVehicle) override { return false; } // ICharacterInterface
	bool TryLeaveVehicle() override { return false; } // ICharacterInterface
//~ End Vehicle

//~ Begin Ladder
protected:
	class ALadderActor* GetActiveLadder() const override { return nullptr; } // ICharacterInterface
	void SetActiveLadder(class ALadderActor* InLadder) override {} // ICharacterInterface
//~ End Ladder

//~ Begin Parkour
protected:
	virtual bool IsActiveCling() const override { return /*bActiveCling*/false; } // ICharacterInterface
	virtual void SetActiveCling(bool bActive) override { /*bActiveCling = bActive;*/ } // ICharacterInterface
//~ End Parkour
};
