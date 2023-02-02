// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "Gameplay/GameplayTypes.h"

#include "CharacterInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta = (CannotImplementInterfaceInBlueprint))
class UCharacterInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API ICharacterInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

//~ Begin Info
	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual bool IsPlayerCharacter() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual bool IsFullHealth() const = 0;
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual bool IsZeroHealth() const = 0;
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual const FName& GetCharacterType() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable, meta = (GetByRef))
	virtual const FTeamIdentity& GetCharacterTeamIdentity() const = 0;
//~ End Info
	
//~ Begin Controller
	UFUNCTION(Category = "Controller", BlueprintCallable)
	virtual TScriptInterface<IControllerInterface> GetControllerInterface() const = 0;

	UFUNCTION(Category = "Controller", BlueprintCallable)
	virtual FRotator GetAimRotation() const = 0;
//~ End Controller

//~ Begin View
	UFUNCTION(Category = "View", BlueprintCallable)
	virtual FVector GetViewLocation() const = 0;

	UFUNCTION(Category = "View", BlueprintCallable)
	virtual bool IsLocallyViewedFirstPerson() const = 0;
//~ End View

//~ Begin AbilitySystem
	UFUNCTION(BlueprintCallable)
	virtual UIDASC_Character* GetASC() const = 0;

	UFUNCTION(Category = "Events", BlueprintCallable)
	virtual void OnPickupItem(const FInventoryItem& InItem) = 0;

	UFUNCTION(Category = "Events", BlueprintCallable)
	virtual void OnDropItem(const FInventoryItem& InItem) = 0;
//~ End AbilitySystem

//~ Begin Meshes
	UFUNCTION(BlueprintCallable)
	virtual class UFirstPersonMeshComponent* GetFirstPersonArms() const = 0;

	UFUNCTION(BlueprintCallable)
	virtual USkeletalMeshComponent* GetCharacterMesh() const = 0;
//~ End Meshes
	
//~ Begin AI
	UFUNCTION(BlueprintCallable)
	virtual UBehaviorTree* GetDefaultBehaviorTree() const = 0;

	//UFUNCTION(Category = "AI", BlueprintCallable)
	//virtual void ActivateBehaviorTree() = 0;

	//UFUNCTION(Category = "AI", BlueprintCallable)
	//virtual void DeactivateBehaviorTree() = 0;
//~ End AI
	
//~ Begin Events
	UFUNCTION(Category = "Events", BlueprintCallable)
	virtual void OnHealthChanged(float InNewHealth) = 0;

	UFUNCTION(Category = "Events", BlueprintCallable)
	virtual void OnTraceShootEvade(float InEvadedDamage) = 0;

	UFUNCTION(BlueprintCallable)
	virtual void OnDie() = 0;
//~ End Events
	
//~ Begin Input
public:

	UFUNCTION(Category = "Input", BlueprintCallable)
	virtual void SetMouseInputScale(float InValue) = 0;
//~ End Input

//~ Begin Incap
public:
	UFUNCTION(Category = "Incap", BlueprintCallable)
	virtual void SetIncapCurrentNum(int32 InNum) = 0;
//~ End Incap

//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	virtual class UIDAnimInstance_FirstPerson* GetFirstPersonAnimInstance() const;

	UFUNCTION(Category = "Animation", BlueprintCallable)
	virtual class UIDAnimInstance_ThirdPerson* GetThirdPersonAnimInstance() const;
//~ End Animation

//~ Begin Flash
public:

	UFUNCTION(Category = Flash, BlueprintCallable)
	virtual void ApplyFlash(float InDuration) = 0;
//~ End Flash
	
//~ Begin Flashlight
public:

	UFUNCTION(Category = "Flashlight", BlueprintCallable)
	virtual USpotLightComponent* GetFlashlightComponent() const = 0;

	UFUNCTION(Category = "Flashlight", BlueprintCallable)
	virtual void SetFlashlightRotateToView(const bool bNewState) = 0;
//~ End Flashlight

//~ Begin Vehicle
public:
	
	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	virtual class AIDVehicle* GetActiveVehicle() const = 0;

	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintAuthorityOnly)
	virtual bool TryEnterVehicle(class AIDVehicle* InVehicle) = 0;
	
	UFUNCTION(Category = "Vehicle", BlueprintCallable, BlueprintAuthorityOnly)
	virtual bool TryLeaveVehicle() = 0;
//~ End Vehicle

//~ Begin Ladder
public:
	
	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	virtual class ALadderActor* GetActiveLadder() const = 0;
	
	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	virtual void SetActiveLadder(class ALadderActor* InLadder) = 0;
//~ End Ladder

//~ Begin Ladder
public:

	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	virtual bool IsActiveCling() const = 0;

	UFUNCTION(Category = "Vehicle", BlueprintCallable)
	virtual void SetActiveCling(bool bActive) = 0;
//~ End Ladder
};
