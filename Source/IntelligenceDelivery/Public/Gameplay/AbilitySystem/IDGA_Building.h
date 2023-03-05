// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/AbilitySystem/IDGA_Base.h"

#include "IDGA_Building.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDGA_Building : public UIDGA_Base
{
	GENERATED_BODY()

public:

	UIDGA_Building();
	
//~ Begin UGameplayAbility Interface
protected:
	void SetCurrentActorInfo(const FGameplayAbilitySpecHandle InHandle, const FGameplayAbilityActorInfo* InActorInfo) const override;
//~ End UGameplayAbility Interface

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TObjectPtr<class UIDASC_Building> OwnerBuildingASC; // SetCurrentActorInfo() is const for some reason so we use mutable

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	mutable TObjectPtr<class AIDBuilding> OwnerBuilding; // SetCurrentActorInfo() is const for some reason so we use mutable
//~ End Cached
};
