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
	static ETeamAttitude::Type GetAttitude(const FName& InTeamA, const FName& InTeamB);
	static void RegisterTeamName(const FName& InTeamName);
	static void UnRegisterTeamName(const FName& InTeamName);
	static FGenericTeamId GetTeamId(const FName& FromTeamName);
	static const FName& GetTeamName(FGenericTeamId FromTeamId);
private:
	static TMap<FName, FGenericTeamId> TeamNameToIdMap;
public:
	virtual FGenericTeamId GetGenericTeamId() const override; // IGenericTeamAgentInterface
	virtual void SetGenericTeamId(const FGenericTeamId& TeamId) override; // IGenericTeamAgentInterface
public:

	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual const FTeamIdentity& GetTeamIdentity() const = 0;

	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual void SetTeamIdentity(const FTeamIdentity& InTeamIdentity) = 0;

	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual const FName& GetTeamName() const { return GetTeamIdentity().TeamName; }

	UFUNCTION(Category = "Team", BlueprintCallable)
	virtual int32 GetTeamUniqueSlotIndex() const { return GetTeamIdentity().UniqueSlotIndex; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (DisplayName = "GetTeamAttitudeTowards", KeyWords = "Same, Friendly, Enemy, Hostile, Neutral"))
	virtual ETeamAttitude::Type BP_GetTeamAttitudeTowards(TScriptInterface<ITeamInterface> InOther) const;

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "IsEnemyTeam"))
	virtual bool IsHostile(TScriptInterface<ITeamInterface> InOther) const { return BP_GetTeamAttitudeTowards(InOther) == ETeamAttitude::Hostile; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "IsNotEnemyTeam, IsNotHostileTeam"))
	virtual bool IsFriendly(TScriptInterface<ITeamInterface> InOther) const { return BP_GetTeamAttitudeTowards(InOther) == ETeamAttitude::Friendly; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "IsNoneTeam"))
	virtual bool IsNeutral(TScriptInterface<ITeamInterface> InOther) const { return BP_GetTeamAttitudeTowards(InOther) == ETeamAttitude::Neutral; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "IsNoneTeam"))
	virtual bool IsSpectator() const { return GetTeamName() == FDefaultTeamNames::Spectators; }

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (KeyWords = "IsSameTeam"))
	virtual bool IsEqualTeam(TScriptInterface<ITeamInterface> InOther) const;
//~ End Team
};
