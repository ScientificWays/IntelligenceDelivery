// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Characters/PlayableCharacter.h"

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
class AAgentCharacter : public APlayableCharacter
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

//~ Begin AbilitySystem
protected:
	void UpdateHealthBasedState() override; // APlayableCharacter
	//~ End APlayableCharacterInterface Interface
//~ End AbilitySystem

//~ Begin Movement
	UPROPERTY(Category = Movement, EditDefaultsOnly, BlueprintReadOnly)
	float AverageSpeedHealthThreshold;

	UPROPERTY(Category = Movement, EditDefaultsOnly, BlueprintReadOnly)
	float SlowSpeedHealthThreshold;
//~ End Movement
	
//~ Begin Scooter
protected:

	UPROPERTY(Category = Scooter, EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ScooterAbilityClass;
//~ End Scooter
};
