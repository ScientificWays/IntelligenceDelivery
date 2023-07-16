// Scientific Ways

#include "Mapping/MappingFunctionLibrary.h"

#include "Mapping/MapPointSpawn.h"
#include "Mapping/MappingActor_Base.h"
#include "Mapping/DebugPointTeleport.h"

//~ Begin Filter
void UMappingFunctionLibrary::GetMappingActorsOfClass(const UObject* InWorldContextObject, TArray<AMappingActor_Base*>& OutMappingActorArray, TSubclassOf<AMappingActor_Base> InMappingActorClass, const bool bEnabledOnly)
{
	for (TActorIterator<AMappingActor_Base> SampleMappingActor(InWorldContextObject->GetWorld(), InMappingActorClass); SampleMappingActor; ++SampleMappingActor)
	{
		if (bEnabledOnly && !SampleMappingActor->IsEnabled())
		{
			continue;
		}
		OutMappingActorArray.Add(*SampleMappingActor);
	}
}

/*TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByTagSet(const UObject* InWorldContextObject, const TArray<AMappingActor_Base*>& InMappingActorArray, const TSet<FName>& InTagSet, const bool bReturnAllInsteadOfNothing)
{
	TArray<AMappingActor_Base*> OutMappingActorArray;

	for (AMappingActor_Base* SampleMappingActor : InMappingActorArray)
	{
		if (SampleMappingActor->GetMapTagSet().Includes(InTagSet))
		{
			OutMappingActorArray.Add(SampleMappingActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutMappingActorArray.Num() <= 0)
	{
		return InMappingActorArray;
	}
	return OutMappingActorArray;
}*/

TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByTag(const UObject* InWorldContextObject, const TArray<AMappingActor_Base*>& InMappingActorArray, const FName& InTag, const bool bReturnAllInsteadOfNothing)
{
	TArray<AMappingActor_Base*> OutMappingActorArray;

	for (AMappingActor_Base* SampleMappingActor : InMappingActorArray)
	{
		if (SampleMappingActor->ActorHasTag(InTag))
		{
			OutMappingActorArray.Add(SampleMappingActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutMappingActorArray.Num() <= 0)
	{
		return InMappingActorArray;
	}
	return OutMappingActorArray;
}

TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByDistance(const UObject* InWorldContextObject, const TArray<AMappingActor_Base*>& InMappingActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing)
{
	TArray<AMappingActor_Base*> OutMappingActorArray;

	const float RadiusMinSquared = InRadiusMin * InRadiusMin;
	const float RadiusMaxSquared = InRadiusMax * InRadiusMax;

	for (AMappingActor_Base* SampleMappingActor : InMappingActorArray)
	{
		float SampleDistanceSquared = (InRadiusCenterLocation - SampleMappingActor->GetActorLocation()).SizeSquared();

		if (RadiusMinSquared <= SampleDistanceSquared && SampleDistanceSquared <= RadiusMaxSquared)
		{
			OutMappingActorArray.Add(SampleMappingActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutMappingActorArray.Num() <= 0)
	{
		return InMappingActorArray;
	}
	return OutMappingActorArray;
}

TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByVisibility(const UObject* InWorldContextObject, const TArray<AMappingActor_Base*>& InMappingActorArray, const TArray<APawn*> InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing)
{
	TArray<AMappingActor_Base*> OutMappingActorArray;

	for (AMappingActor_Base* SampleMappingActor : InMappingActorArray)
	{
		bool bVisible = false;

		for (APawn* SampleFilterPawn : InVisibilityFilterPawnArray)
		{
			if (AController* PawnController = SampleFilterPawn->GetController())
			{
				if (PawnController->LineOfSightTo(SampleMappingActor))
				{
					bVisible = true;

					break;
				}
			}
		}
		if (!bVisible)
		{
			OutMappingActorArray.Add(SampleMappingActor);
		}
	}
	if (bReturnAllInsteadOfNothing && OutMappingActorArray.Num() <= 0)
	{
		return InMappingActorArray;
	}
	return OutMappingActorArray;
}
//~ End Filter

//~ Begin Teleport
void UMappingFunctionLibrary::TeleportPawnsToDebugPointTeleportByLabel(const UObject* InWorldContextObject, const FName& InLabel, const TArray<APawn*>& InPawnArray)
{
	ADebugPointTeleport* TargetTeleport = nullptr;

	for (TActorIterator<ADebugPointTeleport> SampleTeleport(InWorldContextObject->GetWorld()); SampleTeleport; ++SampleTeleport)
	{
		if (SampleTeleport->GetTeleportDebugLabel() == InLabel)
		{
			TargetTeleport = *SampleTeleport;
			break;
		}
	}
	if (TargetTeleport == nullptr)
	{
		return;
	}
	for (APawn* SamplePawn : InPawnArray)
	{
		TeleportPawnToPointActor(InWorldContextObject, SamplePawn, TargetTeleport);
	}
}

void UMappingFunctionLibrary::TeleportPawnToPointActor(const UObject* InWorldContextObject, APawn* InPawn, AMappingActor_Base* InMappingActor)
{
	if (InMappingActor == nullptr)
	{
		return;
	}
	const FTransform& SpawnTransform = InMappingActor->GetActorTransform();
	InPawn->TeleportTo(SpawnTransform.GetLocation(), SpawnTransform.Rotator(), false, true);

	InPawn->GetController()->SetControlRotation(SpawnTransform.Rotator());
	//InCharacter->AddActorWorldOffset({0.0f, 0.0f, InCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()});
}
//~ End Teleport
