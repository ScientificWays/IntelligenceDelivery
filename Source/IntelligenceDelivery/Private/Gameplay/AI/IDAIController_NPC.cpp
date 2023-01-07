// Scientific Ways

#include "Gameplay/AI/IDAIController_NPC.h"

#include "Gameplay/Characters/NonPlayableCharacter.h"

AIDAIController_NPC::AIDAIController_NPC()
{
	bWantsPlayerState = false;

}

//~ Begin Info
const FTeamIdentity& AIDAIController_NPC::GetTeamIdentity() const // IControllerInterface
{
	return Super::GetTeamIdentity();
}
//~ End Info