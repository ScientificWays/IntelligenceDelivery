// Scientific Ways

#include "Assets/GameModeDataAsset.h"

#include "Framework/Types_Teams.h"

#include "Misc/DataValidation.h"

#define LOCTEXT_NAMESPACE "GameModeDataAsset"

UGameModeDataAsset::UGameModeDataAsset()
{

}

//~ Begin Editor
#if WITH_EDITOR
void UGameModeDataAsset::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UGameModeDataAsset, TeamDataArray))
		{
			
		}
	}
}

EDataValidationResult UGameModeDataAsset::IsDataValid(FDataValidationContext& InContext) const // UObject
{
	EDataValidationResult Result = Super::IsDataValid(InContext);

	TSet<FName> TeamNameSet;

	for (int32 SampleIndex = 0; SampleIndex < TeamDataArray.Num(); ++SampleIndex)
	{
		const FLobbyTeamData& SampleTeamData = TeamDataArray[SampleIndex];

		if (SampleTeamData.TeamName == NAME_None)
		{
			InContext.AddError(FText::Format(LOCTEXT("NoneTeam", "TeamName is not set for team at index {0}."), SampleIndex));
			Result = EDataValidationResult::Invalid;
		}
		if (TeamNameSet.Contains(SampleTeamData.TeamName))
		{
			InContext.AddError(FText::Format(LOCTEXT("DublicateTeamName", "TeamName dublicate ({0}) at index {1}."), FText::FromName(SampleTeamData.TeamName), SampleIndex));
			Result = EDataValidationResult::Invalid;
		}
		/*if (SampleTeamData.TeamName == FDefaultTeamNames::Spectators)
		{
			InContext.AddError(LOCTEXT("SpectatorsTeam", "Spectators team should not be defined!"));
			Result = EDataValidationResult::Invalid;
		}*/
		TeamNameSet.Add(SampleTeamData.TeamName);
	}
	return Result;
}
#endif
//~ End Editor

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
	return FLobbyTeamData::None;
}
//~ End Teams

#undef LOCTEXT_NAMESPACE
