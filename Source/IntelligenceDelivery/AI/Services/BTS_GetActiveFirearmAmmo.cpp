// Scientific Ways

#include "AI/Services/BTS_GetActiveFirearmAmmo.h"

#include "AI/IDAIController.h"
#include "GAS/IDASC_Base.h"

UBTS_GetActiveFirearmAmmo::UBTS_GetActiveFirearmAmmo()
{
	NodeName = TEXT("Get active firearm ammo");

	OutMagazineAmmoKey.AllowNoneAsValue(true);
	OutMagazineAmmoKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutMagazineAmmoKey));

	OutMaxMagazineAmmoKey.AllowNoneAsValue(true);
	OutMaxMagazineAmmoKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutMaxMagazineAmmoKey));

	OutReserveAmmoKey.AllowNoneAsValue(true);
	OutReserveAmmoKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutReserveAmmoKey));

	OutMaxReserveAmmoKey.AllowNoneAsValue(true);
	OutMaxReserveAmmoKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, OutMaxReserveAmmoKey));
}

void UBTS_GetActiveFirearmAmmo::TickNode(UBehaviorTreeComponent& InOwnerTree, uint8* InNodeMemory, float InDeltaTime)
{
	if (AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerTree.GetAIOwner()))
	{
		if (UBlackboardComponent* OwnerBlackboardComponent = InOwnerTree.GetBlackboardComponent())
		{
			if (APawn* OwnerPawn = OwnerController->GetPawn())
			{
				if (UIDASC_Base* OwnerASC = Cast<UIDASC_Base>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerPawn)))
				{
					int32 OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo;
					OwnerASC->GetActiveFirearmAmmo(OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo);

					OwnerBlackboardComponent->SetValueAsInt(OutMagazineAmmoKey.SelectedKeyName, OutMagazineAmmo);

					OwnerBlackboardComponent->SetValueAsInt(OutMaxMagazineAmmoKey.SelectedKeyName, OutMaxMagazineAmmo);

					OwnerBlackboardComponent->SetValueAsInt(OutReserveAmmoKey.SelectedKeyName, OutReserveAmmo);

					OwnerBlackboardComponent->SetValueAsInt(OutMaxReserveAmmoKey.SelectedKeyName, OutMaxReserveAmmo);
				}
			}
		}
	}
	Super::TickNode(InOwnerTree, InNodeMemory, InDeltaTime);
}
