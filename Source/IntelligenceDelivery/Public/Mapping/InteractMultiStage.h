// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/FrameworkTypes.h"

#include "Mapping/IDLevelActor.h"

#include "Interfaces/InteractInterface.h"

#include "InteractMultiStage.generated.h"

/**
 *
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AInteractMultiStage : public AIDLevelActor, public IInteractInterface
{
	GENERATED_BODY()

public:

	AInteractMultiStage(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Initialize
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void OnConstruction(const FTransform& InTransform) override; // AActor
	virtual void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Interact
public:
	
	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanInteract"))
	bool K2_CanInteract(const TScriptInterface<ICharacterInterface>& InSourceCharacterInterface) const;
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	bool TryFinishInteractSubTask(const TScriptInterface<ICharacterInterface>& InSourceCharacterInterface);
	
	UPROPERTY(Category = "Properties|Interact", EditAnywhere, BlueprintReadOnly)
	int32 InteractSubTaskNum;
	
	UPROPERTY(Category = "Properties|Interact", EditAnywhere, BlueprintReadOnly)
	float InteractSubTaskDuration;
	
	UPROPERTY(Category = "Interact", BlueprintAssignable, meta = (DisplayName = "On Stage Finish"))
	FDefaultEventSignature OnStageFinishDelegate;
	
	UPROPERTY(Category = "Interact", BlueprintAssignable, meta = (DisplayName = "On All Stages Finish"))
	FDefaultEventSignature OnAllStagesFinishDelegate;
	
protected:
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface

	UPROPERTY(Category = "Interact", BlueprintReadOnly)
	int32 InteractCurrentStage;
//~ End Interact

//~ Begin Mesh
public:
	
	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
//~ End Mesh

//~ Begin Interact
//~ End Interact
};
