// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "Gameplay/Types_Gameplay.h"
#include "Framework/Types_Framework.h"

#include "ControllerInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta = (CannotImplementInterfaceInBlueprint))
class UControllerInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API IControllerInterface
{
	GENERATED_BODY()
		
//~ Begin Pawn
public:

	UFUNCTION(Category = Pawn, BlueprintCallable)
	virtual class UIDASC_Character* TryGetCharacterASC() const = 0;
//~ End Pawn

//~ Begin Info
public:

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual bool IsAlive() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable, meta = (GetByRef))
	virtual const FTeamIdentity& GetControllerTeamIdentity() const = 0;
//~ End Info
	
//~ Begin AI
public:

	UFUNCTION(Category = "AI", BlueprintCallable)
	virtual class UIDAIPerceptionComponent* GetIDPerceptionComponent() const = 0;
//~ End AI
};
