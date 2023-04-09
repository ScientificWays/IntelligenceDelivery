// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "InteractInterface.generated.h"

USTRUCT(BlueprintType)
struct FInteractData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	AActor* SourceActor;

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	AActor* TargetActor;

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	float StartTime;

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	float FinishTime;
};

namespace FDefaultInteractData
{
	const FInteractData Invalid = FInteractData();
}

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType, meta = (CannotImplementInterfaceInBlueprint))
class UInteractInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API IInteractInterface
{
	GENERATED_BODY()

//~ Begin Interact
public:

	UFUNCTION(Category = "Interact", BlueprintCallable)
	virtual const bool IsInteractTarget() const { return GetInteractData().SourceActor != nullptr; }

	UFUNCTION(Category = "Interact", BlueprintCallable, meta = (GetByRef))
	virtual const FInteractData& GetInteractData() const { return NativeInteractData; }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	virtual void SetInteractData(const FInteractData& InInteractData) { NativeInteractData = InInteractData; }

	UFUNCTION()
	virtual bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) { return false; }

	UFUNCTION()
	virtual bool TryFinishReceiveInteract(const bool bWasCancelled) { return false; }
protected:
	FInteractData NativeInteractData;
//~ End Interact
	
//~ Begin Focus
public:

	UFUNCTION(Category = "Focus", BlueprintCallable)
	virtual const bool HasLocalFocus() const { return bHasLocalFocus; }

	UFUNCTION()
	virtual void SetHasLocalFocus(const bool bValue) { bHasLocalFocus = bValue; }

	UFUNCTION()
	virtual void OnReceiveLocalFocus() {}

	UFUNCTION()
	virtual void OnLostLocalFocus() {}
private:
	bool bHasLocalFocus;
//~ End Focus
};
