// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "Gameplay/Types_Gameplay.h"

#include "Framework/Types_Blueprint.h"
#include "Framework/Types_Delegates.h"

#include "Mapping/MappingActor_Base.h"

#include "Interfaces/InteractInterface.h"

#include "ItemAcceptor.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AItemAcceptor : public AMappingActor_Base, public IInteractInterface
{
	GENERATED_BODY()

public:

	AItemAcceptor(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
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
protected:

	UPROPERTY(Category = "Components", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> AcceptorMeshComponent;

	UPROPERTY(Category = "Components", EditAnywhere, BlueprintReadWrite)
	FName ItemAttachmentSocket;
//~ End Components

//~ Begin Interact
public:

	UPROPERTY(Category = "Properties | Interact", EditAnywhere, BlueprintReadWrite)
	float ToggleDuration;
	
	UPROPERTY(Category = "Properties | Interact", EditAnywhere, BlueprintReadWrite)
	float AcceptDuration;

protected:
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface
//~ End Interact

//~ Begin Toggle
public:
	// When override add call to parent function to keep common checks
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanOpen"))
	bool K2_CanOpen() const;

	// When override add call to parent function to keep common checks
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanClose"))
	bool K2_CanClose() const;
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	bool IsOpen() const { return bOpen; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryOpen();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryClose();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable)
	bool IsLocked() const { return bLocked; }
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly)
	void Lock();
	
	UFUNCTION(Category = "Toggle", BlueprintCallable, BlueprintAuthorityOnly)
	void UnLock();
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On Open"))
	FDefaultEventSignature OnOpenDelegate;
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On Close"))
	FDefaultEventSignature OnCloseDelegate;
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On Lock"))
	FDefaultEventSignature OnLockDelegate;
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On UnLock"))
	FDefaultEventSignature OnUnLockDelegate;
	
protected:
	
	UFUNCTION(Category = "Item", BlueprintImplementableEvent, meta = (DisplayName = "OnOpen"))
	void K2_OnOpen(const bool bFromStartOpen = false);
	
	UFUNCTION(Category = "Item", BlueprintImplementableEvent, meta = (DisplayName = "OnClose"))
	void K2_OnClose();
	
	UFUNCTION(Category = "Item", BlueprintImplementableEvent, meta = (DisplayName = "OnLocked"))
	void K2_OnLock(const bool bFromStartLocked = false);
	
	UFUNCTION(Category = "Item", BlueprintImplementableEvent, meta = (DisplayName = "OnUnLocked"))
	void K2_OnUnLock();

	UPROPERTY(Category = "Properties | Toggle", EditAnywhere, BlueprintReadOnly)
	uint32 bStartOpen:1;

	UPROPERTY(ReplicatedUsing = "OnRep_Open")
	uint32 bOpen:1;
	
	UPROPERTY(Category = "Properties | Toggle", EditAnywhere, BlueprintReadOnly)
	uint32 bStartLocked:1;

	UPROPERTY(ReplicatedUsing = "OnRep_Locked")
	uint32 bLocked:1;

	UFUNCTION()
	virtual void OnRep_Open();

	UFUNCTION()
	virtual void OnRep_Locked();
//~ End Toggle

//~ Begin Item
public:
	// When override add call to parent function to keep common checks
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanAcceptItem"))
	bool K2_CanAcceptItem(const FInventoryItem& InItem) const;
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	const FInventoryItem& GetItemData() const;
	
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryAcceptItem(const FInventoryItem& InItem);
	
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintAuthorityOnly)
	void OverrideAcceptedItem(const FInventoryItem& InItem);
	
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue", KeyWords = "ClearItem"))
	ETryResult TryDestroyItemActor();
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On Accept Item"))
	FDefaultEventSignature OnAcceptDelegate;
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On Return Item"))
	FDefaultEventSignature OnReturnDelegate;
	
protected:
	
	UFUNCTION(Category = "Item", BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "OnAcceptItem"))
	void K2_OnAcceptItem();

	UFUNCTION(Category = "Item", BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "OnReturnItem"))
	void K2_OnReturnItem();

	UFUNCTION()
	void OnReturnItem();
	
	UPROPERTY(Category = "Properties | Toggle", EditAnywhere, BlueprintReadOnly)
	uint32 bLockReturnOnClose:1;

	UPROPERTY(ReplicatedUsing = "OnRep_ItemActor")
	TObjectPtr<class AIDItem> ItemActor;
	
	UFUNCTION()
	virtual void OnRep_ItemActor();
//~ End Item
};
