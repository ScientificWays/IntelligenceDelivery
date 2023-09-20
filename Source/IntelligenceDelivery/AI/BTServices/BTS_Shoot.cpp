// Scientific Ways

#include "AI/BTServices/BTS_Shoot.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameMode.h"

#include "Gameplay/Types_Gameplay.h"

#include "AI/IDAIController.h"
#include "GAS/IDASC_Base.h"

UBTS_Shoot::UBTS_Shoot()
{
	NodeName = "Shoot";

	TargetActorKey.AllowNoneAsValue(true);

	TargetLocationKey.AllowNoneAsValue(true);
}

void UBTS_Shoot::TickNode(UBehaviorTreeComponent& InOwnerComp, uint8* InNodeMemory, float InDeltaSeconds)
{
	if (!bEnabled)
	{
		Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
		return;
	}
	AIDAIController* OwnerController = Cast<AIDAIController>(InOwnerComp.GetAIOwner());

	if (OwnerController == nullptr)
	{
		Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
		return;
	}
	UBlackboardComponent* OwnerBlackboardComponent = InOwnerComp.GetBlackboardComponent();
	APawn* OwnerPawn = OwnerController->GetPawn();

	if (OwnerBlackboardComponent == nullptr || OwnerPawn == nullptr)
	{
		Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
		return;
	}
	UIDASC_Base* OwnerASC = Cast<UIDASC_Base>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwnerPawn));

	if (OwnerASC == nullptr)
	{
		Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
		return;
	}
	OwnerASC->ReleaseInputID(static_cast<int32>(EIDAbilityInputID::UsePrimary));

	int32 OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo;
	OwnerASC->GetActiveFirearmAmmo(OutMagazineAmmo, OutMaxMagazineAmmo, OutReserveAmmo, OutMaxReserveAmmo);

	if (bIgnoreHitsOnTeammates ? true : OwnerController->CanShoot())
	{
		FVector TargetLocation = OwnerBlackboardComponent->GetValueAsVector(TargetLocationKey.SelectedKeyName);

		if (AActor* TargetActor = Cast<AActor>(OwnerBlackboardComponent->GetValueAsObject(TargetActorKey.SelectedKeyName)))
		{
			TargetLocation = TargetActor->GetActorLocation();
		}
		if (ShootWhenTargetToTraceCloserThan < FMath::PointDistToLine(TargetLocation, OwnerController->GetControlRotation().Vector(), OwnerPawn->GetActorLocation()))
		{
			Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
			return;
		}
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
	Super::TickNode(InOwnerComp, InNodeMemory, InDeltaSeconds);
}
