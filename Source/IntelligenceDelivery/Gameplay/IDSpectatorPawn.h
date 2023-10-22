// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDSpectatorPawn.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AIDSpectatorPawn : public ASpectatorPawn
{
	GENERATED_BODY()

public:

	AIDSpectatorPawn();

//~ Begin Input
protected:
	virtual void SetupPlayerInputComponent(UInputComponent* InInputComponent) override; // APawn
//~ End Input
};
