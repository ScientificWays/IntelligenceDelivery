// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "Interfaces/CenterActorInterface.h"

#include "Framework/Analyst.h"

#include "SquadHint_Defence.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ASquadHint_Defence : public AMappingActor_Base, public ICenterActorInterface
{
	GENERATED_BODY()
	
public:	

	ASquadHint_Defence();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
//~ End Initialize
	
//~ Begin Tick
protected:
	virtual void Tick(float InDeltaSeconds) override; // AActor
//~ End Tick

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	class AAnalyst* Analyst;
//~ End Cached

//~ Begin Properties
public:

	UFUNCTION(Category = "Properties", BlueprintCallable)
	int32 GetMaxSurroundingPawnsNum() const override { return MaxDefenderPawnsNum; } // ICenterActorInterface

	UFUNCTION(Category = "Properties", BlueprintCallable)
	float GetDesiredRadius() const override { return DefenceDesiredRadius; } // ICenterActorInterface

	UFUNCTION(Category = "Properties", BlueprintCallable)
	float GetRequiredRadius() const override { return DefenceRequiredRadius; } // ICenterActorInterface

protected:
	
	UPROPERTY(Category = "Properties", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float PercentageMin;
	
	UPROPERTY(Category = "Properties", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float PercentageMax;
	
	UPROPERTY(Category = "Properties", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float DefenceDesiredRadius;
	
	UPROPERTY(Category = "Properties", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
	float DefenceRequiredRadius;

	// Recommended: (DefenceDesiredRadius / 130.0) or less
	UPROPERTY(Category = "Properties", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0"))
	int32 MaxDefenderPawnsNum;
//~ End Properties

//~ Start State
public:

	UFUNCTION(Category = "State", BlueprintCallable)
	bool IsValid() const override; // ICenterActorInterface

	UFUNCTION(Category = "State", BlueprintCallable)
	float GetLocationUpdateDeltaSeconds() const override { return LocationUpdateDeltaSeconds; } // ICenterActorInterface

	UFUNCTION(Category = "State", BlueprintCallable)
	bool IsFull() const override;

protected:

	UPROPERTY(Category = "State", EditAnywhere, BlueprintReadWrite)
	float LocationUpdateDeltaSeconds = -1.0f;
//~ End State

//~ Begin Defenders
public:

	UFUNCTION(BlueprintCallable)
	bool IsNeedDefenderPawns();

	// @return true, if added
	UFUNCTION(Category = "Surrounding pawns", BlueprintCallable)
	bool TryAddSurroundingPawn(APawn* InPawn) override; // ICenterActorInterface

	UFUNCTION(Category = "Surrounding pawns", BlueprintCallable)
	void RemoveSurroundingPawn(APawn* InPawn) override; // ICenterActorInterface

	UFUNCTION(BlueprintCallable)
	void ClearDefenderPawnsIfNeed();

	UFUNCTION(Category = "Surrounding pawns", BlueprintCallable)
	const TArray<APawn*>& GetSurroundingPawns() const override { return DefenderPawnArray;  } // ICenterActorInterface

protected:

	UPROPERTY(BlueprintReadWrite, Category = "NPCs")
	float UpdateDeltaSeconds = 1.f;

	UPROPERTY(BlueprintReadWrite, Category = "NPCs")
	double LastUpdateTime = 0.f;

	UPROPERTY()
	TArray<APawn*> DefenderPawnArray;
//~ End Defenders
};
