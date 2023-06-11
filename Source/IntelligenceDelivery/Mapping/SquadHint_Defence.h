// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "SquadHint_Defence.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ASquadHint_Defence : public AMappingActor_Base
{
	GENERATED_BODY()
	
public:	

	ASquadHint_Defence();
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize
	
//~ Begin Tick
protected:
	virtual void Tick(float InDeltaTime) override; // AActor
//~ End Tick

//~ Begin Properties
public:

	UFUNCTION()
	float GetDefenceDesiredRadius() { return DefenceDesiredRadius; }

	UFUNCTION()
	float GetDefenceRequiredRadius() { return DefenceRequiredRadius; }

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
	int32 MaxDefenderPawnNum;
//~ End Properties

//~ Start State
public:

	UFUNCTION(BlueprintCallable)
	bool IsRelevant(float InPercentageToCheck) { return PercentageMin <= InPercentageToCheck && InPercentageToCheck <= PercentageMax; }
//~ End State

//~ Begin Defenders
public:

	UFUNCTION(BlueprintCallable)
	bool IsNeedDefenderPawns();

	// @return true, if added
	UFUNCTION(BlueprintCallable)
	bool TryAddDefenderPawn(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	void RemoveDefenderPawn(APawn* InPawn);

	UFUNCTION(BlueprintCallable)
	void ClearDefenderPawnsIfNeed(float InDeltaTime);

	UFUNCTION(BlueprintCallable)
	const TArray<APawn*>& GetDefenderPawnArray() { return DefenderPawnArray;  }

protected:

	UPROPERTY(BlueprintReadWrite, Category = "NPCs")
	float DefendersClearTimer = 1.f;

	UPROPERTY(BlueprintReadWrite, Category = "NPCs")
	float DefendersClearTimeLeft = 0.f;

	UPROPERTY()
	TArray<APawn*> DefenderPawnArray;
//~ End Defenders
};
