// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Architect.h"

#include "Architect.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable, Transient)
class INTELLIGENCEDELIVERY_API AArchitect : public AInfo
{
	GENERATED_BODY()

public:

	AArchitect();

	UFUNCTION(BlueprintCallable)
	const FSquareMapInfo& GetSquareMapInfo() const
	{
		return SquareMapInfo;
	}

	UFUNCTION(BlueprintCallable)
	const TArray<FSquareInfo>& GetSquareInfoArray() const
	{
		return SquareInfoArray;
	}

	UFUNCTION()
	void GenerateArea(const FName& InAreaType, const int32 InSeed);

	UFUNCTION()
	FName GetSafeZoneType(const bool bForNextSafeZone) const;

	UFUNCTION()
	void DestroyArea();

	UPROPERTY(BlueprintReadOnly)
	ASafeZoneActor* CurrentSafeZoneActor;

	UPROPERTY(BlueprintReadOnly)
	ASafeZoneActor* NextSafeZoneActor;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UDataTable> SafeZoneTypeDataTable;

protected:

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UDataTable> AreaTypeDataTable;

	UPROPERTY()
	FSquareMapInfo SquareMapInfo;

	UPROPERTY()
	TArray<FSquareInfo> SquareInfoArray;

	friend class UArchitectFunctionLibrary;
};
