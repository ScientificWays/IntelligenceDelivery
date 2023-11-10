// Scientific Ways

#include "Framework/IDSaveGame_Base.h"

#include "Framework/IDPlayerState.h"
#include "Framework/IDGameState_Base.h"

UIDSaveGame_Base::UIDSaveGame_Base()
{

}

//~ Begin Preferences
bool UIDSaveGame_Base::TryGetPlayerTeamPreferencesData(const FUniqueNetIdRepl& InUniqueNetId, FPlayerTeamPreferences& OutPreferences) const
{
	for (const FPlayerTeamPreferences& SamplePreferences : PlayerTeamPreferencesArray)
	{
		if (SamplePreferences.UniqueNetId == InUniqueNetId)
		{
			OutPreferences = SamplePreferences;
			return true;
		}
	}
	OutPreferences = FPlayerTeamPreferences();
	return false;
}

void UIDSaveGame_Base::UpdatePlayerTeamPreferencesData(AIDPlayerState* InPlayerState)
{
	if (InPlayerState && !InPlayerState->IsABot())
	{
		const FTeamIdentity& TeamIdentity = InPlayerState->GetTeamIdentity();
		TSubclassOf<APlayerCharacter> UniqueSlotPlayerCharacterClass = nullptr;

		if (TeamIdentity.UniqueSlotIndex != INDEX_NONE)
		{
			AIDGameState_Base* IDGameState_Base = InPlayerState->GetWorld()->GetGameState<AIDGameState_Base>();
			check(IDGameState_Base);
			UniqueSlotPlayerCharacterClass = IDGameState_Base->GetTeamUniqueSlot(TeamIdentity).PlayerCharacterClass;
		}
		PlayerTeamPreferencesArray.AddUnique(
			{
				InPlayerState->GetUniqueId(),
				InPlayerState->GetTeamName(),
				UniqueSlotPlayerCharacterClass
			}
		);
	}
}
//~ End Preferences
