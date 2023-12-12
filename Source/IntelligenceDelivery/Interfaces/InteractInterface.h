// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Types_Interact.h"

#include "InteractInterface.generated.h"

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

	UFUNCTION(Category = "Interact", BlueprintCallable)
	virtual const bool IsInteractSource() const { return GetInteractData().TargetActor != nullptr; }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	virtual const bool IsInInteract() const { return IsInteractTarget() || IsInteractSource(); }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	virtual const FInteractData& GetInteractData() const { return NativeInteractData; }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	virtual void SetInteractData(const FInteractData& InInteractData) { NativeInteractData = InInteractData; }

	virtual bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const { OutInteractDuration = 1.0f; return true; }
	virtual bool OnReceiveInteractStart(TScriptInterface<IInteractInterface> InSourceInteractInterface) { return false; } // True if handled
	virtual bool OnReceiveInteractFailed(TScriptInterface<IInteractInterface> InSourceInteractInterface) { return false; } // True if handled
	virtual bool OnReceiveInteractFinish(const bool bInWasCancelled) = 0; // True if handled

	virtual const class FDefaultEventSignature* GetOnInteractStartDelegatePtr() const { return nullptr; }
	virtual const class FDefaultEventSignature* GetOnInteractFinishDelegatePtr() const { return nullptr; }
protected:
	FInteractData NativeInteractData;
//~ End Interact
	
//~ Begin Focus
public:
	
	UFUNCTION(Category = "Focus", BlueprintCallable)
	virtual bool CanHaveLocalFocus() const { return false; }

	UFUNCTION(Category = "Focus", BlueprintCallable)
	virtual bool HasLocalFocus() const { return bHasLocalFocus; }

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
