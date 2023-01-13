// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "TeamInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta = (CannotImplementInterfaceInBlueprint))
class UTeamInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API ITeamInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

//~ Begin Team
	UFUNCTION(Category = Team, BlueprintCallable, meta = (GetByRef))
	virtual const FTeamIdentity& GetTeamIdentity() const = 0;

	UFUNCTION(Category = Team, BlueprintCallable, meta = (GetByRef))
	virtual const bool IsEnemy(AController* InController) const = 0;
//~ End Team
};
