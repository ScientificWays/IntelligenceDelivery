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

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static void GetMappingActorsOfClass(const UObject* InWCO, TArray<class AMappingActor_Base*>& OutMappingActorArray, TSubclassOf<class AMappingActor_Base> InMappingActorClass, const bool bEnabledOnly);
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByTag(const UObject* InWCO, const TArray<class AMappingActor_Base*>& InMappingActorArray, const FName& InTag, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByDistance(const UObject* InWCO, const TArray<class AMappingActor_Base*>& InMappingActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing = false);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByVisibility(const UObject* InWCO, const TArray<class AMappingActor_Base*>& InMappingActorArray, const TArray<APawn*>& InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing = false);
//~ End Filter

//~ Begin Teleport
public:

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static void TeleportPawnsToDebugPointTeleportByLabel(const UObject* InWCO, const FName& InLabel, const TArray<APawn*>& InPawnArray);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static void TeleportPawnToPointActor(const UObject* InWCO, APawn* InPawn, class AMappingActor_Base* InMappingActor);
//~ End Teleport

//~ Begin Items
public:

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InItemName"))
	static void GetItemSpawnersInRadius(const UObject* InWCO, const FName& InItemName, const FVector& InLocation, float InRadius, TArray<AItemSpawner*>& OutItemSpawnerArray);

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InItemName"))
	static AItemSpawner* GetItemSpawnerFiltered(const UObject* InWCO, TSubclassOf<AItemSpawner> InFilterItemSpawnerClass, const bool bFindNearest, FItemSpawnerFilterData& InFilterData);
//~ End Items
};
