// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "MappingFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UMappingFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static void GetMappingActorsOfClass(const UObject* InWorldContextObject, TArray<class AMappingActor_Base*>& OutMappingActorArray, TSubclassOf<class AMappingActor_Base> InMappingActorClass, const bool bEnabledOnly);
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByTagSet(const UObject* InWorldContextObject, const TArray<class AMappingActor_Base*>& InMappingActorArray, const TSet<FName>& InTagSet, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByDistance(const UObject* InWorldContextObject, const TArray<class AMappingActor_Base*>& InMappingActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByVisibility(const UObject* InWorldContextObject, const TArray<class AMappingActor_Base*>& InMappingActorArray, const TArray<APawn*> InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable)
	static void TeleportCharacterToPointActor(ACharacter* InCharacter, class AMappingActor_Base* InMappingActor);
};
