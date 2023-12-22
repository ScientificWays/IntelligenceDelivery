// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_AI.generated.h"

UENUM(BlueprintType)
enum class EIDAIFocusPriority : uint8
{
	Default = 0u,
	Move = 1u,
	Gameplay1 = 2u,
	Gameplay2 = 3u,
	Gameplay3 = 4u
};

namespace FIDBlackboard
{
	const FName KeyTargetActor = TEXT("TargetActor");
	const FName KeyTargetLocation = TEXT("TargetLocation");

	const FName KeyFollowActor = TEXT("FollowActor");
	const FName KeyInteractActor = TEXT("InteractActor");

	const FName KeyHintActor = TEXT("HintActor");

	const FName CombatDesiredRangeMax = TEXT("CombatDesiredRangeMax");
	const FName FirearmShootDelay = TEXT("FirearmShootDelay");
	const FName FirearmShootDuration = TEXT("FirearmShootDuration");
}
