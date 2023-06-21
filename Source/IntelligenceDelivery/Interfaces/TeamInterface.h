// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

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
	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual const FTeamIdentity& GetTeamIdentity() const = 0;

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "Same, Friendly, Enemy"))
	virtual const bool IsEnemy(AActor* InActor) const;

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "Same, Friendly, Enemy"))
	virtual const bool IsEqualTeam(AActor* InActor) const;
//~ End Team
};
