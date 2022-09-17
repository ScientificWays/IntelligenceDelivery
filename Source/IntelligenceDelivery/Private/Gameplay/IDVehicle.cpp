// Scientific Ways

#include "Gameplay/IDVehicle.h"

#include "Gameplay/AI/IDAIController.h"

#include "Framework/IDGameMode.h"

#include "Interfaces/CharacterInterface.h"

AIDVehicle::AIDVehicle()
{
	AutoPossessAI = EAutoPossessAI::Disabled;
	AIControllerClass = AIDAIController::StaticClass();

	bCanReceiveInteract = true;

	EnterDelay = 1.0f;

	LeaveDelay = 1.0f;

	bSetLeaveViewRotation = true;
}

//~ Begin Interact
bool AIDVehicle::TryReceiveInteractFrom(TScriptInterface<IInteractInterface> InSourceInteractInterface, float& OutInteractDuration)
{
	if (!bCanReceiveInteract)
	{
		return false;
	}
	if (TScriptInterface<ICharacterInterface> CharacterInterface = InSourceInteractInterface.GetObject())
	{
		AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>();

		check(IDGameMode);

		// Leave vehicle
		if (AIDVehicle* CharacterActiveVehicle = CharacterInterface->GetActiveVehicle())
		{
			if (IDGameMode->K2_CanCharacterLeaveVehicle(CharacterInterface, this))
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
			if (IDGameMode->K2_CanCharacterEnterVehicle(CharacterInterface, this))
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
	
	if (TScriptInterface<ICharacterInterface> CharacterInterface = NativeInteractData.SourceActor)
	{
		if (!bWasCancelled)
		{
			if (CharacterInterface->GetActiveVehicle() == this)
			{
				CharacterInterface->TryLeaveVehicle();
			}
			else
			{
				CharacterInterface->TryEnterVehicle(this);
			}
		}
		return true;
	}
	return false;
}
//~ End Interact

//~ Begin Seats
FTransform AIDVehicle::GetDriverAttachmentTransform() const
{
	return GetMesh()->GetSocketTransform(GetDriverSeatData().AttachmentSocket, RTS_World);
}
//~ End Seats
