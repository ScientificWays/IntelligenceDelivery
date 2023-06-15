// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "Framework/Types_Blueprint.h"
#include "Framework/Types_Delegates.h"

#include "Interfaces/InteractInterface.h"

#include "MeshButton.generated.h"

/**
 *
 */
UCLASS(NotBlueprintable)
class INTELLIGENCEDELIVERY_API AMeshButton : public AMappingActor_Base, public IInteractInterface
{
	GENERATED_BODY()
	
public:	

	AMeshButton(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor
	
//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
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
	
	UPROPERTY(Category = "Properties | Interact", EditInstanceOnly)
	float InteractDuration;
//~ End Interact

//~ Begin Components
public:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
//~ End Components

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
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryPress();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryRelease();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryToggle();
	
	UPROPERTY(Category = "Toggle", BlueprintAssignable, meta = (DisplayName = "On Press"))
	FDefaultEventSignature OnPressDelegate;
	
	UPROPERTY(Category = "Toggle", BlueprintAssignable, meta = (DisplayName = "On Release"))
	FDefaultEventSignature OnReleaseDelegate;
	
protected:
	void OnAutoRelease();
	void UpdatePressed();
	
	UPROPERTY(Category = "Properties | Toggle", EditAnywhere)
	uint32 bToggle:1;

	UPROPERTY(Category = "Properties | Toggle", EditAnywhere)
	uint32 bAutoRelease:1;

	UPROPERTY(Category = "Properties | Toggle", EditAnywhere, meta = (EditCondition = "bAutoRelease", ClampMin = "0.0"))
	float AutoReleaseDelay;
	
	UPROPERTY(ReplicatedUsing = "OnRep_Pressed")
	uint32 bPressed:1;

	UFUNCTION()
	virtual void OnRep_Pressed();

	FTimerHandle AutoReleaseDelayHandle;
//~ End Toggle
};
