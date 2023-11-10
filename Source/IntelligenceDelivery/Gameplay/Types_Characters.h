// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Inventory.h"

#include "Types_Characters.generated.h"

USTRUCT(BlueprintType)
struct FCharacterSaveData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Transform", BlueprintReadWrite)
	bool bValidTransform = false;
	
	UPROPERTY(Category = "Transform", BlueprintReadWrite)
	FTransform Transform = FTransform();
	
	UPROPERTY(Category = "Health", BlueprintReadWrite)
	float Health = 100.0f;
	
	UPROPERTY(Category = "Health", BlueprintReadWrite)
	float RestorableHealth = 0.0f;

	UPROPERTY(Category = "Health", BlueprintReadWrite, meta = (DisplayName = "MaxHealth (Read Only)"))
	float MaxHealth_ReadOnly = 100.0f;

	UPROPERTY(Category = "Inventory", BlueprintReadWrite)
	TArray<FInventoryItem> InventoryItemArray = TArray<FInventoryItem>();

	UPROPERTY(Category = "Inventory", BlueprintReadWrite)
	int32 InventoryActiveSlotIndex = 0;
};
