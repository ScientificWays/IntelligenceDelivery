// Scientific Ways

#include "Interfaces/CharacterInterface.h"

#include "Gameplay/Characters/FirstPersonMeshComponent.h"

#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

//~ Begin Animation
UIDAnimInstance_FirstPerson* ICharacterInterface::GetFirstPersonAnimInstance() const
{
	return GetFirstPersonArms() ? Cast<UIDAnimInstance_FirstPerson>(GetFirstPersonArms()->GetAnimInstance()) : nullptr;
}

UIDAnimInstance_ThirdPerson* ICharacterInterface::GetThirdPersonAnimInstance() const
{
	return GetCharacterMesh() ? Cast<UIDAnimInstance_ThirdPerson>(GetCharacterMesh()->GetAnimInstance()) : nullptr;
}
//~ End Animation
