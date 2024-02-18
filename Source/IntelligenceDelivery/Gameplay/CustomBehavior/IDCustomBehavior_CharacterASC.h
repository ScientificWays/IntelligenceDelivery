// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/CustomBehavior/IDCustomBehavior_BaseASC.h"

#include "IDCustomBehavior_CharacterASC.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDCustomBehavior_CharacterASC : public UIDCustomBehavior_BaseASC
{
	GENERATED_BODY()
	
public:

	UIDCustomBehavior_CharacterASC();
	
//~ Begin Melee
public:

	UFUNCTION(Category = "Melee", BlueprintCallable)
	bool IsGetMeleeSwingDamageImplemented() const { return bIsGetMeleeSwingDamageImplemented; }
	
	/**
	 *	Here you can adjust target character's melee swing damage before any effects applied.
	 *	Important! Default implementation multiplies base damage by 2.0 if Owner is riposting.
	 *	If you want to keep this behavior, add call to parent function.
	 *	@param	InTargetCharacterASC		Target character's ASC
	 *	@param	InMeleeAsset				Melee asset in question
	 *	@param	InHitResult					Swing in question's hit result
	 *	@return	Resulting melee damage
	 */
	UFUNCTION(Category = "Melee", BlueprintCallable, BlueprintImplementableEvent, meta = (DisplayName = "GetMeleeSwingDamage"))
	float BP_GetMeleeSwingDamage(const class UIDASC_Base* InTargetCharacterASC, const class UMeleeDataAsset* InMeleeAsset, const FHitResult& InHitResult) const;

private:
	bool bIsGetMeleeSwingDamageImplemented;
//~ End Melee
};
