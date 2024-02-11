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
	float BP_GetPercentageMin() const;

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "GetPercentageMax"))
	float BP_GetPercentageMax() const;

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "SetPercentageMin"))
	void BP_SetPercentageMin(float InValue);

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "SetPercentageMax"))
	void BP_SetPercentageMax(float InValue);

	UFUNCTION(Category = "Percentage", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "SkipForProcedural"))
	bool BP_SkipForProcedural() const;
//~ End Percentage
};
