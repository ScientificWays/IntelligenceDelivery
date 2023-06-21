// Scientific Ways

#include "Animation/AnimationFunctionLibrary.h"

#include "Framework/IDGameState.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "Animation/IDAnimInstance_Item.h"
#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

//~ Begin Cached
const FName UAnimationFunctionLibrary::DefaultGroupName = FName(TEXT("DefaultGroup"));
//~ End Cached

//~ Begin StaticData
void UAnimationFunctionLibrary::SetCharacterStaticAnimationData(AIDCharacter_Base* InCharacter, const FName& InItemName)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	UWorld* World = InCharacter->GetWorld();

	if (World == nullptr)
	{
		return;
	}
	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();

	if (IDGameState == nullptr)
	{
		return;
	}
	FItemData* ItemData = nullptr;

	if (!InItemName.IsNone())
	{
		if (const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable)
		{
			ItemData = ItemDataTable->FindRow<FItemData>(InItemName, "UAnimationFunctionLibrary::SetCharacterStaticAnimationData() ItemData");
		}
		else
		{
			UE_LOG(LogGameplay, Error, TEXT("UAnimationFunctionLibrary::SetCharacterStaticAnimationData() ItemDataTable is not set in GameState!"));
		}
	}
	SetCharacterStaticAnimationData(InCharacter, ItemData);
}

void UAnimationFunctionLibrary::SetCharacterStaticAnimationData(AIDCharacter_Base* InCharacter, const FItemData* InItemData)
{
	if (UIDAnimInstance_FirstPerson* FistPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
	{
		FistPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);

		if (InItemData)
		{
			FistPersonAnimInstance->SetStaticAnimationData(InItemData->FirstPersonArmsStaticAnimationData);
		}
		else
		{
			FistPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
	{
		ThirdPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);

		if (InItemData)
		{
			ThirdPersonAnimInstance->SetStaticAnimationData(InItemData->ThirdPersonCharacterStaticAnimationData);
		}
		else
		{
			ThirdPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_Item* FirstPersonItemAnimInstance = InCharacter->GetFirstPersonActiveItemAnimInstance())
	{
		FirstPersonItemAnimInstance->StopAllMontages(0.2f);

		if (InItemData)
		{
			FirstPersonItemAnimInstance->SetStaticAnimationData(InItemData->FirstPersonItemStaticAnimationData);
		}
		else
		{
			FirstPersonItemAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_Item* ThirdPersonItemAnimInstance = InCharacter->GetThirdPersonActiveItemAnimInstance())
	{
		ThirdPersonItemAnimInstance->StopAllMontages(0.2f);

		if (InItemData)
		{
			ThirdPersonItemAnimInstance->SetStaticAnimationData(InItemData->ThirdPersonItemStaticAnimationData);
		}
		else
		{
			ThirdPersonItemAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
}

void UAnimationFunctionLibrary::SetCharacterDefaultStaticAnimationData(AIDCharacter_Base* InCharacter, const FFirstPersonStaticAnimationData& InFirstPersonStaticAnimationData, const FThirdPersonStaticAnimationData& InThirdPersonStaticAnimationData, const bool bApplyDefaultStaticAnimationData)
{
	if (UIDAnimInstance_FirstPerson* FistPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
	{
		FistPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);
		FistPersonAnimInstance->SetDefaultStaticAnimationData(InFirstPersonStaticAnimationData);

		if (bApplyDefaultStaticAnimationData)
		{
			FistPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
	if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
	{
		ThirdPersonAnimInstance->Montage_StopGroupByName(0.2f, DefaultGroupName);
		ThirdPersonAnimInstance->SetDefaultStaticAnimationData(InThirdPersonStaticAnimationData);

		if (bApplyDefaultStaticAnimationData)
		{
			ThirdPersonAnimInstance->ResetToDefaultStaticAnimationData();
		}
	}
}

void UAnimationFunctionLibrary::ToggleCharacterHolsterStaticAnimationData(AIDCharacter_Base* InCharacter, const bool bUseHolster, const float InBlendTime, const bool bFirstPerson, const bool bThirdPerson)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (bFirstPerson)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->SetUseHolsterStaticAnimationData(bUseHolster, InBlendTime);
		}
		if (UIDAnimInstance_Item* FirstPersonActiveItemAnimInstance = InCharacter->GetFirstPersonActiveItemAnimInstance())
		{
			FirstPersonActiveItemAnimInstance->SetUseHolsterStaticAnimationData(bUseHolster, InBlendTime);
		}
	}
	if (bThirdPerson)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->SetUseHolsterStaticAnimationData(bUseHolster, InBlendTime);
		}
		if (UIDAnimInstance_Item* ThirdPersonActiveItemAnimInstance = InCharacter->GetThirdPersonActiveItemAnimInstance())
		{
			ThirdPersonActiveItemAnimInstance->SetUseHolsterStaticAnimationData(bUseHolster, InBlendTime);
		}
	}
}

void UAnimationFunctionLibrary::ToggleCharacterAlternativeBasePose(AIDCharacter_Base* InCharacter, const bool bUseAlternative, const float InBlendTime, const bool bFirstPerson, const bool bThirdPerson)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (bFirstPerson)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->SetUseAlternativeBasePose(bUseAlternative, InBlendTime);
		}
		if (UIDAnimInstance_Item* FirstPersonActiveItemAnimInstance = InCharacter->GetFirstPersonActiveItemAnimInstance())
		{
			FirstPersonActiveItemAnimInstance->SetUseAlternativeBasePose(bUseAlternative, InBlendTime);
		}
	}
	if (bThirdPerson)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->SetUseAlternativeBasePose(bUseAlternative, InBlendTime);
		}
		if (UIDAnimInstance_Item* ThirdPersonActiveItemAnimInstance = InCharacter->GetThirdPersonActiveItemAnimInstance())
		{
			ThirdPersonActiveItemAnimInstance->SetUseAlternativeBasePose(bUseAlternative, InBlendTime);
		}
	}
}

void UAnimationFunctionLibrary::ToggleCharacterEnableIdleAnimation(AIDCharacter_Base* InCharacter, const bool bEnable, const bool bFirstPerson, const bool bThirdPerson)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (bFirstPerson)
	{
		if (UIDAnimInstance_FirstPerson* FirstPersonAnimInstance = InCharacter->GetFirstPersonAnimInstance())
		{
			FirstPersonAnimInstance->SetEnableIdleAnimation(bEnable);
		}
		if (UIDAnimInstance_Item* FirstPersonActiveItemAnimInstance = InCharacter->GetFirstPersonActiveItemAnimInstance())
		{
			FirstPersonActiveItemAnimInstance->SetEnableIdleAnimation(bEnable);
		}
	}
	if (bThirdPerson)
	{
		if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
		{
			ThirdPersonAnimInstance->SetEnableIdleAnimation(bEnable);
		}
		if (UIDAnimInstance_Item* ThirdPersonActiveItemAnimInstance = InCharacter->GetThirdPersonActiveItemAnimInstance())
		{
			ThirdPersonActiveItemAnimInstance->SetEnableIdleAnimation(bEnable);
		}
	}
}

/*void UAnimationFunctionLibrary::ToggleCharacterHideUpperBody(AIDCharacter_Base* InCharacter, const bool bHide)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = InCharacter->GetThirdPersonAnimInstance())
	{
		ThirdPersonAnimInstance->SetHideUpperBody(bHide);
	}
}*/
//~ End StaticData
