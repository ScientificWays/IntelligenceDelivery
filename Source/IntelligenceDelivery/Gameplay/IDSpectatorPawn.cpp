// Scientific Ways

#include "Gameplay/IDSpectatorPawn.h"

AIDSpectatorPawn::AIDSpectatorPawn()
{

}

//~ Begin Input
void InitializeIDSpectatorPawnInputBindings() // Modified copy of InitializeDefaultPawnInputBindings()
{
	static bool bBindingsAdded = false;
	if (!bBindingsAdded)
	{
		bBindingsAdded = true;

		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveForward", EKeys::W, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveForward", EKeys::S, -1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveForward", EKeys::Up, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveForward", EKeys::Down, -1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveForward", EKeys::Gamepad_LeftY, 1.f));

		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveRight", EKeys::A, -1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveRight", EKeys::D, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveRight", EKeys::Gamepad_LeftX, 1.f));

		// HACK: Android controller bindings in ini files seem to not work
		//  Direct overrides here some to work
#if PLATFORM_ANDROID
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::Gamepad_LeftTriggerAxis, -0.5f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::Gamepad_RightTriggerAxis, 0.5f));
#else
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::Gamepad_LeftThumbstick, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::Gamepad_RightThumbstick, -1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::Gamepad_FaceButton_Bottom, 1.f));
		//UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::LeftControl, -1.f));
		//UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::SpaceBar, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::C, -1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::E, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_MoveUp", EKeys::Q, -1.f));
#endif

		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_TurnRate", EKeys::Gamepad_RightX, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_TurnRate", EKeys::Left, -1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_TurnRate", EKeys::Right, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_Turn", EKeys::MouseX, 1.f));

		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_LookUpRate", EKeys::Gamepad_RightY, 1.f));
		UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("IDSpectatorPawn_LookUp", EKeys::MouseY, -1.f));
	}
}

void AIDSpectatorPawn::SetupPlayerInputComponent(UInputComponent* InInputComponent) // APawn
{
	check(InInputComponent);
	InitializeIDSpectatorPawnInputBindings();

	InInputComponent->BindAxis(TEXT("IDSpectatorPawn_MoveForward"), this, &ADefaultPawn::MoveForward);
	InInputComponent->BindAxis(TEXT("IDSpectatorPawn_MoveRight"), this, &ADefaultPawn::MoveRight);
	InInputComponent->BindAxis(TEXT("IDSpectatorPawn_MoveUp"), this, &ADefaultPawn::MoveUp_World);
	InInputComponent->BindAxis(TEXT("IDSpectatorPawn_Turn"), this, &ADefaultPawn::AddControllerYawInput);
	InInputComponent->BindAxis(TEXT("IDSpectatorPawn_TurnRate"), this, &ADefaultPawn::TurnAtRate);
	InInputComponent->BindAxis(TEXT("IDSpectatorPawn_LookUp"), this, &ADefaultPawn::AddControllerPitchInput);
	InInputComponent->BindAxis(TEXT("IDSpectatorPawn_LookUpRate"), this, &ADefaultPawn::LookUpAtRate);
}
//~ End Input
