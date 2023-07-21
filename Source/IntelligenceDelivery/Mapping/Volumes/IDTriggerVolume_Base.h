// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "IDTriggerVolume_Base.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDTriggerVolume_Base : public ATriggerVolume
{
	GENERATED_BODY()

public:	

	AIDTriggerVolume_Base();

//~ Begin Initialize
protected:
	virtual void PostInitializeComponents() override; // AActor
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Volume
public:

	UFUNCTION(Category = "Volume", BlueprintCallable)
	virtual bool IsActorInside(AActor* InActor) const;
//~ End Volume

//~ Begin Common
public:

	UFUNCTION(Category = "Common", BlueprintCallable)
	bool IsEnabled() const { return bEnabled; }
	
	UFUNCTION(Category = "Common", BlueprintCallable, meta = (KeyWords = "GenerateOverlapEvents"))
	void SetEnabled(const bool bNewEnabled);
	
	UPROPERTY(Category = "Common", BlueprintAssignable, meta = (DisplayName = "On Enabled"))
	FDefaultEventSignature OnEnabledDelegate;
	
	UPROPERTY(Category = "Common", BlueprintAssignable, meta = (DisplayName = "On Disabled"))
	FDefaultEventSignature OnDisabledDelegate;

protected:
	virtual void OnSetEnabled();

	UPROPERTY(Category = "Common", EditAnywhere, meta = (DisplayName = "Enabled (Generate overlap events)"))
	bool bEnabled;
//~ End Common
};
