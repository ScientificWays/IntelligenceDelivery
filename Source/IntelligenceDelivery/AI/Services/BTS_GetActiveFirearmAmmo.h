// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BTS_GetActiveFirearmAmmo.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UBTS_GetActiveFirearmAmmo : public UBTService
{
	GENERATED_BODY()

	UBTS_GetActiveFirearmAmmo();

//~ Begin Service
protected:
	virtual void TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime) override; // UBTAuxiliaryNode
//~ End Service

//~ Begin Settings
//~ End Settings

//~ Begin Output keys
	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutMagazineAmmoKey; // int32

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutMaxMagazineAmmoKey; // int32

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutReserveAmmoKey; // int32

	UPROPERTY(Category = "Output keys", EditAnywhere)
	FBlackboardKeySelector OutMaxReserveAmmoKey; // int32
//~ End Output keys

//~ Begin Debug
#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Debug", EditAnywhere)
	bool bDrawDebug;
#endif // WITH_EDITORONLY_DATA
//~ End Debug
};
