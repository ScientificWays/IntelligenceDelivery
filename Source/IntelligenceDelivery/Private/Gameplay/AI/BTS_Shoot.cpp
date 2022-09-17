// Scientific Ways

#include "Gameplay/AI/BTS_Shoot.h"

#include "Gameplay/GameplayTypes.h"
#include "Gameplay/AI/IDAIController.h"
#include "Gameplay/Characters/PlayableCharacter.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Interfaces/CharacterInterface.h"

UBTS_Shoot::UBTS_Shoot()
{
	NodeName = "Shoot";

	TargetActorKey.AllowNoneAsValue(true);
}

void UBTS_Shoot::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (!bEnabled) goto TickEnd;

	AAIController* OwnerController = InOwnerComp.GetAIOwner();

	if (OwnerController == nullptr)
	{
		goto TickEnd;
	}
	UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent();

	APawn* OwnerPawn = OwnerController->GetPawn();

	if (OwnerBlackboardComponent == nullptr || OwnerPawn == nullptr)
	{
		goto TickEnd;
	}
	UIDASC_Base* OwnerASC = Cast<UIDASC_Base>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerPawn));

	if (OwnerASC == nullptr)
	{
		goto TickEnd;
	}
	OwnerASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	int32 OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo;

	OwnerASC->GetRelevantFirearmAmmo(OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo);

	if (bIgnoreHitsOnTeammates ? true : Cast<AIDAIController>(OwnerController)->CanShoot())
	{
		AActor* TargetActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName));

		if (TargetActorKey.IsNone() || (TargetActor && ShootWhenTargetToTraceCloserThan > FMath::PointDistToLine(TargetActor->GetActorLocation(), OwnerController->GetControlRotation().Vector(), OwnerPawn->GetActorLocation())))
		{
			if (OutMagazineAmmo == 0)
			{
				OwnerASC->PressInputID(static_cast<int32>(EIDAbilityInputID::Reload));

				OwnerASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::Reload));
			}
			else
			{
				OwnerASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));
			}
		}
	}
TickEnd: Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
