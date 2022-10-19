// Scientific Ways

#include "Mapping/MappingFunctionLibrary.h"

#include "Mapping/IDLevelActor.h"
#include "Mapping/MapPointSpawn.h"

void UMappingFunctionLibrary::GetMapActorsOfClass(const UObject* InWorldContextObject, TArray<AIDLevelActor*>& OutMapActorArray, TSubclassOf<AIDLevelActor> InMapActorClass, const bool bEnabledOnly)
{
	for (TActorIterator<AIDLevelActor> SampleMapActor(InWorldContextObject->GetWorld(), InMapActorClass); SampleMapActor; ++SampleMapActor)
	{
		if (bEnabledOnly && !SampleMapActor->IsEnabled())
		{
			continue;
		}
		OutMapActorArray.Add(*SampleMapActor);
	}
}

TArray<AIDLevelActor*> UMappingFunctionLibrary::FilterMapActorsByTagSet(const UObject* InWorldContextObject, const TArray<AIDLevelActor*>& InMapActorArray, const TSet<FName>& InTagSet, const bool bReturnAllInsteadOfNothing)
{
	TArray<AIDLevelActor*> OutMapActorArray;

	for (AIDLevelActor* SampleMapActor : InMapActorArray)
	{
		if (SampleMapActor->GetMapTagSet().Includes(InTagSet))
		{
			OutMapActorArray.Add(SampleMapActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutMapActorArray.Num() <= 0)
	{
		return InMapActorArray;
	}
	return OutMapActorArray;
}

TArray<AIDLevelActor*> UMappingFunctionLibrary::FilterMapActorsByDistance(const UObject* InWorldContextObject, const TArray<AIDLevelActor*>& InMapActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing)
{
	TArray<AIDLevelActor*> OutMapActorArray;

	const float RadiusMinSquared = InRadiusMin * InRadiusMin;

	const float RadiusMaxSquared = InRadiusMax * InRadiusMax;

	for (AIDLevelActor* SampleMapActor : InMapActorArray)
	{
		float SampleDistanceSquared = (InRadiusCenterLocation - SampleMapActor->GetActorLocation()).SizeSquared();

		if (RadiusMinSquared <= SampleDistanceSquared && SampleDistanceSquared <= RadiusMaxSquared)
		{
			OutMapActorArray.Add(SampleMapActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutMapActorArray.Num() <= 0)
	{
		return InMapActorArray;
	}
	return OutMapActorArray;
}

TArray<AIDLevelActor*> UMappingFunctionLibrary::FilterMapActorsByVisibility(const UObject* InWorldContextObject, const TArray<AIDLevelActor*>& InMapActorArray, const TArray<APawn*> InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing)
{
	TArray<AIDLevelActor*> OutMapActorArray;

	for (AIDLevelActor* SampleMapActor : InMapActorArray)
	{
		bool bVisible = false;

		for (APawn* SampleFilterPawn : InVisibilityFilterPawnArray)
		{
			if (AController* PawnController = SampleFilterPawn->GetController())
			{
				if (PawnController->LineOfSightTo(SampleMapActor))
				{
					bVisible = true;

					break;
				}
			}
		}
		if (!bVisible)
		{
			OutMapActorArray.Add(SampleMapActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutMapActorArray.Num() <= 0)
	{
		return InMapActorArray;
	}
	return OutMapActorArray;
}

void UMappingFunctionLibrary::TeleportCharacterToPointActor(ACharacter* InCharacter, class AIDLevelActor* InIDLevelActor)
{
	const FTransform& SpawnTransform = InIDLevelActor->GetActorTransform();

	InCharacter->TeleportTo(SpawnTransform.GetLocation(), SpawnTransform.Rotator(), false, true);

	InCharacter->GetController()->SetControlRotation(SpawnTransform.Rotator());

	InCharacter->AddActorWorldOffset({0.0f, 0.0f, InCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()});
}
