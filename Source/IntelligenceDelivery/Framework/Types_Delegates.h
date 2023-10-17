// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Delegates.generated.h"

UDELEGATE()
DECLARE_DYNAMIC_DELEGATE(FDefaultCallbackSignature);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDefaultEventSignature);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FMovementInputEventSignature, float, InDeltaSeconds, float, InForwardValue, float, InRightValue);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerStateSignature, class AIDPlayerState*, InPlayerState);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerControllerSignature, class AIDPlayerController*, InPlayerController);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCharacterSignature, class AIDCharacter_Base*, InCharacter);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAbilityBaseSignature, class UIDGA_Base*, InAbility);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTeamInterfaceSignature, TScriptInterface<class ITeamInterface>, InTeamInterface);

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTrySignature, bool, bSuccess);
