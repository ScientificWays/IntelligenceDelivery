// Scientific Ways

#include "Gameplay/IDVehicle.h"

#include "AI/IDAIController.h"
#include "Gameplay/Characters/IDCharacter_Base.h"
#include "GAS/IDASC_Character.h"

#include "Framework/IDGameState.h"

AIDVehicle::AIDVehicle()
{
	AutoPossessAI = EAutoPossessAI::Disabled;
	AIControllerClass = AIDAIController::StaticClass();

	GetMesh()->BodyInstance.bSimulatePhysics = true;

	bCanReceiveInteract = true;

	EnterDelay = 1.0f;
	LeaveDelay = 1.0f;

	bUpdateViewRotationOnLeave = true;
}

//~ Begin Initialize
void AIDVehicle::BeginPlay() // AActor
{
	Super::BeginPlay();

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);
}
//~ End Initialize

//~ Begin Interact
bool AIDVehicle::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (!bCanReceiveInteract)
	{
		return false;
	}
	if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(InSourceInteractInterface.GetObject()))
	{
		if (AIDVehicle* CharacterActiveVehicle = SourceCharacter->GetActiveVehicle()) // Leave vehicle
		{
			if (IDGameState->K2_CanCharacterLeaveVehicle(SourceCharacter, this))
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
			if (IDGameState->K2_CanCharacterEnterVehicle(SourceCharacter, this))
			{
				OutInteractDuration = EnterDelay;

				return true;
			}
		}
	}
	return false;
}

bool AIDVehicle::TryFinishReceiveInteract(const bool bWasCancelled)
{
	check(bCanReceiveInteract);
	
	if (AIDCharacter_Base* SourceCharacter = Cast<AIDCharacter_Base>(NativeInteractData.SourceActor))
	{
		if (!bWasCancelled)
		{
			if (SourceCharacter->GetActiveVehicle() == this)
			{
				SourceCharacter->TryLeaveVehicle();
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
void AIDVehicle::SetVehicleInput(float InForwardValue, float InRightValue)
{
	GetVehicleMovement()->SetTargetGear(InForwardValue, true);

	GetVehicleMovement()->SetThrottleInput(FMath::Abs(InForwardValue));

	GetVehicleMovement()->SetSteeringInput(InRightValue);

	GetMesh()->WakeAllRigidBodies();
}
//~ End Input

//~ Begin Seats
FTransform AIDVehicle::GetDriverAttachmentTransform() const
{
	return GetMesh()->GetSocketTransform(GetDriverSeatData().AttachmentSocket, RTS_World);
}

FTransform AIDVehicle::GetDriverHandAttachmentTransform() const
{
	return GetMesh()->GetSocketTransform(GetDriverSeatData().HandSocket, RTS_World);
}
//~ End Seats

//~ Begin Enter
//~ End Enter

//~ Begin Leave
//~ End Leave
