// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Teams.generated.h"

namespace FDefaultTeams
{
	const FName None = FName(TEXT("None"));
	const FName Neutrals = FName(TEXT("Neutrals"));
	const FName Agents = FName(TEXT("Agents"));
	const FName Interceptors = FName(TEXT("Interceptors"));
	const FName Spectators = FName(TEXT("Spectators"));
}

USTRUCT(BlueprintType)
struct FTeamIdentity
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FName TeamName = NAME_None;

	UPROPERTY(BlueprintReadWrite)
	int32 UniqueSlotIndex = INDEX_NONE;

	FTeamIdentity(const FName& InTeamName = FName(), int32 InUniqueSlotIndex = INDEX_NONE) : TeamName(InTeamName), UniqueSlotIndex(InUniqueSlotIndex) {}

	bool operator==(const FTeamIdentity& InTeamIdentity) const
	{
		return TeamName == InTeamIdentity.TeamName && UniqueSlotIndex == InTeamIdentity.UniqueSlotIndex;
	}

	bool operator!=(const FTeamIdentity& InTeamIdentity) const
	{
		return !operator==(InTeamIdentity);
	}
};

namespace FDefaultTeamIdentity
{
	const FTeamIdentity None = FTeamIdentity(FDefaultTeams::None, INDEX_NONE);
	const FTeamIdentity Spectators = FTeamIdentity(FDefaultTeams::Spectators, INDEX_NONE);
}
