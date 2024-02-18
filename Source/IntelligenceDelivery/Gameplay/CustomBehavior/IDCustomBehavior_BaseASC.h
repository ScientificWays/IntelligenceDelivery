// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/CustomBehavior/IDCustomBehavior_Base.h"

#include "IDCustomBehavior_BaseASC.generated.h"

/**
 * 
 */
UCLASS(Abstract, Blueprintable)
class INTELLIGENCEDELIVERY_API UIDCustomBehavior_BaseASC : public UIDCustomBehavior_Base
{
	GENERATED_BODY()
	
public:

	UIDCustomBehavior_BaseASC();
	
//~ Begin Common
public:

	UFUNCTION(Category = "Common", BlueprintCallable)
	bool IsGetRelevantWeaponAssetImplemented() const { return bIsGetRelevantWeaponAssetImplemented; }

	UFUNCTION(Category = "Common", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetRelevantWeaponAsset"))
	const UFirearmDataAsset* BP_GetRelevantWeaponAsset(const class UIDASC_Base* InTargetASC) const;

private:
	bool bIsGetRelevantWeaponAssetImplemented;
//~ End Common

//~ Begin Firearm
public:

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	bool IsGetFirearmAmmoImplemented() const { return bIsGetFirearmAmmoImplemented; }

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	bool IsGetFirearmMaxAmmoImplemented() const { return bIsGetFirearmMaxAmmoImplemented; }

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	bool IsGetFirearmSpreadImplemented() const { return bIsGetFirearmSpreadImplemented; }

	UFUNCTION(Category = "Firearm", BlueprintCallable)
	bool IsAddFirearmAmmoImplemented() const { return bIsAddFirearmAmmoImplemented; }

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetFirearmAmmo"))
	int32 BP_GetFirearmAmmo(const class UIDASC_Base* InTargetASC) const;

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetFirearmMaxAmmo"))
	int32 BP_GetFirearmMaxAmmo(const class UIDASC_Base* InTargetASC) const;

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetFirearmSpread"))
	float BP_GetFirearmSpread(const class UIDASC_Base* InTargetASC, const bool bInWithLastTimeShootAdditive) const;

	UFUNCTION(Category = "Firearm", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "AddFirearmAmmo", KeyWords = "SetFirearmAmmo"))
	void BP_AddFirearmAmmo(class UIDASC_Base* InTargetASC, int32 InAmmo, const bool bInOverride = false);

private:
	bool bIsGetFirearmAmmoImplemented;
	bool bIsGetFirearmMaxAmmoImplemented;
	bool bIsGetFirearmSpreadImplemented;
	bool bIsAddFirearmAmmoImplemented;
//~ End Firearm

//~ Begin Damage
public:

	UFUNCTION(Category = "Damage", BlueprintCallable)
	bool IsAdjustIncomingDamageImplemented() const { return bIsAdjustIncomingDamageImplemented; }

	/**
	 *	Here you can adjust target's incoming damage before any effects applied.
	 *	@param	InTargetASC					Target's ASC
	 *	@param	InDamage					Incoming damage
	 *	@param	InData						Various damage data
	 *	@param	bOutApplyBoneDamageMul		True to apply bone damage multiplier after
	 *	@param	bOutApplyTeamDamageMul		True to apply team damage multiplier after
	 *	@return	Adjusted damage
	 */
	UFUNCTION(Category = "Damage", BlueprintImplementableEvent, meta = (DisplayName = "AdjustIncomingDamage", KeyWords = "AdjustDamage, AdjustTakenDamage"))
	float BP_AdjustIncomingDamage(const class UIDASC_Base* InTargetASC, float InDamage, const struct FReceiveDamageData& InData, bool& bOutApplyBoneDamageMul, bool& bOutApplyTeamDamageMul) const;

private:
	bool bIsAdjustIncomingDamageImplemented;
//~ End Damage

//~ Begin Shove
public:

	UFUNCTION(Category = "Shove", BlueprintCallable)
	bool IsAdjustIncomingStumbleDurationImplemented() const { return bIsAdjustIncomingStumbleDurationImplemented; }

	/**
	 *	Here you can adjust target's incoming shove stumble duration before any effects applied.
	 *	@param	InTargetASC					Target's ASC
	 *	@param	InDuration					Incoming stumble duration
	 *	@param	InData						Various shove data
	 *	@return	Adjusted stumble duration
	 */
	UFUNCTION(Category = "Shove", BlueprintImplementableEvent, meta = (DisplayName = "AdjustIncomingStumbleDuration", KeyWords = "AdjustStumbleDuration, AdjustTakenStumbleDuration"))
	float BP_AdjustIncomingStumbleDuration(const class UIDASC_Base* InTargetASC, float InDuration, const struct FReceiveShoveData& InData) const;

private:
	bool bIsAdjustIncomingStumbleDurationImplemented;
//~ End Shove
};
