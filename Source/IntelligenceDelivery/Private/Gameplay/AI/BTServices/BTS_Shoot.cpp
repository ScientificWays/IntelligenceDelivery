// Scientific Ways

#include "Gameplay/AI/BTServices/BTS_Shoot.h"

#include "Framework/IDGameMode.h"
#include "Framework/Analyst.h"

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

	AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerComp.GetAIOwner());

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

	if (bIgnoreHitsOnTeammates ? true : OwnerController->CanShoot())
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
				FVector OwnerViewDirection = OwnerController->GetControlRotation().Vector();

				FVector OwnerViewLocation = OwnerPawn->GetPawnViewLocation();

				OwnerController->K2_SetFocalPoint(FRotator(FMath::RandRange(-RandomDeviationByPitch, RandomDeviationByPitch), FMath::RandRange(-RandomDeviationByYaw, RandomDeviationByYaw), 0.0f).RotateVector(OwnerViewDirection * 500.0f) + OwnerViewLocation);

				OwnerASC->PressInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

				if (AIDGameMode* IDGameMode = GetWorld()->GetAuthGameMode<AIDGameMode>())
				{
					if (AAnalyst* Analyst = IDGameMode->GetAnalyst())
					{
						TArray<AActor*> AllPawnActorArray;

						UGameplayStatics::GetAllActorsOfClass(GetWorld(), APawn::StaticClass(), AllPawnActorArray);

						FVector PawnActorLocation;

						FVector OwnerToPawnActorDirection;

						for (AActor* PawnActor : AllPawnActorArray)
						{
							PawnActorLocation = PawnActor->GetActorLocation();

							OwnerToPawnActorDirection = PawnActorLocation - OwnerViewDirection;

							OwnerToPawnActorDirection.Normalize();

							if (((OwnerToPawnActorDirection + OwnerViewDirection).Size() > 1.2f) // - Is PawnActor ahead?
							&& FMath::PointDistToLine(PawnActorLocation, OwnerViewDirection, OwnerViewLocation) < 400.0f)
							{
								if (OwnerController->IsEnemy(PawnActor->GetInstigatorController()))
								{
									Analyst->AddThreatenedPawn(PawnActor->GetInstigator());
								}
							}
						}
					}
				}
			}
		}
	}
TickEnd: Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
