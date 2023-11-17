// Scientific Ways

#include "Animation/AnimationFunctionLibrary.h"

#include "Animation/IDAnimInstance_Weapon.h"
#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

#include "Assets/Inventory/WeaponDataAsset.h"

#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

//~ Begin Cached
const FName UAnimationFunctionLibrary::DefaultGroupName = FName(TEXT("DefaultGroup"));
//~ End Cached

//~ Begin StaticData
void UAnimationFunctionLibrary::SetCharacterStaticAnimationData(AIDCharacter_Base* InCharacter, const UWeaponDataAsset* InWeaponAsset)
{
	if (UIDAnimInstance_FirstPerson* FistPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
	{
		FistPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);

		if (InWeaponAsset)
		{
			FistPersonAnimInstance->SetStaticAnimationData(InWeaponAsset->FirstPersonStaticAnimationData);
		}
		else
		{
			FistPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_Weapon* FirstPersonWeaponAnimInstance = InCharacter->GetFirstPersonActiveWeaponAnimInstance())
	{
		FirstPersonWeaponAnimInstance->StopAllMontages(0.2f);

		if (InWeaponAsset)
		{
			FirstPersonWeaponAnimInstance->SetStaticAnimationData(InWeaponAsset->FirstPersonWeaponStaticAnimationData);
		}
		else
		{
			FirstPersonWeaponAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
	{
		ThirdPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);

		if (InWeaponAsset)
		{
			ThirdPersonAnimInstance->SetStaticAnimationData(InWeaponAsset->ThirdPersonStaticAnimationData);
		}
		else
		{
			ThirdPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_Weapon* ThirdPersonWeaponAnimInstance = InCharacter->GetThirdPersonActiveWeaponAnimInstance())
	{
		ThirdPersonWeaponAnimInstance->StopAllMontages(0.2f);

		if (InWeaponAsset)
		{
			ThirdPersonWeaponAnimInstance->SetStaticAnimationData(InWeaponAsset->ThirdPersonWeaponStaticAnimationData);
		}
		else
		{
			ThirdPersonWeaponAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
}

void UAnimationFunctionLibrary::SetCharacterDefaultStaticAnimationData(AIDCharacter_Base* InCharacter, const FFirstPersonStaticAnimationData& InFirstPersonStaticAnimationData, const FThirdPersonStaticAnimationData& InThirdPersonStaticAnimationData, const bool bInApplyDefaultStaticAnimationData)
{
	if (UIDAnimInstance_FirstPerson* FistPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
	{
		FistPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);
		FistPersonAnimInstance->SetDefaultStaticAnimationData(InFirstPersonStaticAnimationData);

		if (bInApplyDefaultStaticAnimationData)
		{
			FistPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
	{
		ThirdPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);
		ThirdPersonAnimInstance->SetDefaultStaticAnimationData(InThirdPersonStaticAnimationData);

		if (bInApplyDefaultStaticAnimationData)
		{
			ThirdPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
}

void UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(AIDCharacter_Base* InCharacter, const bool bInUseHolster, const float InBlendTime, const bool bInFirstPerson, const bool bInThirdPerson)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (bInFirstPerson)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->SetUseHolsterStaticAnimationData(bInUseHolster, InBlendTime);
		}
		if (UIDAnimInstance_Weapon* FirstPersonActiveWeaponAnimInstance = InCharacter->GetFirstPersonActiveWeaponAnimInstance())
		{
			FirstPersonActiveWeaponAnimInstance->SetUseHolsterStaticAnimationData(bInUseHolster, InBlendTime);
		}
	}
	if (bInThirdPerson)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->SetUseHolsterStaticAnimationData(bInUseHolster, InBlendTime);
		}
		if (UIDAnimInstance_Weapon* ThirdPersonActiveWeaponAnimInstance = InCharacter->GetThirdPersonActiveWeaponAnimInstance())
		{
			ThirdPersonActiveWeaponAnimInstance->SetUseHolsterStaticAnimationData(bInUseHolster, InBlendTime);
		}
	}
}

void UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(AIDCharacter_Base* InCharacter, const bool bInUseAlternative, const float InBlendTime, const bool bInFirstPerson, const bool bInThirdPerson)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (bInFirstPerson)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->SetUseAlternativeBasePose(bInUseAlternative, InBlendTime);
		}
		if (UIDAnimInstance_Weapon* FirstPersonActiveWeaponAnimInstance = InCharacter->GetFirstPersonActiveWeaponAnimInstance())
		{
			FirstPersonActiveWeaponAnimInstance->SetUseAlternativeBasePose(bInUseAlternative, InBlendTime);
		}
	}
	if (bInThirdPerson)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->SetUseAlternativeBasePose(bInUseAlternative, InBlendTime);
		}
		if (UIDAnimInstance_Weapon* ThirdPersonActiveWeaponAnimInstance = InCharacter->GetThirdPersonActiveWeaponAnimInstance())
		{
			ThirdPersonActiveWeaponAnimInstance->SetUseAlternativeBasePose(bInUseAlternative, InBlendTime);
		}
	}
}

void UAnimationFunctionLibrary::ToggleCharacterEnableIdleAnimation(AIDCharacter_Base* InCharacter, const bool bInEnable, const bool bInFirstPerson, const bool bInThirdPerson)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (bInFirstPerson)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->SetEnableIdleAnimation(bInEnable);
		}
		if (UIDAnimInstance_Weapon* FirstPersonActiveWeaponAnimInstance = InCharacter->GetFirstPersonActiveWeaponAnimInstance())
		{
			FirstPersonActiveWeaponAnimInstance->SetEnableIdleAnimation(bInEnable);
		}
	}
	if (bInThirdPerson)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->SetEnableIdleAnimation(bInEnable);
		}
		if (UIDAnimInstance_Weapon* ThirdPersonActiveWeaponAnimInstance = InCharacter->GetThirdPersonActiveWeaponAnimInstance())
		{
			ThirdPersonActiveWeaponAnimInstance->SetEnableIdleAnimation(bInEnable);
		}
	}
}
//~ End StaticData
