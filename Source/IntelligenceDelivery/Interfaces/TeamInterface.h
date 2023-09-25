// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Teams.h"

#include "GenericTeamAgentInterface.h"

#include "TeamInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta = (CannotImplementInterfaceInBlueprint))
class UTeamInterface : public UGenericTeamAgentInterface
{
	GENERATED_BODY()

public:

	UTeamInterface();

protected:
	static ETeamAttitude::Type TeamIntefaceAttiduteSolver(FGenericTeamId InA, FGenericTeamId InB);
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API ITeamInterface : public IGenericTeamAgentInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.

//~ Begin Team
public:
	static void RegisterTeamNameToID(const FName& InTeamName, FGenericTeamId InTeamID);
	static FGenericTeamId GetTeamID(const FName& FromTeamName);
	static const FName& GetTeamName(FGenericTeamId FromTeamID);
private:
	static TMap<FName, FGenericTeamId> TeamNameToIDMap;
public:
	virtual void SetGenericTeamId(const FGenericTeamId& TeamID) override {} // IGenericTeamAgentInterface
	virtual FGenericTeamId GetGenericTeamId() const override; // IGenericTeamAgentInterface
public:

	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual const FTeamIdentity& GetTeamIdentity() const = 0;

	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) = 0;

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (DisplayName = "GetTeamAttitudeTowards", KeyWords = "Same, Friendly, Enemy, Hostile, Neutral"))
	virtual ETeamAttitude::Type K2_GetTeamAttitudeTowards(const AActor* InOtherActor) const;

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "Enemy"))
	virtual bool IsHostile(const AActor* InOtherActor) const { return GetTeamAttitudeTowards(*InOtherActor) == ETeamAttitude::Hostile; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "NotEnemy, NotHostile"))
	virtual bool IsFriendly(const AActor* InOtherActor) const { return GetTeamAttitudeTowards(*InOtherActor) == ETeamAttitude::Friendly; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "None"))
	virtual bool IsNeutral(const AActor* InOtherActor) const { return GetTeamAttitudeTowards(*InOtherActor) == ETeamAttitude::Neutral; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "None"))
	virtual bool IsSpectator() const { return GetTeamIdentity().TeamName == FDefaultTeamNames::Spectators; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "Same"))
	virtual bool IsEqualTeam(const AActor* InOtherActor) const;
//~ End Team
};
