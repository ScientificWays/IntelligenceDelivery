// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_AI.generated.h"

UENUM(BlueprintType)
enum class EIDAIFocusPriority : uint8
{
	Default = 0u,
	Move = 1u,
	Gameplay = 2u
};
