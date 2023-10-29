// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "AIHint.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AAIHint : public AMappingActor_Base
{
	GENERATED_BODY()
	
public:	

	AAIHint();

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
	virtual void EndPlay(const EEndPlayReason::Type InReason) override; // AActor
//~ End Initialize

//~ Begin Hint
public:

	UFUNCTION(Category = "Properties | Hint", BlueprintCallable)
	const FName& GetHintTag() const { return HintTag; }

	UFUNCTION(Category = "Properties | Hint", BlueprintCallable)
	void SetHintTag(const FName& InTag, const bool bUpdateAnalystData = true);

	UFUNCTION(Category = "Properties | Hint", BlueprintNativeEvent, BlueprintCallable, meta = (DisplayName = "IsValidHintFor"))
	bool K2_IsValidHintFor(AAIController* InQuerier) const;

protected:

	UPROPERTY(Category = "Properties | Hint", EditAnywhere)
	FName HintTag;
//~ End Hint

//~ Begin Occupation
public:

	UFUNCTION(Category = "Occupation", BlueprintCallable)
	const TArray<class AIDAIController*>& GetOccupiedByArray() const { return OccupiedByArray; }

	void HandleOccupied(class AIDAIController* ByController);
	void HandleUnOccupied(class AIDAIController* ByController);
protected:

	UFUNCTION(Category = "Occupation", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "OnOccupied"))
	void K2_OnOccupied(AAIController* ByController) const;

	UFUNCTION(Category = "Occupation", BlueprintImplementableEvent, BlueprintCallable, meta = (DisplayName = "OnUnOccupied"))
	void K2_OnUnOccupied(AAIController* ByController) const;

	UPROPERTY(Category = "Occupation", BlueprintReadOnly)
	TArray<class AIDAIController*> OccupiedByArray;
};
