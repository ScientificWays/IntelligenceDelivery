// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "HiddenInGameManagerComponent.generated.h"

/**
 *	Handles multiple sources of "Hidden in Game" state to activate it if any source is present
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UHiddenInGameManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UHiddenInGameManagerComponent();

//~ Begin HiddenInGame
public:
	
	UFUNCTION(Category = "HiddenInGame", BlueprintCallable, BlueprintAuthorityOnly)
	bool IsHiddenInGameSourceEnabled(const FName& InSource) { return HiddenInGameSourceArray.Contains(InSource); }

	UFUNCTION(Category = "HiddenInGame", BlueprintCallable, BlueprintAuthorityOnly)
	void AddHiddenInGameSource_Local(const FName& InSource);
	
	UFUNCTION(Category = "HiddenInGame", BlueprintCallable, BlueprintAuthorityOnly)
	void RemoveHiddenInGameSource_Local(const FName& InSource);

protected:
	void UpdateHiddenInGame_Local();

	UPROPERTY()
	TArray<FName> HiddenInGameSourceArray;
//~ End HiddenInGame
};
