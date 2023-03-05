// Scientific Ways

#include "Gameplay/IDVehicle.h"

#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/Characters/IDCharacter_Base.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Framework/IDGameMode.h"

AIDVehicle::AIDVehicle()
{
	AutoPossessAI = EAutoPossessAI::Disabled;
	AIControllerClass = AIDAIController::StaticClass();

	bCanReceiveInteract = true;

	EnterDelay = 1.0f;

	LeaveDelay = 1.0f;

	bSetLeaveViewRotation = true;
}

//~ Begin Initialize
void AIDVehicle::BeginPlay() // AActor
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);
	}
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
		// Leave vehicle
		if (AIDVehicle* CharacterActiveVehicle = SourceCharacter->GetActiveVehicle())
		{
			if (IDGameMode->K2_CanCharacterLeaveVehicle(SourceCharacter, this))
			{
				if (CharacterActiveVehicle == this)
				{
					OutInteractDuration = LeaveDelay;

					return true;
				}
			}
		}
		// Enter vehicle
		else
		{
			if (IDGameMode->K2_CanCharacterEnterVehicle(SourceCharacter, this))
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
void AIDVehicle::AddVehicleInput(float InForwardValue, float InRightValue)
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
//~ End Seats

//~ Begin Enter
//~ End Enter

//~ Begin Leave
//~ End Leave
