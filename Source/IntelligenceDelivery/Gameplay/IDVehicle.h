// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "Gameplay/Types_Gameplay.h"

#include "Interfaces/InteractInterface.h"

#include "IDVehicle.generated.h"

USTRUCT(BlueprintType)
struct FVehicleSeatData
{
	GENERATED_BODY()

	UPROPERTY(Category = Seat, EditDefaultsOnly, BlueprintReadOnly)
	FName AttachmentSocket;

	UPROPERTY(Category = Seat, EditDefaultsOnly, BlueprintReadOnly)
	FName LeaveTeleportSocket;
};

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDVehicle : public AWheeledVehiclePawn, public IInteractInterface
{
	GENERATED_BODY()

public:

	AIDVehicle();
	
//~ Begin Initialize
protected:
	virtual void BeginPlay() override; // AActor
//~ End Initializr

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
	bool TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) override; // IInteractInterface
	bool TryFinishReceiveInteract(const bool bWasCancelled) override; // IInteractInterface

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
	virtual void SetVehicleInput(float InForwardValue, float InRightValue);
//~ End Input

//~ Begin Seats
public:
	
	UFUNCTION(Category = "Seats", BlueprintCallable)
	FTransform GetDriverAttachmentTransform() const;
	
	UFUNCTION(Category = "Seats", BlueprintCallable, meta = (GetByRef))
	const FVehicleSeatData& GetDriverSeatData() const { return DriverSeatData; }
	
	UFUNCTION(Category = "Seats", BlueprintCallable, meta = (GetByRef))
	const FVehicleSeatData& GetPassengerSeatData(int32 InIndex) const { return PassengerSeatDataArray[InIndex]; }

protected:

	UPROPERTY(Category = "Seats", EditDefaultsOnly, BlueprintReadOnly)
	FVehicleSeatData DriverSeatData;

	UPROPERTY(Category = "Seats", EditDefaultsOnly, BlueprintReadOnly)
	TArray<FVehicleSeatData> PassengerSeatDataArray;
//~ End Seats

//~ Begin Enter
//~ End Enter

//~ Begin Leave
public:

	UFUNCTION(Category = "Leave", BlueprintCallable)
	bool ShouldSetLeaveViewRotation() const { return bSetLeaveViewRotation; }
	
protected:

	UPROPERTY(Category = "Leave", EditAnywhere)
	bool bSetLeaveViewRotation;
//~ End Leave

//~ Begin Cached
protected:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDGameState> IDGameState;
//~ End Cached
};
