// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Interfaces/InteractInterface.h"

#include "IDVehicle.generated.h"

USTRUCT(BlueprintType)
struct FVehicleSeatData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Seat", BlueprintReadOnly, EditDefaultsOnly, NotReplicated)
	FName AttachmentSocket;

	UPROPERTY(Category = "Seat", BlueprintReadOnly, EditDefaultsOnly, NotReplicated)
	FName LeaveTeleportSocket;
	
	UPROPERTY(Category = "Seat", BlueprintReadOnly, EditDefaultsOnly, NotReplicated)
	FName HandSocket;
	
	UPROPERTY(Category = "Seat", BlueprintReadOnly, Transient)
	TObjectPtr<AActor> SittingActor;
};

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDVehicle : public AWheeledVehiclePawn, public IInteractInterface
{
	GENERATED_BODY()

public:

	AIDVehicle(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Replication
protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
//~ End Initialize

//~ Begin Interact
public:
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	bool CanReceiveInteract() const { return bCanReceiveInteract; }
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	float GetEnterDelay() const { return EnterDelay; }
	
	UFUNCTION(Category = "Interact", BlueprintCallable)
	float GetLeaveDelay() const { return LeaveDelay; }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	void SetEnterDelay(float InDelay) { EnterDelay = InDelay; }

	UFUNCTION(Category = "Interact", BlueprintCallable)
	void SetLeaveDelay(float InDelay) { LeaveDelay = InDelay; }

protected:
	bool CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const override; // IInteractInterface
	bool OnReceiveInteractFinish(const bool bInWasCancelled) override; // IInteractInterface

	UPROPERTY(Category = "Interact", EditAnywhere)
	bool bCanReceiveInteract;

	UPROPERTY(Category = "Interact", EditAnywhere)
	float EnterDelay;
	
	UPROPERTY(Category = "Interact", EditAnywhere)
	float LeaveDelay;
//~ End Interact
	
//~ Begin Meshes
public:

	UFUNCTION(Category = "Meshes", BlueprintCallable)
	virtual USkeletalMeshComponent* GetVehicleMesh() const { return GetMesh(); }
//~ End Meshes

//~ Begin Input
public:
	virtual void SetDriverInput_Replicated(float InForwardValue, float InRightValue);
	virtual void SetHandbrakeInput_Replicated(bool bInEnabled);
//~ End Input

//~ Begin Seats
public:
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	FTransform GetDriverAttachmentTransform() const;
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	FTransform GetDriverHandAttachmentTransform() const;
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	bool IsActorDriver(const AActor* InActor) const { return DriverSeatData.SittingActor == InActor; }
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	AActor* GetDriverActor() const { return DriverSeatData.SittingActor; }
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	const FVehicleSeatData& GetDriverSeatData() const { return DriverSeatData; }
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	const FVehicleSeatData& GetPassengerSeatData(int32 InIndex) const { return PassengerSeatDataArray[InIndex]; }
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	bool TryGetActorSeatData(const AActor* InActor, FVehicleSeatData& OutSeatData);
	
	FVehicleSeatData* TryGetActorSeatDataPtr(const AActor* InActor);
protected:

	UPROPERTY(Category = "Seats", BlueprintReadOnly, EditDefaultsOnly, Replicated)
	FVehicleSeatData DriverSeatData;

	UPROPERTY(Category = "Seats", BlueprintReadOnly, EditDefaultsOnly, Replicated)
	TArray<FVehicleSeatData> PassengerSeatDataArray;
//~ End Seats

//~ Begin Enter
public:
	virtual void HandleCharacterEnter(class AIDCharacter_Base* InCharacter, int32 InSeatIndex);
//~ End Enter

//~ Begin Leave
public:
	virtual void HandleCharacterLeave(class AIDCharacter_Base* InCharacter);

	UFUNCTION(Category = "Leave", BlueprintCallable)
	bool ShouldUpdateViewRotationOnLeave() const { return bUpdateViewRotationOnLeave; }

	UFUNCTION(Category = "Leave", BlueprintCallable)
	FTransform GetLeaveTeleportTransform() const;
	
protected:

	UPROPERTY(Category = "Leave", EditAnywhere)
	bool bUpdateViewRotationOnLeave;
//~ End Leave

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class UIDVMC_Base> BaseVMC;

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
