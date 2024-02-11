// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "PawnInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta = (CannotImplementInterfaceInBlueprint))
class UPawnInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API IPawnInterface
{
	GENERATED_BODY()

//~ Begin Info
public:

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual const FText& GetPawnDisplayName() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual TSoftObjectPtr<UTexture2D> GetPawnImage() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual TSoftObjectPtr<UTexture2D> GetPawnImageDead() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual const FString& GetPawnBotName() const = 0;
//~ End Info

//~ Begin AI
public:
	virtual void NotifyAIStateStart(const FName& InStateName, const bool bFromOwnerChange) = 0;
	virtual void NotifyAIStateEnd(const FName& InStateName, const bool bFromOwnerChange) = 0;
//~ End AI
	
//~ Begin Health
public:

	UFUNCTION(Category = "Health", BlueprintCallable)
	virtual void HandleZeroHealthDamageRemainder(float InRemainder, const FReceiveDamageData& InData) {};
//~ End Health
	
//~ Begin Death
public:

	UFUNCTION(Category = "Death", BlueprintCallable)
	virtual void Kill() = 0;
//~ End Death
};
