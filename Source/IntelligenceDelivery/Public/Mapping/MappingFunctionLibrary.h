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
	static void GetMapActorsOfClass(const UObject* InWorldContextObject, TArray<class AIDLevelActor*>& OutMapActorArray, TSubclassOf<class AIDLevelActor> InMapActorClass, const bool bEnabledOnly);
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AIDLevelActor*> FilterMapActorsByTagSet(const UObject* InWorldContextObject, const TArray<class AIDLevelActor*>& InMapActorArray, const TSet<FName>& InTagSet, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AIDLevelActor*> FilterMapActorsByDistance(const UObject* InWorldContextObject, const TArray<class AIDLevelActor*>& InMapActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AIDLevelActor*> FilterMapActorsByVisibility(const UObject* InWorldContextObject, const TArray<class AIDLevelActor*>& InMapActorArray, const TArray<APawn*> InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable)
	static void TeleportCharacterToPointActor(ACharacter* InCharacter, class AIDLevelActor* InIDLevelActor);
};
