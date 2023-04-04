// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "DelegateTypes.generated.h"

UDELEGATE()
DECLARE_DYNAMIC_DELEGATE(FDefaultCallbackSignature);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDefaultEventSignature);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FMovementInputEventSignature, float, InDeltaTime, float, InForwardValue, float, InRightValue);
