// Scientific Ways

#include "Framework/IDLevelScriptActor.h"

AIDLevelScriptActor::AIDLevelScriptActor()
{

}

//~ Begin Phases
bool AIDLevelScriptActor::K2_CanEndPhase_Implementation(const FName& InPhase) const
{
	return true;
}
//~ End Phases
