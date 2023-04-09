// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/GameplayTypes.h"

#include "Framework/DelegateTypes.h"
//#include "Framework/FrameworkTypes.h"

#include "Mapping/MappingActor_Base.h"

#include "Interfaces/InteractInterface.h"

#include "ItemAcceptor.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API AItemAcceptor : public AMappingActor_Base, public IInteractInterface
{
	GENERATED_BODY()

public:

	AItemAcceptor(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Interact
public:

	UPROPERTY(Category = "Interact", EditDefaultsOnly, BlueprintReadOnly)
	float InteractDuration;

protected:
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface
//~ End Interact

//~ Begin Mesh
protected:

	UPROPERTY(Category = "Mesh", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> AcceptorMeshComponent;

	UPROPERTY(Category = "Mesh", EditDefaultsOnly, BlueprintReadOnly)
	FName ItemAttachmentSocket;
//~ End Mesh

//~ Begin Item
public:
	
	UFUNCTION(Category = Item, BlueprintCallable)
	bool TryAcceptItem(const FInventoryItem& InItem);
	
	UPROPERTY(Category = Item, BlueprintAssignable, meta = (DisplayName = "On Accept Item"))
	FDefaultEventSignature OnAcceptDelegate;
	
	UPROPERTY(Category = Item, BlueprintAssignable, meta = (DisplayName = "On Return Item"))
	FDefaultEventSignature OnReturnDelegate;
	
protected:
	
	UFUNCTION(Category = Item, BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanAcceptItem"))
	bool K2_CanAcceptItem(const FInventoryItem& InItem) const;
	
	UFUNCTION()
	void OnReturnItem();

	UPROPERTY(Category = Item, BlueprintReadOnly)
	class AIDItem* Item;
//~ End Item
};
