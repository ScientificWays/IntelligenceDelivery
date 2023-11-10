// Scientific Ways

#include "Framework/Types_Teams.h"

const FTeamIdentity FTeamIdentity::None = FTeamIdentity(NAME_None, INDEX_NONE);
const FTeamIdentity FTeamIdentity::Spectators = FTeamIdentity(FDefaultTeamNames::Spectators, INDEX_NONE);

const FUniqueSlot FUniqueSlot::Invalid = FUniqueSlot();

const FTeamData FTeamData::None = FTeamData();
FTeamData FTeamData::NoneEditable = FTeamData();

const FTeamUniqueSlotClassOverrideData FTeamUniqueSlotClassOverrideData::None = FTeamUniqueSlotClassOverrideData();
