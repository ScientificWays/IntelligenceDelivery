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

//~ Begin Overlaps
public:

	UFUNCTION(Category = "Overlaps", BlueprintCallable, BlueprintPure)
	static bool IsActorInsideVolume(const AVolume* InVolume, AActor* InActor);

	UFUNCTION(Category = "Overlaps", BlueprintCallable, BlueprintPure)
	static bool IsAllActorsInsideVolume(const AVolume* InVolume, TArray<AActor*> InActorArray);

	UFUNCTION(Category = "Overlaps", BlueprintCallable, BlueprintPure)
	static bool IsAnyActorInsideVolume(const AVolume* InVolume, TArray<AActor*> InActorArray);

	UFUNCTION(Category = "Overlaps", BlueprintCallable, BlueprintPure)
	static bool IsAllActorsOverlapVolume(const AVolume* InVolume, TArray<AActor*> InActorArray);

	UFUNCTION(Category = "Overlaps", BlueprintCallable, BlueprintPure)
	static bool IsAnyActorOverlapsVolume(const AVolume* InVolume, TArray<AActor*> InActorArray);
//~ End Overlaps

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

//~ Begin Trigger
public:

	UPROPERTY(Category = "Trigger", EditAnywhere)
	bool bDestroyAfterBeginOverlap;

	UPROPERTY(Category = "Trigger", EditAnywhere)
	bool bDestroyAfterEndOverlap;

protected:
	virtual void NotifyActorBeginOverlap(AActor* InOtherActor) override; // AActor
	virtual void NotifyActorEndOverlap(AActor* InOtherActor) override; // AActor
//~ End Trigger
};
