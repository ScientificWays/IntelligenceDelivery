// Scientific Ways

#include "Gameplay/IDVehicle.h"

#include "AI/IDAIController.h"

#include "Framework/IDGameState.h"

#include "Gameplay/IDVMC_Base.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

#include "GAS/IDASC_Character.h"

AIDVehicle::AIDVehicle(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.SetDefaultSubobjectClass<UIDVMC_Base>(AWheeledVehiclePawn::VehicleMovementComponentName))
{
	AutoPossessAI = EAutoPossessAI::Disabled;
	AIControllerClass = AIDAIController::StaticClass();

	BaseVMC = Cast<UIDVMC_Base>(GetVehicleMovement());

	GetMesh()->BodyInstance.bSimulatePhysics = true;

	bCanReceiveInteract = true;

	EnterDelay = 1.0f;
	LeaveDelay = 1.0f;

	bUpdateViewRotationOnLeave = true;
}

//~ Begin Replication
void AIDVehicle::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	//~ Begin Seats
	DOREPLIFETIME(ThisClass, DriverSeatData);
	DOREPLIFETIME(ThisClass, PassengerSeatDataArray);
	//~ End Seats
}
//~ End Replication

//~ Begin Initialize
void AIDVehicle::BeginPlay() // AActor
{
	Super::BeginPlay();

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);
}
//~ End Initialize

//~ Begin Interact
bool AIDVehicle::CanReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration) const
{
	if (!bCanReceiveInteract)
	{
		return false;
	}
	if (const AIDCharacter_Base* SourceCharacter = Cast<const AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		if (const AIDVehicle* CharacterActiveVehicle = SourceCharacter->GetActiveVehicle()) // Leave vehicle
		{
			if (IDGameState->BP_CanCharacterLeaveVehicle(SourceCharacter, this))
			{
				if (CharacterActiveVehicle == this)
				{
					OutInteractDuration = LeaveDelay;
					return true;
				}
			}
		}
		else // Enter vehicle
		{
			if (IDGameState->BP_CanCharacterEnterVehicle(SourceCharacter, this))
			{
				OutInteractDuration = EnterDelay;
				return true;
			}
		}
	}
	return false;
}

bool AIDVehicle::OnReceiveInteractFinish(const bool bInWasCancelled)
{
	check(bCanReceiveInteract);
	
	if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bInWasCancelled)
		{
			if (SourceCharacter->GetActiveVehicle() == this)
			{
				SourceCharacter->TryLeaveActiveVehicle();
			}
			else
			{
				SourceCharacter->TryEnterVehicle(this);
			}
		}
		return true;
	}
	return false;
}
//~ End Interact

//~ Begin Input
void AIDVehicle::SetDriverInput_Replicated(float InForwardValue, float InRightValue)
{
	BaseVMC->SetDriverInput_Replicated(InForwardValue, InRightValue);
}

void AIDVehicle::SetHandbrakeInput_Replicated(bool bInEnabled)
{
	BaseVMC->SetHandbrakeInput_Replicated(bInEnabled);
}
//~ End Input

//~ Begin Seats
FTransform AIDVehicle::GetDriverAttachmentTransform() const
{
	return GetVehicleMesh()->GetSocketTransform(DriverSeatData.AttachmentSocket, RTS_World);
}

FTransform AIDVehicle::GetDriverHandAttachmentTransform() const
{
	return GetVehicleMesh()->GetSocketTransform(DriverSeatData.HandSocket, RTS_World);
}

bool AIDVehicle::TryGetActorSeatData(const AActor* InActor, FVehicleSeatData& OutSeatData)
{
	if (FVehicleSeatData* SeatDataPtr = TryGetActorSeatDataPtr(InActor))
	{
		OutSeatData = *SeatDataPtr;
		return true;
	}
	return false;
}

FVehicleSeatData* AIDVehicle::TryGetActorSeatDataPtr(const AActor* InActor)
{
	if (DriverSeatData.SittingActor == InActor)
	{
		return &DriverSeatData;
	}
	for (FVehicleSeatData& SampleSeatData : PassengerSeatDataArray)
	{
		if (SampleSeatData.SittingActor == InActor)
		{
			return &SampleSeatData;
		}
	}
	return nullptr;
}
//~ End Seats

//~ Begin Enter
void AIDVehicle::HandleCharacterEnter(AIDCharacter_Base* InCharacter, int32 InSeatIndex)
{
	if (InSeatIndex == INDEX_NONE)
	{
		check(DriverSeatData.SittingActor == nullptr);
		DriverSeatData.SittingActor = InCharacter;
		SetOwner(InCharacter);
	}
	else
	{
		check(PassengerSeatDataArray.IsValidIndex(InSeatIndex));
		PassengerSeatDataArray[InSeatIndex].SittingActor = InCharacter;
	}
}
//~ End Enter

//~ Begin Leave
void AIDVehicle::HandleCharacterLeave(AIDCharacter_Base* InCharacter)
{
	if (IsActorDriver(InCharacter))
	{
		SetDriverInput_Replicated(0.0f, 0.0f);
		SetHandbrakeInput_Replicated(false);
		SetOwner(nullptr);
	}
	if (FVehicleSeatData* SeatDataPtr = TryGetActorSeatDataPtr(InCharacter))
	{

	}
}

FTransform AIDVehicle::GetLeaveTeleportTransform() const
{
	return GetVehicleMesh()->GetSocketTransform(DriverSeatData.LeaveTeleportSocket);
}
//~ End Leave
