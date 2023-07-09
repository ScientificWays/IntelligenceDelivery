// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Materials.h"

#include "FrameworkFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UFrameworkFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
		
//~ Begin Editor
public:
#if WITH_EDITOR
	static void CheckStaticMeshFullOverlap(UStaticMeshComponent* InStaticMeshComponent);
	static void TryFixStaticMeshDynamicMaterial(UStaticMeshComponent* InStaticMeshComponent);

	static void GetOriginOffsetFromStaticMesh(FVector& OutOffset, UStaticMeshComponent* InStaticMeshComponent);
	static void ApplyOriginOffsetToStaticMesh(const FVector& InOffset, UStaticMeshComponent* InStaticMeshComponent);
	static void GetOrInitMaterialDataFromStaticMesh(FGeometryMaterialData& OutData, UStaticMeshComponent* InStaticMeshComponent);
	static void ApplyMaterialDataToStaticMesh(const FGeometryMaterialData& InData, UStaticMeshComponent* InStaticMeshComponent);
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
public:

	UFUNCTION(Category = "Initialize", BlueprintCallable)
	static void Reset();
//~ End Initialize
	
//~ Begin Visibility
public:

	UFUNCTION(Category = "Arrays", BlueprintCallable, BlueprintPure)
	static bool IsComponentVisibleFor(UPrimitiveComponent* InComponent, AActor* ForActor);
//~ End Visibility

//~ Begin Random
public:
	
	UFUNCTION(Category = "Random", BlueprintCallable, BlueprintPure)
	static int32 GetRandomIntegerFromObject(UObject* InObject);
	
	UFUNCTION(Category = "Random", BlueprintCallable, BlueprintPure)
	static int32 GetRandomIntegerFromSeed(int32 InSeed);
//~ End Random

//~ Begin Arrays
public:

	UFUNCTION(Category = "Arrays", BlueprintCallable, BlueprintPure)
	static int32 GetRandomIndexFromWeightArray(const TArray<float>& InArray);
	
	UFUNCTION(Category = "Arrays", BlueprintCallable, BlueprintPure)
	static int32 GetRandomIndexFromWeightArrayFromStream(const TArray<float>& InArray, const FRandomStream& InRandomStream);

protected:
	static int32 GetRandomIndexFromWeightArray_Internal(const TArray<float>& InArray, float InRandomFraction);
public:
	
	UFUNCTION(Category = "Arrays", BlueprintCallable, BlueprintPure)
	static void GetUniqueRandomElementsFromArray(const TArray<FName>& InArray, int32 InNum, TArray<FName>& OutArray);

	UFUNCTION(Category = "Arrays", BlueprintCallable)
	static float RoundFloatBySortedFloatArray(const TArray<float>& InArray, float InValue, const bool bRoundUp = true);
//~ Begin Arrays

//~ Begin Mapping
public:

	UFUNCTION(Category = "Mapping", BlueprintCallable, meta = (WorldContext = "InWorldContextObject"))
	static void InitMappingActors(const UObject* InWorldContextObject);
//~ End Mapping

//~ Begin Input
public:

	UFUNCTION(Category = "Input", BlueprintCallable)
	static void ReloadInputConfig();

	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintPure, meta = (AutoCreateRefTerm = "InActionName"))
	static FInputActionKeyMapping InputChordToInputAction(const FName& InActionName, const FInputChord& InInputChord);

	UFUNCTION(Category = "Input", BlueprintCallable, BlueprintPure, meta = (AutoCreateRefTerm = "InActionName"))
	static FInputChord InputActionToInputChord(const FInputActionKeyMapping& InInputAction);

	UFUNCTION(Category = "Input", BlueprintCallable, meta = (AutoCreateRefTerm = "InActionName"))
	static void SetActionInputChord(const FName& InActionName, const FInputChord& InInputChord);
	
	UFUNCTION(Category = "Input", BlueprintCallable, meta = (AutoCreateRefTerm = "InAxisName"))
	static void SetAxisInputKey(const FName& InAxisName, FKey InKey, float InScale);
//~ End Input

//~ Begin Materials
public:

	UFUNCTION(Category = Materials, BlueprintCallable)
	static float GetMaterialScalarParameterValue(UMaterialInterface* InMaterialInterface, FName InParameterName, EMaterialParameterAssociation InParameterAssociation);
//~ End Materials

//~ Begin Cached
public:
	static class AMapSettings* MapSettingsActor;
	static TArray<class AMapPointSpawn*> SpawnActorArray;
	static TArray<class ASafeAreaVolume*> SafeAreaActorArray;
//~ End Cached
};
