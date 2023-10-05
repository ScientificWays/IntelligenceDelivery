// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "PercentageInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType)
class UPercentageInterface : public UInterface
{
	GENERATED_BODY()

};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API IPercentageInterface
{
	GENERATED_BODY()

//~ Begin Percentage
public:

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetPercentageMin"))
	float K2_GetPercentageMin() const;

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetPercentageMax"))
	float K2_GetPercentageMax() const;

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "SetPercentageMin"))
	void K2_SetPercentageMin(float InValue);

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "SetPercentageMax"))
	void K2_SetPercentageMax(float InValue);

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "SkipForProcedural"))
	bool K2_SkipForProcedural() const;
//~ End Percentage
};
