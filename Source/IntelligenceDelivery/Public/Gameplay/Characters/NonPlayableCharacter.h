// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "NonPlayableCharacter.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API ANonPlayableCharacter : public AIDCharacter_Base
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

	bool bInitialized;

	UFUNCTION()
	virtual void OnRep_NPCType();
//~ End Initialize
	
//~ Begin Info
public:
	bool IsPlayerCharacter() const override { return false; } // AIDCharacter_Base
//~ End Info
	
//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override { return TeamIdentity; } // ITeamInterface
protected:
	FTeamIdentity TeamIdentity;
//~ End Team
	
//~ Begin Health
protected:
	void OnDie() override; // AIDCharacter_Base
//~ End Health
	
//~ Begin Input
protected:
	void SetupPlayerInputComponent(UInputComponent* InInputComponent) override; // APawn
//~ End Input

//~ Begin AbilitySystem
protected:

	UPROPERTY(Category = "AbilitySystem", VisibleDefaultsOnly, BlueprintReadOnly)
	USkeletalMeshComponent* ItemMeshComponent;

	UPROPERTY()
	FGameplayAbilitySpecHandle PrimaryAbilitySpecHandle;

	UPROPERTY()
	FGameplayAbilitySpecHandle ReloadAbilitySpecHandle;
//~ End AbilitySystem
	
//~ Begin Animation
public:

	//UFUNCTION(Category = "Animation", BlueprintCallable)
	void InitNPCAnimationData();
//~ End Animation
};
