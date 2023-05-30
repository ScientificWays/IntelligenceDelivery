// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"
#include "Gameplay/Characters/PlayerCharacter.h"

#include "Animation/Types_Animation.h"

#include "InterceptorCharacter.generated.h"

/**
* 
*/
UCLASS()
class INTELLIGENCEDELIVERY_API AInterceptorCharacter : public APlayerCharacter
{
	GENERATED_BODY()

public:

	AInterceptorCharacter();
	
//~ Begin Initialize
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
	void Tick(float InDeltaTime) override; // AActor
//~ End Initialize

//~ Begin Controller
protected:
	virtual void BecomeViewTarget(APlayerController* InPlayerController) override; // AActor
	virtual void EndViewTarget(APlayerController* InPlayerController) override; // AActor
//~ End Controller

//~ Begin Info
public:
	
	//UFUNCTION(Category = "Info", BlueprintCallable, meta = (GetByRef))
	//const FName& GetInterceptorClassName() const { return InterceptorClassName; }
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	bool IsSupportInterceptor() const { return bBossInterceptor; }
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	bool IsBossInterceptor() const { return bBossInterceptor; }

protected:
	
	//UPROPERTY(Category = "Info", EditDefaultsOnly)
	//FName InterceptorClassName;

	UPROPERTY(Category = "Info", EditDefaultsOnly)
	bool bSupportInterceptor;

	UPROPERTY(Category = "Info", EditDefaultsOnly)
	bool bBossInterceptor;
//~ End Info
	
//~ Begin Type
public:

	UFUNCTION(Category = Type, BlueprintCallable)
	const FMeleeData& GetMeleeData() const { return MeleeData; }

protected:

	void Initialize();
	void InitializeAnimationData();

	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly)
	bool bInventoryBased;

	// Array index is used as slot
	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "bInventoryBased"))
	TArray<FName> ItemArray;
	
	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	FFirstPersonStaticAnimationData FirstPersonStaticAnimationData;
	
	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	FThirdPersonStaticAnimationData ThirdPersonStaticAnimationData;
	
	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	TSubclassOf<class UIDGA_Base> AbilityPrimary;
	
	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	TSubclassOf<class UIDGA_Base> AbilitySecondary;
	
	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	TSubclassOf<class UIDGA_Base> AbilityReload;

	UPROPERTY(Category = Type, EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bInventoryBased"))
	FMeleeData MeleeData;
//~ End Type

//~ Begin Nightvision
protected:

	UPROPERTY(Category = Nightvision, VisibleAnywhere)
	TObjectPtr<UPointLightComponent> NightvisionComponent;
//~ End Nightvision
	
//~ Begin GhostMode
protected:
	void PostGhostModeChanged() override; // APlayerCharacter
//~ End GhostMode
};
