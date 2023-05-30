// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Architect.h"

#include "ArchitectFunctionLibrary.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UArchitectFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
private:

	static void Initialize(class AArchitect* InArchitect, int32 InSeed);

	static void SetupSquareData(const FIntPoint& AreaMinMaxSizeX, const FIntPoint& AreaMinMaxSizeY);

	static void GenerateSquareRecursive(const FAreaTypeData* InAreaTypeData, const FIntPoint& InCoords, const int32 InResolveDirection);

	static void GenerateSafeZone(AAreaSquareBase* InAreaSquareActor, const bool bNextSafeZone);

	static void GenerateSquareFinale(const FAreaTypeData* InAreaTypeData, const FIntPoint& InCoords, const int32 InResolveDirection, int32 InDecrementCounter);

	static class AArchitect* Architect;

	static FRandomStream GenerationStream;

	friend class AArchitect;
};
