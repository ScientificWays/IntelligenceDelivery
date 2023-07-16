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
	
//~ Begin Filter
public:

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static void GetMappingActorsOfClass(const UObject* InWorldContextObject, TArray<class AMappingActor_Base*>& OutMappingActorArray, TSubclassOf<class AMappingActor_Base> InMappingActorClass, const bool bEnabledOnly);
	
	//UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	//static TArray<class AMappingActor_Base*> FilterMappingActorsByTagSet(const UObject* InWorldContextObject, const TArray<class AMappingActor_Base*>& InMappingActorArray, const TSet<FName>& InTagSet, const bool bReturnAllInsteadOfNothing = false);
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByTag(const UObject* InWorldContextObject, const TArray<class AMappingActor_Base*>& InMappingActorArray, const FName& InTag, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByDistance(const UObject* InWorldContextObject, const TArray<class AMappingActor_Base*>& InMappingActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByVisibility(const UObject* InWorldContextObject, const TArray<class AMappingActor_Base*>& InMappingActorArray, const TArray<APawn*> InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing = false);
//~ End Filter

//~ Begin Teleport
public:

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static void TeleportPawnsToDebugPointTeleportByLabel(const UObject* InWorldContextObject, const FName& InLabel, const TArray<APawn*>& InPawnArray);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static void TeleportPawnToPointActor(const UObject* InWorldContextObject, APawn* InPawn, class AMappingActor_Base* InMappingActor);
//~ End Teleport
};
