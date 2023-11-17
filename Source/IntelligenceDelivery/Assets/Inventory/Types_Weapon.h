// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Weapon.generated.h"

UENUM(BlueprintType)
enum class ESlotType : uint8
{
	Primary = 0u,
	Secondary = 1u,
	Throwable = 2u,
	Consumable = 3u,
	Placeable = 4u,
	Active = 255u
};
