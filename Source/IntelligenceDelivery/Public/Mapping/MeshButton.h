// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/IDLevelActor.h"

#include "Framework/DelegateTypes.h"
//#include "Framework/FrameworkTypes.h"

#include "Interfaces/InteractInterface.h"

#include "MeshButton.generated.h"

/**
 *
 */
UCLASS(NotBlueprintable)
class INTELLIGENCEDELIVERY_API AMeshButton : public AIDLevelActor, public IInteractInterface
{
	GENERATED_BODY()
	
public:	

	AMeshButton();
	
//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Interact
public:
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	float GetInteractDuration() const { return InteractDuration; }
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	void SetInteractDuration(float InDuration) { InteractDuration = InDuration; }
	
protected:
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface
	
	UPROPERTY(Category = "Properties|Interact", EditInstanceOnly)
	float InteractDuration;
//~ End Interact

//~ Begin Mesh
public:
	
	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
//~ End Mesh

//~ Begin Toggle
public:
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	bool IsAutoRelease() const { return bAutoRelease; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	void SetAutoRelease(const bool bNewAutoRelease) { bAutoRelease = bNewAutoRelease; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	float GetAutoReleaseDelay() const { return AutoReleaseDelay; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	void SetAutoReleaseDelay(float InDelay) { AutoReleaseDelay = InDelay; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	bool IsPressed() const { return bPressed; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryPress();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly)
	bool TryRelease();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly)
	void Toggle();
	
	UPROPERTY(Category = "Toggle", BlueprintAssignable, meta = (DisplayName = "On Press"))
	FDefaultEventSignature OnPressDelegate;
	
	UPROPERTY(Category = "Toggle", BlueprintAssignable, meta = (DisplayName = "On Release"))
	FDefaultEventSignature OnReleaseDelegate;
	
protected:
	void OnAutoRelease();
	void UpdatePressed();
	
	UPROPERTY(Category = "Properties|Toggle", EditInstanceOnly)
	bool bToggle;

	UPROPERTY(Category = "Properties|Toggle", EditInstanceOnly)
	bool bAutoRelease;

	UPROPERTY(Category = "Properties|Toggle", EditInstanceOnly, meta = (EditCondition = "bAutoRelease", ClampMin = "0.0"))
	float AutoReleaseDelay;
	
	UPROPERTY(Category = "Properties|Toggle", EditInstanceOnly, ReplicatedUsing = OnRep_Pressed)
	bool bPressed;

	UFUNCTION()
	virtual void OnRep_Pressed();

	FTimerHandle AutoReleaseDelayHandle;
//~ End Toggle
};
