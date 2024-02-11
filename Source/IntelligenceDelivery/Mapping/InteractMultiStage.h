// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "Mapping/MappingActor_Base.h"

#include "Interfaces/InteractInterface.h"

#include "InteractMultiStage.generated.h"

/**
 *
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AInteractMultiStage : public AMappingActor_Base, public IInteractInterface
{
	GENERATED_BODY()

public:

	AInteractMultiStage(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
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
	
//~ Begin Components
public:
	
	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
//~ End Components

//~ Begin Interact
public:
	
	UFUNCTION(Category = "Interact", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanInteract"))
	bool BP_CanInteract(const class AIDCharacter_Base* InSourceCharacter) const;
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	bool TryFinishInteractSubTask(class AIDCharacter_Base* InSourceCharacter);
	
	UPROPERTY(Category = "Properties | Interact", EditAnywhere, BlueprintReadOnly)
	int32 InteractSubTaskNum;
	
	UPROPERTY(Category = "Properties | Interact", EditAnywhere, BlueprintReadOnly)
	float InteractSubTaskDuration;
	
	UPROPERTY(Category = "Interact", BlueprintAssignable, meta = (DisplayName = "On Stage Finish"))
	FDefaultEventSignature OnStageFinishDelegate;
	
	UPROPERTY(Category = "Interact", BlueprintAssignable, meta = (DisplayName = "On All Stages Finish"))
	FDefaultEventSignature OnAllStagesFinishDelegate;
	
protected:
	bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const override; // IInteractInterface
	bool OnReceiveInteractFinish(const bool bInWasCancelled) override; // IInteractInterface

	UPROPERTY(Category = "Interact", BlueprintReadOnly)
	int32 InteractCurrentStage;
//~ End Interact

//~ Begin Interact
//~ End Interact
};
