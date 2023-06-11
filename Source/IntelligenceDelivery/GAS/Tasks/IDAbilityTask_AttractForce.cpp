// Scientific Ways

#include "GAS/Tasks/IDAbilityTask_AttractForce.h"

#include "Gameplay/Characters/IDCMC_Base.h"
#include "Gameplay/Characters/IDCharacter_Base.h"

UIDAbilityTask_AttractForce::UIDAbilityTask_AttractForce()
{
	bTickingTask = true;
	bSimulatedTask = true;
}

UIDAbilityTask_AttractForce* UIDAbilityTask_AttractForce::CharacterAttractForce(UGameplayAbility* InOwningAbility, class AIDCharacter_Base* InTargetCharacter, FVector InAttractLocation, float InForceScale, const bool bIgnoreMass, const bool bArriveCheck, float InArriveTolerance)
{
	UIDAbilityTask_AttractForce* OutTaskObject = NewAbilityTask<UIDAbilityTask_AttractForce>(InOwningAbility);

	OutTaskObject->TargetCharacter = InTargetCharacter;

	OutTaskObject->AttractLocation = InAttractLocation;
	OutTaskObject->ForceScale = InForceScale;
	OutTaskObject->bIgnoreMass = bIgnoreMass;

	OutTaskObject->bArriveCheck = bArriveCheck;
	OutTaskObject->ArriveTolerance = InArriveTolerance;

	return OutTaskObject;
}

//~ Begin Initialize
void UIDAbilityTask_AttractForce::Activate() // UGameplayTask
{
	Super::Activate();
}

void UIDAbilityTask_AttractForce::OnDestroy(bool bAbilityIsEnding) // UGameplayTask
{
	Super::OnDestroy(bAbilityIsEnding);
}
//~ End Initialize

//~ Begin Tick
void UIDAbilityTask_AttractForce::TickTask(float InDeltaTime) // UGameplayTask
{
	if (!TargetCharacter)
	{
		EndTask();

		return;
	}
	FVector CurrentLocation = TargetCharacter->GetActorLocation();

	if (bArriveCheck && CurrentLocation.Equals(AttractLocation, ArriveTolerance))
	{
		OnArrived.Broadcast();

		EndTask();
	}
	UIDCMC_Base* TargetCMC = TargetCharacter->GetBaseCMC();

	FVector FinalAddForce = AttractLocation - CurrentLocation;
	FinalAddForce.Normalize();

	FinalAddForce *= ForceScale;

	if (bIgnoreMass)
	{
		FinalAddForce *= TargetCMC->Mass;
	}
	TargetCMC->AddForce(FinalAddForce);
}
//~ End Tick
