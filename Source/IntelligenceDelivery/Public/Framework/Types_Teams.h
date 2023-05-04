// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Teams.generated.h"

namespace FDefaultTeams
{
	const FName None = FName(TEXT("None"));
	const FName Agent = FName(TEXT("Agent"));
	const FName Interceptor = FName(TEXT("Interceptor"));
	const FName Spectator = FName(TEXT("Spectator"));
}

USTRUCT(BlueprintType)
struct FTeamIdentity
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FName TeamName;

	UPROPERTY(BlueprintReadWrite)
	int32 UniqueSlotIndex;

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

	const FTeamIdentity Spectator = FTeamIdentity(FDefaultTeams::Spectator, INDEX_NONE);
}
