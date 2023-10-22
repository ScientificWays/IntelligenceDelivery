// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Architect.h"

#include "Procedural/GeneratedDetailActor.h"

#include "AreaSquareBase.generated.h"

#define TileFraction_Rand				GenerationStream.RandRange(1, TileFraction - 1)

#define Bool_RandomStream				((bool)GenerationStream.RandRange(0, 1))

#define WALL_WIDTH						SEGMENT_BASE_SIZE
#define WALL_HEIGHT						1000.0f
#define WALL_SCALE						10.0f
#define WALL_SCALED_WIDTH				(WALL_WIDTH * WALL_SCALE)

/**
* 
*/
UCLASS()
class INTELLIGENCEDELIVERY_API AAreaSquareBase : public AActor
{
	GENERATED_BODY()

protected:

	static FIntPoint PlaceholderCoords;

public:	

	AAreaSquareBase();

//~ Begin AActor Interface
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // UObject
//~ End AActor Interface

	UFUNCTION(BlueprintCallable)
	float GetSquareSize() const
	{
		return SquareSize;
	}

	UFUNCTION(BlueprintCallable)
	virtual FBox GetSquareBounds() const;

	UFUNCTION(BlueprintCallable)
	virtual FTransform GetBestSafeZoneTransform() const { return FTransform(); };

	UFUNCTION(BlueprintCallable)
	virtual FVector GetNavigableCenter() const;

	UFUNCTION(BlueprintCallable)
	virtual void Initialize(const FSquareInfo& InSquareInfo);

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	UBoxComponent* AreaBoundsTrigger;

protected:

	UFUNCTION()
	virtual void ServerGenerateSquareInfoSpecial() { check(HasAuthority()); };

	UFUNCTION()
	virtual void SetSafeZonePlacementDirection() { SquareInfo.SafeZonePlacementDirection = INDEX_NONE; };

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	UDataTable* ConnectionDataTable;

	// Detail data table rows
	TArray<FConnectionData*> ConnectionDataArray;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float SquareSize;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	int32 TileFraction;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	UDataTable* DetailActorDataTable;

	void GenerateSafeZoneData();

	AGeneratedDetailActor* SpawnActorFromDataTable(const FName& InActorType, const FTransform& InLocalTransform);

	// Not only GeneratedDetail actors but also splines, etc
	UPROPERTY()
	TArray<AActor*> DetailActorArray;

	int32 InitializeCounter; //Debug variable

	bool bSquareInfoReplicated;

	bool bSquareInfoSpecialReplicated;

	UPROPERTY(ReplicatedUsing = OnRep_SquareInfo, BlueprintReadOnly)
	FSquareInfo SquareInfo;

	UFUNCTION()
	void OnAreaBoundsOverlap(UPrimitiveComponent* InOverlappedComponent, AActor* InOtherActor, UPrimitiveComponent* InOtherComp, int32 InOtherBodyIndex, bool bFromSweep, const FHitResult& InSweepResult);

	UPROPERTY()
	bool bAreaBoundsTriggerOverlapped;

	UFUNCTION()
	virtual void OnRep_SquareInfo();

	UFUNCTION()
	virtual void OnRep_SquareInfoSpecial();

	FRandomStream GenerationStream;

	friend class UArchitectFunctionLibrary;
};
