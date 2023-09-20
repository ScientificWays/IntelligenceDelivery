// Scientific Ways

#include "Mapping/MappingFunctionLibrary.h"

#include "Gameplay/GameplayFunctionLibrary.h"

#include "Mapping/ItemSpawner.h"
#include "Mapping/MapPointSpawn.h"
#include "Mapping/MappingActor_Base.h"
#include "Mapping/DebugPointTeleport.h"

//~ Begin Filter
void UMappingFunctionLibrary::GetMappingActorsOfClass(const UObject* InWCO, TArray<AMappingActor_Base*>& OutMappingActorArray, TSubclassOf<AMappingActor_Base> InMappingActorClass, const bool bEnabledOnly)
{
	for (TActorIterator<AMappingActor_Base> SampleMappingActor(InWCO->GetWorld(), InMappingActorClass); SampleMappingActor; ++SampleMappingActor)
	{
		if (bEnabledOnly && !SampleMappingActor->IsEnabled())
		{
			continue;
		}
		OutMappingActorArray.Add(*SampleMappingActor);
	}
}

TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByTag(const UObject* InWCO, const TArray<AMappingActor_Base*>& InMappingActorArray, const FName& InTag, const bool bReturnAllInsteadOfNothing)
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

TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByDistance(const UObject* InWCO, const TArray<AMappingActor_Base*>& InMappingActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bReturnAllInsteadOfNothing)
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

TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByVisibility(const UObject* InWCO, const TArray<AMappingActor_Base*>& InMappingActorArray, const TArray<APawn*>& InVisibilityFilterPawnArray, const bool bReturnAllInsteadOfNothing)
{
	TArray<AMappingActor_Base*> OutMappingActorArray;

	for (AMappingActor_Base* SampleMappingActor : InMappingActorArray)
	{
		bool bVisible = false;

		for (APawn* SampleFilterPawn : InVisibilityFilterPawnArray)
		{
			if (UGameplayFunctionLibrary::CheckPawnHasLineOfSightTo(SampleFilterPawn, SampleMappingActor))
			{
				bVisible = true;
				break;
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
void UMappingFunctionLibrary::TeleportPawnsToDebugPointTeleportByLabel(const UObject* InWCO, const FName& InLabel, const TArray<APawn*>& InPawnArray)
{
	ADebugPointTeleport* TargetTeleport = nullptr;

	for (TActorIterator<ADebugPointTeleport> SampleTeleport(InWCO->GetWorld()); SampleTeleport; ++SampleTeleport)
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
		TeleportPawnToPointActor(InWCO, SamplePawn, TargetTeleport);
	}
}

void UMappingFunctionLibrary::TeleportPawnToPointActor(const UObject* InWCO, APawn* InPawn, AMappingActor_Base* InMappingActor)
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

//~ Begin Items
void UMappingFunctionLibrary::GetItemSpawnersInRadius(const UObject* InWCO, const FName& InItemName, const FVector& InLocation, float InRadius, TArray<AItemSpawner*>& OutItemSpawnerArray)
{
	OutItemSpawnerArray.Empty();

	TArray<AActor*> NearbyItemSpawnerArray;
	UKismetSystemLibrary::SphereOverlapActors(InWCO, InLocation, InRadius, {}, AItemSpawner::StaticClass(), {}, NearbyItemSpawnerArray);

	for (AActor* SampleItemSpawnerActor : NearbyItemSpawnerArray)
	{
		AItemSpawner* SampleItemSpawner = Cast<AItemSpawner>(SampleItemSpawnerActor);
		check(SampleItemSpawner);

		if (SampleItemSpawner->GetItemName() == InItemName)
		{
			OutItemSpawnerArray.Add(SampleItemSpawner);
		}
	}
}

AItemSpawner* UMappingFunctionLibrary::GetItemSpawnerFiltered(const UObject* InWCO, TSubclassOf<AItemSpawner> InFilterItemSpawnerClass, const bool bFindNearest, FItemSpawnerFilterData& InFilterData)
{
	if (InWCO == nullptr)
	{
		return nullptr;
	}
	float NearestDistanceSquared = FLT_MAX;
	AItemSpawner* FilteredItemSpawner = nullptr;
	for (TActorIterator<AItemSpawner> SampleItemSpawner(InWCO->GetWorld(), InFilterItemSpawnerClass ? *InFilterItemSpawnerClass : AItemSpawner::StaticClass()); SampleItemSpawner; ++SampleItemSpawner)
	{
		if (!SampleItemSpawner->IsEnabled())
		{
			continue;
		}
		float SampleDistanceSquared = bFindNearest ? (SampleItemSpawner->GetActorLocation() - InFilterData.Location).SizeSquared() : 0.0f;
		InFilterData.RadiusSquared = FMath::Min(InFilterData.RadiusSquared, NearestDistanceSquared);

		if (SampleItemSpawner->CheckPassesFilters(InFilterData))
		{
			FilteredItemSpawner = *SampleItemSpawner;

			if (bFindNearest)
			{
				NearestDistanceSquared = SampleDistanceSquared;
			}
			else
			{
				break;
			}
		}
	}
	return FilteredItemSpawner;
}
//~ End Items
