// Scientific Ways

#pragma once

#include "CoreMinimal.h"

#include "AI/Filters/AITargetFilter_Base.h"

#include "AITargetFilter_GameplayTags.generated.h"

/**
 *	Filter actors by Gameplay Tags. Target Actors without IGameplayTagAssetInterface implemented will be filtered!
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UAITargetFilter_GameplayTags : public UAITargetFilter_Base
{
	GENERATED_BODY()

public:

	UAITargetFilter_GameplayTags();
	
//~ Begin Filter
public:
	virtual void FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const override; // UAITargetFilter_Base
//~ End Filter

//~ Begin Settings
protected:

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	FGameplayTagContainer IgnoreActorsWithTags;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	EGameplayContainerMatchType IgnoreTagsMatchType;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	FGameplayTagContainer RequiredActorTags;

	UPROPERTY(Category = "Settings", BlueprintReadWrite, EditAnywhere)
	EGameplayContainerMatchType RequiredTagsMatchType;
//~ End Settings
};
