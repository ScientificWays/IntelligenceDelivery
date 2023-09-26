// Scientific Ways

#pragma once

#include "CoreMinimal.h"

#include "AI/Filters/AITargetFilter_Base.h"

#include "AITargetFilter_ObserverNum.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetFilter_ObserverNum : public UAITargetFilter_Base
{
	GENERATED_BODY()

public:

	UAITargetFilter_ObserverNum();
	
//~ Begin Filter
public:
	virtual void FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const override; // UAITargetFilter_Base
//~ End Filter

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Sort Rule (least/most)"))
	bool bLeastOrMostObservers;
//~ End Settings
};
