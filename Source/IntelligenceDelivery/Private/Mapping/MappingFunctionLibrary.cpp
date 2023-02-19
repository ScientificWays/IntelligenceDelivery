// Scientific Ways

#include "Mapping/MappingFunctionLibrary.h"

#include "Mapping/IDLevelActor.h"
#include "Mapping/MapPointSpawn.h"

void UMappingFunctionLibrary::GetLevelActorsOfClass(const UObject* InWorldContextObject, TArray<AIDLevelActor*>& OutLevelActorArray, TSubclassOf<AIDLevelActor> InLevelActorClass, const bool bEnabledOnly)
{
	for (TActorIterator<AIDLevelActor> SampleLevelActor(InWorldContextObject->GetWorld(), InLevelActorClass); SampleLevelActor; ++SampleLevelActor)
	{
		if (bEnabledOnly && !SampleLevelActor->IsEnabled())
		{
			continue;
		}
		OutLevelActorArray.Add(*SampleLevelActor);
	}
}

TArray<AIDLevelActor*> UMappingFunctionLibrary::FilterLevelActorsByTagSet(const UObject* InWorldContextObject, const TArray<AIDLevelActor*>& InLevelActorArray, const TSet<FName>& InTagSet, const bool bReturnAllInsteadOfNothing)
{
	TArray<AIDLevelActor*> OutLevelActorArray;

	for (AIDLevelActor* SampleLevelActor : InLevelActorArray)
	{
		if (SampleLevelActor->GetMapTagSet().Includes(InTagSet))
		{
			OutLevelActorArray.Add(SampleLevelActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutLevelActorArray.Num() <= 0)
	{
		return InLevelActorArray;
	}
	return OutLevelActorArray;
}

TArray<AIDLevelActor*> UMappingFunctionLibrary::FilterLevelActorsByDistance(const UObject* InWorldContextObject, const TArray<AIDLevelActor*>& InLevelActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing)
{
	TArray<AIDLevelActor*> OutLevelActorArray;

	const float RadiusMinSquared = InRadiusMin * InRadiusMin;

	const float RadiusMaxSquared = InRadiusMax * InRadiusMax;

	for (AIDLevelActor* SampleLevelActor : InLevelActorArray)
	{
		float SampleDistanceSquared = (InRadiusCenterLocation - SampleLevelActor->GetActorLocation()).SizeSquared();

		if (RadiusMinSquared <= SampleDistanceSquared && SampleDistanceSquared <= RadiusMaxSquared)
		{
			OutLevelActorArray.Add(SampleLevelActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutLevelActorArray.Num() <= 0)
	{
		return InLevelActorArray;
	}
	return OutLevelActorArray;
}

TArray<AIDLevelActor*> UMappingFunctionLibrary::FilterLevelActorsByVisibility(const UObject* InWorldContextObject, const TArray<AIDLevelActor*>& InLevelActorArray, const TArray<APawn*> InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing)
{
	TArray<AIDLevelActor*> OutLevelActorArray;

	for (AIDLevelActor* SampleLevelActor : InLevelActorArray)
	{
		bool bVisible = false;

		for (APawn* SampleFilterPawn : InVisibilityFilterPawnArray)
		{
			if (AController* PawnController = SampleFilterPawn->GetController())
			{
				if (PawnController->LineOfSightTo(SampleLevelActor))
				{
					bVisible = true;

					break;
				}
			}
		}
		if (!bVisible)
		{
			OutLevelActorArray.Add(SampleLevelActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutLevelActorArray.Num() <= 0)
	{
		return InLevelActorArray;
	}
	return OutLevelActorArray;
}

void UMappingFunctionLibrary::TeleportCharacterToPointActor(ACharacter* InCharacter, class AIDLevelActor* InIDLevelActor)
{
	const FTransform& SpawnTransform = InIDLevelActor->GetActorTransform();

	InCharacter->TeleportTo(SpawnTransform.GetLocation(), SpawnTransform.Rotator(), false, true);

	InCharacter->GetController()->SetControlRotation(SpawnTransform.Rotator());

	InCharacter->AddActorWorldOffset({0.0f, 0.0f, InCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()});
}
