// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/IDDamageType_Base.h"

#include "IDDamageType_Explosion.generated.h"

/**
 * 
 */
UCLASS()
class UIDDamageType_Explosion : public UIDDamageType_Base
{
	GENERATED_BODY()

public:

	UIDDamageType_Explosion();

//~ Begin Stumble
public:
	
	UPROPERTY(Category = "Stumble", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> StumbleEffectClass = nullptr;
	
	UPROPERTY(Category = "Stumble", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UCurveFloat> DamageToStumbleDurationCurve = nullptr;
//~ End Stumble
};
