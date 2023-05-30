// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDSave_PlayerMappedKeys.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDSave_PlayerMappedKeys : public USaveGame
{
	GENERATED_BODY()
	
public:

	UPROPERTY(Category = "Input", BlueprintReadWrite)
	TMap<FName, FKey> PlayerMappedKeys;
};
