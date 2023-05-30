// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Characters/PlayerCharacter.h"

#include "AgentCharacter.generated.h"

/**
*	||===  || ||  | \   ||  | \   ||  \\  //     | \  / |  / _ \  | \  / |  ||===  | \   ||  ======
*	||     || ||  ||\\  ||  ||\\  ||   \\//      ||\\//||  || ||  ||\\//||  ||___  ||\\  ||    ||
*	||===  ||_||  || \\ ||  || \\ ||    //       || \/ ||  ||_||  || \/ ||  ||     || \\ ||    ||
*	||     \   /  ||  \\||  ||  \\||   //        ||    ||  \   /  ||    ||  ||===  ||  \\||    ||
* 
*                                             ||
*                                             ||
*                                             ||
*                                             ||
*                                             ||
*                                             ||
*                                             ||
*                                         ____||____
*                                         \        /
*                                          \      /
*                                           \    /
*                                            \  /
*                                             \/
*/
UCLASS()
class AAgentCharacter : public APlayerCharacter
{
	GENERATED_BODY()

public:

	AAgentCharacter();

//~ Begin Initialize
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Health
protected:
	virtual void UpdateHealthBasedState() override; // AIDCharacter_Base
	
	UPROPERTY(Category = "Health", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> NormalHealthThresholdEffectClass;

	UPROPERTY(Category = "Health", EditDefaultsOnly, BlueprintReadOnly)
	float AverageHealthThreshold;
	
	UPROPERTY(Category = "Health", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> AverageHealthThresholdEffectClass;

	UPROPERTY(Category = "Health", EditDefaultsOnly, BlueprintReadOnly)
	float LowHealthThreshold;
	
	UPROPERTY(Category = "Health", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> LowHealthThresholdEffectClass;

private:
	FActiveGameplayEffectHandle CurrentHealthBasedGameplayEffectHandle;

	UPROPERTY()
	TSubclassOf<UGameplayEffect> CurrentHealthBasedEffectClass;
//~ End Health

//~ Begin Scooter
protected:

	UPROPERTY(Category = Scooter, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ScooterAbilityClass;
//~ End Scooter
};
