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
