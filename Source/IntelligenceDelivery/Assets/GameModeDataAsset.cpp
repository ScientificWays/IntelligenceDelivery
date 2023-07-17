// Scientific Ways

#include "Assets/GameModeDataAsset.h"

UGameModeDataAsset::UGameModeDataAsset()
{

}

//~ Begin Teams
const FLobbyTeamData& UGameModeDataAsset::GetLobbyTeamData(const FName& InTeamName) const
{
	for (const FLobbyTeamData& SampleTeamData : TeamDataArray)
	{
		if (SampleTeamData.TeamName == InTeamName)
		{
			return SampleTeamData;
		}
	}
	return FDefaultLobbyTeamData::None;
}
//~ End Teams
