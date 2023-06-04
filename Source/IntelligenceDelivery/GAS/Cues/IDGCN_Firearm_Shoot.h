// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GameplayCueNotify_Static.h"

#include "IDGCN_Firearm_Shoot.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDGCN_Firearm_Shoot : public UGameplayCueNotify_Static
{
	GENERATED_BODY()

public:

	UIDGCN_Firearm_Shoot();

	void DoneAddingNativeTags();

//~ Begin Execute
protected:
	virtual bool OnExecute_Implementation(AActor* InTarget, const FGameplayCueParameters& InParameters) const override; // UGameplayCueNotify_Static
//~ End Execute
};
