// Scientific Ways

#include "Gameplay/IDVMC_Base.h"

#include "Gameplay/IDVehicle.h"

#include "Framework/IDGameState.h"

UIDVMC_Base::UIDVMC_Base()
{

}

//~ Begin Initialize
void UIDVMC_Base::OnRegister() // UObject
{
	Super::OnRegister();

	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		IDVehicleOwner = Cast<AIDVehicle>(PawnOwner);
		check(IDVehicleOwner);
	}
}

void UIDVMC_Base::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	//IDGameState = GetWorld()->GetGameState<AIDGameState>();
	//check(IDGameState);
}
//~ End Initialize
	
//~ Begin Tick
void UIDVMC_Base::TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InTickFunction) // UActorComponent
{
	Super::TickComponent(InDeltaSeconds, InTickType, InTickFunction);


}
//~ End Tick

//~ Begin Input
void UIDVMC_Base::SetDriverInput_Replicated(float InForwardValue, float InRightValue)
{
	if (InForwardValue != DriverInputForwardValue || InRightValue != DriverInputRightValue)
	{
		DriverInputForwardValue = InForwardValue;
		DriverInputRightValue = InRightValue;

		if (DriverInputForwardValue > 0.0f)
		{
			SetThrottleInput(DriverInputForwardValue);
			SetBrakeInput(0.0f);
		}
		else
		{
			SetThrottleInput(0.0f);
			SetBrakeInput(-DriverInputForwardValue);
		}
		SetSteeringInput(DriverInputRightValue);

		if (AActor* DriverActor = IDVehicleOwner->GetDriverActor())
		{
			if (DriverActor->GetLocalRole() == ENetRole::ROLE_AutonomousProxy)
			{
				Server_SetDriverInput(InForwardValue, InRightValue);
			}
		}
	}
}

void UIDVMC_Base::Server_SetDriverInput_Implementation(float InForwardValue, float InRightValue)
{
	UE_LOG(LogServer, Verbose, TEXT("%s UIDVMC_Base::Server_SetDriverInput_Implementation() Received driver input replication."), *IDVehicleOwner->GetName());
	SetDriverInput_Replicated(InForwardValue, InRightValue);
}

void UIDVMC_Base::SetHandbrakeInput_Replicated(bool bInEnabled)
{
	if (bInEnabled != GetHandbrakeInput())
	{
		SetHandbrakeInput(bInEnabled);

		if (AActor* DriverActor = IDVehicleOwner->GetDriverActor())
		{
			if (DriverActor->GetLocalRole() == ENetRole::ROLE_AutonomousProxy)
			{
				Server_SetHandbrakeInput(bInEnabled);
			}
		}
	}
}

void UIDVMC_Base::Server_SetHandbrakeInput_Implementation(bool bInEnabled)
{
	UE_LOG(LogServer, Verbose, TEXT("%s UIDVMC_Base::Server_SetHandbrakeInput_Implementation() Received handbrake input replication."), *IDVehicleOwner->GetName());
	SetHandbrakeInput_Replicated(bInEnabled);
}
//~ End Input
