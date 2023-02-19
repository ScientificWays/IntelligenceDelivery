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
	static void GetLevelActorsOfClass(const UObject* InWorldContextObject, TArray<class AIDLevelActor*>& OutLevelActorArray, TSubclassOf<class AIDLevelActor> InLevelActorClass, const bool bEnabledOnly);
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AIDLevelActor*> FilterLevelActorsByTagSet(const UObject* InWorldContextObject, const TArray<class AIDLevelActor*>& InLevelActorArray, const TSet<FName>& InTagSet, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AIDLevelActor*> FilterLevelActorsByDistance(const UObject* InWorldContextObject, const TArray<class AIDLevelActor*>& InLevelActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AIDLevelActor*> FilterLevelActorsByVisibility(const UObject* InWorldContextObject, const TArray<class AIDLevelActor*>& InLevelActorArray, const TArray<APawn*> InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable)
	static void TeleportCharacterToPointActor(ACharacter* InCharacter, class AIDLevelActor* InIDLevelActor);
};
