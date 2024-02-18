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

	static void GetOriginOffsetFromStaticMesh(FVector& OutOffset, const FBox& InUnscaledBoudingBox, UStaticMeshComponent* InStaticMeshComponent);
	static void ApplyOriginOffsetToStaticMesh(const FVector& InOffset, const FBox& InUnscaledBoudingBox, UStaticMeshComponent* InStaticMeshComponent);
	static void GetOrInitMaterialDataFromStaticMesh(FGeometryMaterialData& OutData, UStaticMeshComponent* InStaticMeshComponent);
	static void ApplyMaterialDataToStaticMesh(const FGeometryMaterialData& InData, UStaticMeshComponent* InStaticMeshComponent);
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Classes
public:

	UFUNCTION(Category = "Classes", BlueprintCallable, BlueprintPure, meta = (KeyWords = "IsAExactly, SameClass"))
	static bool IsEqualClass(UClass* InA, UClass* InB);

	UFUNCTION(Category = "Classes", BlueprintCallable, BlueprintPure, meta = (KeyWords = "IsEqualClass, IsAExactly, SameClass"))
	static bool IsNotEqualClass(UClass* InA, UClass* InB);

	UFUNCTION(Category = "Classes", BlueprintCallable, BlueprintPure, meta = (DeterminesOutputType = "InClass", KeyWords = "GetCDO, GetObject"))
	static const UObject* GetClassDefaultObject(TSubclassOf<UObject> InClass);
//~ End Classes

//~ Begin Visibility
public:

	UFUNCTION(Category = "Visibility", BlueprintCallable, BlueprintPure)
	static bool IsComponentRenderedFor(UPrimitiveComponent* InComponent, AActor* ForActor);

	UFUNCTION(Category = "Visibility", BlueprintCallable)
	static void TryUpdateActorHiddenInGameSource(AActor* InActor, const FName& InSource, const bool bAddSource);
//~ End Visibility

//~ Begin MainMenu
	
	UFUNCTION(Category = "MainMenu", BlueprintCallable, BlueprintPure, meta = (WorldContext = "InWCO"))
	static bool IsInMainMenu(const UObject* InWCO);
//~ End MainMenu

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

	UFUNCTION(Category = "Arrays", BlueprintCallable, meta = (DeterminesOutputType = "InCastClass", KeyWords = "CastArray"))
	static TArray<UObject*> CastObjectArray(TSubclassOf<UObject> InCastClass, const TArray<UObject*>& InArray);

	UFUNCTION(Category = "Arrays", BlueprintCallable, BlueprintPure, meta = (DisplayName = "GetPathLengthFromActorArray"))
	static float BP_GetPathLengthFromActorArray(const TArray<AActor*>& InSortedActorArray, const bool bInSquared = false, const bool bInVertical = false);

	template<class T>
	static float GetPathLengthFromActorArray(const TArray<T*>& InSortedActorArray, const bool bInSquared = false, const bool bInVertical = false)
	{
		float OutLength = 0.0f;

		for (int32 SampleIndex = 0; SampleIndex < InSortedActorArray.Num() - 1; ++SampleIndex)
		{
			const AActor* CurrentActor = InSortedActorArray[SampleIndex];
			const AActor* NextActor = InSortedActorArray[SampleIndex + 1];

			if (CurrentActor && NextActor)
			{
				FVector LocationDelta = NextActor->GetActorLocation() - CurrentActor->GetActorLocation();

				if (bInSquared && bInVertical)
				{
					OutLength += LocationDelta.SizeSquared2D();
				}
				else if (bInSquared)
				{
					OutLength += LocationDelta.SizeSquared();
				}
				else if (bInVertical)
				{
					OutLength += LocationDelta.Size2D();
				}
				else
				{
					OutLength += LocationDelta.Size();
				}
			}
		}
		return OutLength;
	}
//~ End Arrays

//~ Begin Maps
public:
	template<typename K, typename V1, typename V2>
	static void SyncKeysInMaps(const TMap<K, V1>& InReferenceMap, TMap<K, V2>& InOutTargetMap)
	{
		for (const TPair<K, V1>& ReferncePair : InReferenceMap)
		{
			if (!InOutTargetMap.Find(ReferncePair.Key))
			{
				InOutTargetMap.Add(ReferncePair.Key);
			}
		}
		TMap<K, V2> TargetMapCopy = InOutTargetMap;

		for (const TPair<K, V2>& TargetPair : TargetMapCopy)
		{
			if (!InReferenceMap.Find(TargetPair.Key))
			{
				InOutTargetMap.Remove(TargetPair.Key);
			}
		}
	}
//~ End Maps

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
};
