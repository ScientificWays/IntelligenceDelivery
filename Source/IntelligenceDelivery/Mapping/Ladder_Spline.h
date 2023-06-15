// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/MappingActor_Base.h"

#include "Interfaces/InteractInterface.h"

#include "Ladder_Spline.generated.h"

/**
*
*/
UCLASS()
class INTELLIGENCEDELIVERY_API ALadder_Spline : public AMappingActor_Base, public IInteractInterface
{
	GENERATED_BODY()
	
public:	

	ALadder_Spline(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) override; // UObject
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	virtual void PostRegisterAllComponents() override; // AActor
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Components
protected:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> TriggerComponent;
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UIDSplineComponent> PathSplineComponent;
//~ End Components
	
//~ Begin Interact
public:
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	float GetInteractDuration() const { return InteractDuration; }
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	void SetInteractDuration(float InDuration) { InteractDuration = InDuration; }
	
	UPROPERTY(Category = "Interact", BlueprintAssignable, meta = (DisplayName = "On Use Disabled"))
	FDefaultEventSignature OnUseDisabledDelegate;
	
protected:
	virtual bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface // IInteractInterface
	virtual bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface

	UFUNCTION(Category = "Interact", NetMulticast, UnReliable, BlueprintCallable, BlueprintCosmetic)
	void MulticastOnUseDisabled();
	
	UFUNCTION()
	void OnLadderOverlapCallback(AActor* InOverlappedActor, AActor* InOtherActor);
	
	UPROPERTY(Category = "Properties|Interact", EditAnywhere, meta = (EditCondition = "bInteractable", ClampMin = "0.0"))
	float InteractDuration;

	FScriptDelegate LadderOverlapDelegate;
//~ End Interact

//~ Begin Ladder
public:

	UFUNCTION(Category = "Ladder", BlueprintCallable, BlueprintNativeEvent)
	bool CheckOcclusionForCharacter(class AIDCharacter_Base* InCharacter) const;
	
	UFUNCTION(Category = "Ladder", BlueprintCallable, meta = (KeyWords = "GetCharacterAttachLocation"))
	FVector GetCharacterSplineLocation(class AIDCharacter_Base* InCharacter) const;
	
	FVector ProcessCharacterLocation(class AIDCharacter_Base* InCharacter, float InDeltaTime, float InForwardVelocity, float InRightVelocity);
protected:
	void OnUpdateSplineData();

	float LadderSplineKeyMax;
//~ End Ladder

//~ Begin Debug
public:
#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Properties|Debug", EditAnywhere, Transient)
	bool bShowDebugCapsule;
	
	UPROPERTY(Category = "Properties|Debug", EditAnywhere, meta = (ClampMin = "0.001"))
	FVector2D DebugCapsuleSize;
	
	UPROPERTY(Category = "Properties|Debug", EditAnywhere, meta = (ClampMin = "0.0"))
	float DebugCapsulePosition;

	UPROPERTY(Category = "Properties|Debug", EditAnywhere)
	TArray<TEnumAsByte<EObjectTypeQuery>> DebugObjectTypes;
protected:
	void DebugCapsuleTraceTick();
	void DebugCapsuleTrace(float InDuration = 0.0f);

	FTimerHandle DebugCapsuleTraceTimerHandle;
#endif // WITH_EDITORONLY_DATA
//~ End Debug
};
