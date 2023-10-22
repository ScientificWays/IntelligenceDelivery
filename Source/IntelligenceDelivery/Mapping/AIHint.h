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

//~ Begin Properties
public:

	UFUNCTION(Category = "Properties", BlueprintCallable)
	const FName& GetHintTag() const { return HintTag; }

	UFUNCTION(Category = "Properties", BlueprintCallable)
	void SetHintTag(const FName& InTag, const bool bUpdateAnalystData = true);

protected:
	
	UPROPERTY(Category = "Properties", EditAnywhere)
	FName HintTag;
//~ End Properties
};
