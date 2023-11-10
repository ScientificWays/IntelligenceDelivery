// Scientific Ways

#include "Assets/GameModeDataAsset.h"

#include "Framework/Types_Teams.h"

#include "Misc/DataValidation.h"

#define LOCTEXT_NAMESPACE "GameModeDataAsset"

const FTeamDefinition FTeamDefinition::None = FTeamDefinition();
const TArray<FTeamDefinition> FTeamDefinition::EmptyArray = TArray<FTeamDefinition>();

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

		if (PropertyName == GET_MEMBER_NAME_CHECKED(UGameModeDataAsset, TeamDefinitionArray))
		{
			
		}
	}
}

EDataValidationResult UGameModeDataAsset::IsDataValid(FDataValidationContext& InContext) const // UObject
{
	EDataValidationResult Result = Super::IsDataValid(InContext);
	TArray<FName> TeamNameArray; // Small array is generally faster here than set?

	if (TeamDefinitionArray.IsEmpty())
	{
		InContext.AddError(FText(LOCTEXT("NoTeams", "TeamDefinitionArray is empty.")));
		Result = EDataValidationResult::Invalid;
	}
	for (int32 SampleIndex = 0; SampleIndex < TeamDefinitionArray.Num(); ++SampleIndex)
	{
		const FTeamDefinition& SampleDefinition = TeamDefinitionArray[SampleIndex];

		if (SampleDefinition.TeamName == NAME_None)
		{
			InContext.AddError(FText::Format(LOCTEXT("NoneTeam", "TeamName is not set for team at index {0}."), SampleIndex));
			Result = EDataValidationResult::Invalid;
		}
		if (TeamNameArray.Contains(SampleDefinition.TeamName))
		{
			InContext.AddError(FText::Format(LOCTEXT("DublicateTeamName", "TeamName dublicate ({0}) at index {1}."), FText::FromName(SampleDefinition.TeamName), SampleIndex));
			Result = EDataValidationResult::Invalid;
		}
		/*if (SampleDefinition.TeamName == FDefaultTeamNames::Spectators)
		{
			InContext.AddError(LOCTEXT("SpectatorsTeam", "Spectators team should not be defined!"));
			Result = EDataValidationResult::Invalid;
		}*/
		TeamNameArray.Add(SampleDefinition.TeamName);
	}
	return Result;
}
#endif
//~ End Editor

//~ Begin Teams
const FTeamDefinition& UGameModeDataAsset::GetTeamDefinition(const FName& InTeamName) const
{
	for (const FTeamDefinition& SampleDefinition : TeamDefinitionArray)
	{
		if (SampleDefinition.TeamName == InTeamName)
		{
			return SampleDefinition;
		}
	}
	return FTeamDefinition::None;
}
//~ End Teams

#undef LOCTEXT_NAMESPACE
