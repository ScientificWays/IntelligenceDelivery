// Scientific Ways

#pragma once

#include "CoreMinimal.h"

#include "AI/Filters/AITargetFilter_Base.h"

#include "AITargetFilter_GameplayTags.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetFilter_GameplayTags : public UAITargetFilter_Base
{
	GENERATED_BODY()

public:

	UAITargetFilter_GameplayTags();
	
//~ Begin Filter
public:
	virtual void FilterActors(TArray<AActor*>& InOutActorArray) override; // UAITargetFilter_Base
//~ End Filter

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	FGameplayTagContainer IgnoreActorsWithTags;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Ignore Rule (any/all)"))
	bool bIgnoreRuleAnyOrAll;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	FGameplayTagContainer RequiredActorTags;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere, meta = (DisplayName = "Required Rule (any/all)"))
	bool bRequiredRuleAnyOrAll;
//~ End Settings
};
