// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "BehaviorTree/Decorators/BTDecorator_DoesPathExist.h"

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

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO", DeterminesOutputType = "InMappingActorClass", KeyWords = "GetAllMappingActorsOffClass"))
	static TArray<class AMappingActor_Base*> GetMappingActorsOfClass(const UObject* InWCO, TSubclassOf<class AMappingActor_Base> InMappingActorClass, const bool bEnabledOnly);

	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = "InMappingActorArray"))
	static TArray<class AMappingActor_Base*> FilterMappingActorsByEnabledState(const TArray<class AMappingActor_Base*>& InMappingActorArray, const bool bInEnabled, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);

	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = "InMappingActorArray"))
	static TArray<class AMapPointSpawn*> FilterSpawnPointsByTeam(const TArray<class AMapPointSpawn*>& InSpawnPointArray, const TSet<FName>& InTeamSet, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidSpawnPoint = false);

	UFUNCTION(BlueprintCallable, meta = (AutoCreateRefTerm = "InTag", DeterminesOutputType = "InActorArray"))
	static TArray<AActor*> FilterActorsByTag(const TArray<AActor*>& InActorArray, const FName& InTag, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);

	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = "InActorArray"))
	static TArray<AActor*> FilterActorsByDistance(const TArray<AActor*>& InActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);

	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = "InActorArray"))
	static TArray<AActor*> FilterActorsByVisibility(const TArray<AActor*>& InActorArray, const TArray<APawn*>& InVisibilityFilterPawnArray, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);

	/**
	 *	Filters actors by percentage from IPercentageInterface.
	 *	If actor does not implement IPercentageInterface, it will be discarded!
	 *	@param	InActorArray					actors to filter
	 *	@param	InPercetageMin					lower bound to pass filter
	 *	@param	InPercetageMax					upper bound to pass filter
	 *	@param	bInReturnAllInsteadOfNothing	if no actors left after filtering, return initial array
	 *	@param	bInReturnFirstValidActor		when an actor passes filter, stop checking others and return single element array
	 *	@return	Array after filtering
	 */
	UFUNCTION(Category = "Percentage", BlueprintCallable, meta = (DeterminesOutputType = "InActorArray"))
	static TArray<AActor*> FilterActorsByPercentage(const TArray<AActor*>& InActorArray, const float InPercetageMin = 0.0f, const float InPercetageMax = 100.0f, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);

	/**
	 *	Filters actors by percentage from IPercentageInterface.
	 *	If actor does not implement IPercentageInterface, it will be discarded!
	 *	@param	InActorArray					actors to filter
	 *	@param	InPercetageMin					lower bound to pass filter
	 *	@param	InPercetageMax					upper bound to pass filter
	 *	@param	bInReturnAllInsteadOfNothing	if no actors left after filtering, return initial array
	 *	@param	bInReturnFirstValidActor		when an actor passes filter, stop checking others and return single element array
	 *	@return	Array after filtering
	 */
	UFUNCTION(Category = "Percentage", BlueprintCallable, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InBoxHalfSize, InRelativeOffset", DeterminesOutputType = "InActorArray", AdvancedDisplay = "InDrawDebugType, InDrawDebugTime"))
	static TArray<AActor*> FilterActorsByBoxOcclusion(const UObject* InWCO, const TArray<AActor*>& InActorArray, const FVector& InBoxHalfSize, const FVector& InRelativeOffset, const float InHeight, ETraceTypeQuery InTraceChannel, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false, EDrawDebugTrace::Type InDrawDebugType = EDrawDebugTrace::None, float InDrawDebugTime = 5.0f);

	/**
	 *	Filters actors by checking if path from location to them exists (controller's agent properties are used).
	 *	@param	InActorArray					actors to filter
	 *	@param	ForController					controller interested in path with its specific agent properties
	 *	@param	FromLocation					location to check path to actors
	 *	@param	InPathQueryType					query type to use, from fastest to slowest
	 *	@param	InFilterClass					specific navigation query filter to use
	 *	@param	bInReturnAllInsteadOfNothing	if no actors left after filtering, return initial array
	 *	@param	bInReturnFirstValidActor		when an actor passes filter, stop checking others and return single element array
	 *	@return	Array after filtering
	 */
	UFUNCTION(Category = "Percentage", BlueprintCallable, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "FromLocation", DeterminesOutputType = "InActorArray", KeyWords = "FilterActorsByNavigationPathExistance, CanNavigate", AdvancedDisplay = "InPathQueryType, InFilterClass"))
	static TArray<AActor*> FilterActorsByPathExistance(const UObject* InWCO, const TArray<AActor*>& InActorArray, const AAIController* ForController, const FVector& FromLocation, TEnumAsByte<EPathExistanceQueryType::Type> InPathQueryType = EPathExistanceQueryType::HierarchicalQuery, TSubclassOf<UNavigationQueryFilter> InFilterClass = nullptr, const bool bInReturnAllInsteadOfNothing = false, const bool bInReturnFirstValidActor = false);
//~ End Filter

//~ Begin Teleport
public:

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static void TeleportPawnsToDebugPointTeleportByLabel(const UObject* InWCO, const FName& InLabel, const TArray<APawn*>& InPawnArray);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "InWCO"))
	static void TeleportPawnToPointActor(const UObject* InWCO, APawn* InPawn, AActor* InActor);
//~ End Teleport

//~ Begin Items
public:

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InItemName"))
	static void GetItemSpawnersInRadius(const UObject* InWCO, const FName& InItemName, const FVector& InLocation, float InRadius, TArray<AItemSpawner*>& OutItemSpawnerArray);

	UFUNCTION(Category = "Items", BlueprintCallable, BlueprintAuthorityOnly, meta = (WorldContext = "InWCO", AutoCreateRefTerm = "InItemName"))
	static AItemSpawner* GetItemSpawnerFiltered(const UObject* InWCO, TSubclassOf<AItemSpawner> InFilterItemSpawnerClass, const bool bInFindNearest, FItemSpawnerFilterData& InFilterData);
//~ End Items
};
