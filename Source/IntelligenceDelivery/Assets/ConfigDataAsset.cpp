// Scientific Ways

#include "Assets/ConfigDataAsset.h"

UConfigDataAsset::UConfigDataAsset()
{

}

//~ Begin Info
bool UConfigDataAsset::CanSupportGameMode(const FString& InGameModeName) const
{
	for (const FString& SamplePrefix : SupportedGameModesPrefixSet)
	{
		if (InGameModeName.StartsWith(SamplePrefix))
		{
			return true;
		}
	}
	return false;
}
//~ End Info

//~ Begin Settings
bool UConfigDataAsset::HasValue(const FName& InKey) const
{
	return KeyValuesMap.Contains(InKey);
}

const FString& UConfigDataAsset::GetStringValue(const FName& InKey) const
{
	if (const FString* ValueStringPtr = KeyValuesMap.Find(InKey))
	{
		return *ValueStringPtr;
	}
	else
	{
		return FDefaultContainers::EmptyString;
	}
}

int32 UConfigDataAsset::GetIntValue(const FName& InKey) const
{
	return FCString::Atoi(*GetStringValue(InKey));
}

float UConfigDataAsset::GetFloatValue(const FName& InKey) const
{
	return FCString::Atof(*GetStringValue(InKey));
}

bool UConfigDataAsset::GetBoolValue(const FName& InKey) const
{
	return FCString::ToBool(*GetStringValue(InKey));
}

void UConfigDataAsset::OverrideTeamData(const FName& InTeamName, int32& OutUniqueSlotNum, int32& OutMaxHumanPlayers) const
{
	FName UniqueSlotNumKey = FName("UniqueSlotNum." + InTeamName.ToString());

	if (HasValue(UniqueSlotNumKey))
	{
		OutUniqueSlotNum = FMath::Max(0, GetIntValue(UniqueSlotNumKey));
	}
	FName MaxHumanPlayersKey = FName("MaxHumanPlayers." + InTeamName.ToString());

	if (HasValue(MaxHumanPlayersKey))
	{
		OutMaxHumanPlayers = FMath::Max(0, GetIntValue(MaxHumanPlayersKey));
	}
}
//~ End Settings
