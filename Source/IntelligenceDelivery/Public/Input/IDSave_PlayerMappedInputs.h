// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDSave_PlayerMappedInputs.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDSave_PlayerMappedInputs : public USaveGame
{
	GENERATED_BODY()
	
public:

	UPROPERTY(Category = "Input", BlueprintReadWrite)
	TMap<FName, FKey> PlayerMappedInputs;
};
