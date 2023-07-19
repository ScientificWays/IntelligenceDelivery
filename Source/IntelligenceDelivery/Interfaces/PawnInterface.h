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
	virtual bool ShouldShowPawnDiedMessage() const { return true; }

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual const FText& GetPawnDisplayName() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual UTexture2D* GetPawnImage() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual UTexture2D* GetPawnImageDead() const = 0;

	UFUNCTION(Category = "Info", BlueprintCallable)
	virtual const FString& GetPawnBotName() const = 0;
//~ End Info
};
