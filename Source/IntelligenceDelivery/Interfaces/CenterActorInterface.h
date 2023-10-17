// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "CenterActorInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, NotBlueprintable)
class UCenterActorInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API ICenterActorInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	UFUNCTION(Category = "State", BlueprintCallable)
	virtual bool IsValid() const = 0;

	UFUNCTION(Category = "State", BlueprintCallable)
	virtual bool IsFull() const = 0;

	UFUNCTION(Category = "State", BlueprintCallable)
	virtual float GetLocationUpdateDeltaSeconds() const = 0;

	UFUNCTION(Category = "Properties", BlueprintCallable)
	virtual int32 GetMaxSurroundingPawnsNum() const = 0; // Recommended to set: (DesiredRadius / 130.0) or less

	UFUNCTION(Category = "Properties", BlueprintCallable)
	virtual float GetDesiredRadius() const = 0;

	UFUNCTION(Category = "Properties", BlueprintCallable)
	virtual float GetRequiredRadius() const = 0;

	// @return true, if added
	UFUNCTION(Category = "Surrounding pawns", BlueprintCallable)
	virtual bool TryAddSurroundingPawn(APawn* InPawn) = 0;

	UFUNCTION(Category = "Surrounding pawns", BlueprintCallable)
	virtual void RemoveSurroundingPawn(APawn* InPawn) = 0;

	UFUNCTION(Category = "Surrounding pawns", BlueprintCallable)
	virtual const TArray<APawn*>& GetSurroundingPawns() const = 0;
};
