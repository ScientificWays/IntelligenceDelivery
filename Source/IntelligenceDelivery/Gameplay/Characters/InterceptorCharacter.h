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
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AInterceptorCharacter : public APlayerCharacter
{
	GENERATED_BODY()

public:

	AInterceptorCharacter(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Initialize
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
	void Tick(float InDeltaSeconds) override; // AActor
//~ End Initialize

//~ Begin Controller
protected:
	virtual void BecomeViewTarget(APlayerController* InPlayerController) override; // AActor
	virtual void EndViewTarget(APlayerController* InPlayerController) override; // AActor
//~ End Controller

//~ Begin Info
public:
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	bool IsSupportInterceptor() const { return bBossInterceptor; }
	
	UFUNCTION(Category = "Info", BlueprintCallable)
	bool IsBossInterceptor() const { return bBossInterceptor; }

	UFUNCTION(Category = "Info", BlueprintCallable)
	bool ShouldShowAbilityGrid() const { return bShowAbilityGrid; }

protected:
	
	UPROPERTY(Category = "Info", EditDefaultsOnly)
	bool bSupportInterceptor;

	UPROPERTY(Category = "Info", EditDefaultsOnly)
	bool bBossInterceptor;

	UPROPERTY(Category = "Info", EditDefaultsOnly)
	bool bShowAbilityGrid;
//~ End Info
	
//~ Begin Nightvision
protected:

	UPROPERTY(Category = Nightvision, VisibleAnywhere)
	TObjectPtr<UPointLightComponent> NightvisionComponent;
//~ End Nightvision
	
//~ Begin GhostMode
protected:
	void HandleGhostModeChanged() override; // APlayerCharacter
//~ End GhostMode
};
