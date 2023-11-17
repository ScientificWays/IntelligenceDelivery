// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"
#include "Framework/Types_Blueprints.h"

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
	bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const override; // IInteractInterface
	bool OnReceiveInteractFinish(const bool bInWasCancelled) override; // IInteractInterface
//~ End Interact

//~ Begin Open
public:
	// When override add call to parent function to keep common checks
	UFUNCTION(Category = "Open", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanOpen"))
	bool K2_CanOpen() const;

	// When override add call to parent function to keep common checks
	UFUNCTION(Category = "Open", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanClose"))
	bool K2_CanClose() const;
	
	UFUNCTION(Category = "Open", BlueprintCallable)
	bool IsOpen() const { return bOpen; }
	
	UFUNCTION(Category = "Open", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryOpen();
	
	UFUNCTION(Category = "Open", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryClose();

	UPROPERTY(Category = "Open", BlueprintAssignable, meta = (DisplayName = "On Open"))
	FDefaultEventSignature OnOpenDelegate;
	
	UPROPERTY(Category = "Open", BlueprintAssignable, meta = (DisplayName = "On Close"))
	FDefaultEventSignature OnCloseDelegate;

protected:
	void UpdateOpen();
	
	UFUNCTION(Category = "Open", BlueprintImplementableEvent, meta = (DisplayName = "OnOpen"))
	void K2_OnOpen(const bool bFromStartOpen = false);
	
	UFUNCTION(Category = "Open", BlueprintImplementableEvent, meta = (DisplayName = "OnClose"))
	void K2_OnClose();

	UPROPERTY(Category = "Properties | Open", EditAnywhere, BlueprintReadOnly)
	uint32 bStartOpen:1;

	UPROPERTY(ReplicatedUsing = "OnRep_Open")
	uint32 bOpen:1;

	UFUNCTION()
	virtual void OnRep_Open();
//~ End Open

//~ Begin Lock
public:

	UFUNCTION(Category = "Lock", BlueprintCallable)
	bool IsLocked() const { return bLocked; }
	
	UFUNCTION(Category = "Lock", BlueprintCallable, BlueprintAuthorityOnly)
	void Lock();
	
	UFUNCTION(Category = "Lock", BlueprintCallable, BlueprintAuthorityOnly)
	void UnLock();
	
	UPROPERTY(Category = "Lock", BlueprintAssignable, meta = (DisplayName = "On Lock"))
	FDefaultEventSignature OnLockDelegate;
	
	UPROPERTY(Category = "Lock", BlueprintAssignable, meta = (DisplayName = "On UnLock"))
	FDefaultEventSignature OnUnLockDelegate;

protected:
	void UpdateLocked();
	
	UFUNCTION(Category = "Lock", BlueprintImplementableEvent, meta = (DisplayName = "OnLock"))
	void K2_OnLock(const bool bFromStartLocked = false);
	
	UFUNCTION(Category = "Lock", BlueprintImplementableEvent, meta = (DisplayName = "OnUnLock"))
	void K2_OnUnLock();

	UPROPERTY(Category = "Properties | Lock", EditAnywhere, BlueprintReadOnly)
	uint32 bStartLocked:1;

	UPROPERTY(ReplicatedUsing = "OnRep_Locked")
	uint32 bLocked:1;

	UFUNCTION()
	virtual void OnRep_Locked();
//~ End Lock

//~ Begin Item
public:
	// When override add call to parent function to keep common checks
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintNativeEvent, meta = (DisplayName = "CanAcceptItem"))
	bool K2_CanAcceptItem(const FItemPickupData& InPickupData, const class AIDCharacter_Base* FromCharacter) const;
	
	UFUNCTION(Category = "Item", BlueprintCallable)
	const FItemPickupData& GetItemPickupData() const;
	
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue"))
	ETryResult TryAcceptItem(const FItemPickupData& InPickupData, const class AIDCharacter_Base* FromCharacter);
	
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintAuthorityOnly)
	void OverrideAcceptedItem(const FItemPickupData& InPickupData, const class AIDCharacter_Base* FromCharacter);
	
	UFUNCTION(Category = "Item", BlueprintCallable, BlueprintAuthorityOnly, meta = (ExpandEnumAsExecs = "ReturnValue", KeyWords = "ClearItem"))
	ETryResult TryDestroyItemActor();
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On Accept Item"))
	FCharacterSignature OnAcceptDelegate;
	
	UPROPERTY(Category = "Item", BlueprintAssignable, meta = (DisplayName = "On Return Item"))
	FCharacterSignature OnReturnDelegate;
	
protected:
	
	UFUNCTION(Category = "Item", BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "OnAcceptItem"))
	void K2_OnAcceptItem(const class AIDCharacter_Base* FromCharacter);

	UFUNCTION(Category = "Item", BlueprintImplementableEvent, BlueprintAuthorityOnly, meta = (DisplayName = "OnReturnItem"))
	void K2_OnReturnItem(const class AIDCharacter_Base* ToCharacter);

	UFUNCTION()
	void OnReturnItem(class AIDCharacter_Base* ToCharacter);

	UFUNCTION()
	void HandleRemoveItem(AActor* InItemActor);
	
	UPROPERTY(Category = "Properties | Toggle", EditAnywhere, BlueprintReadOnly)
	uint32 bLockReturnOnClose:1;

	UPROPERTY(ReplicatedUsing = "OnRep_ItemActor")
	TObjectPtr<class AIDItem> ItemActor;
	
	UFUNCTION()
	virtual void OnRep_ItemActor();
//~ End Item
};
