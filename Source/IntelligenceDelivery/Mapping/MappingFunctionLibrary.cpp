// Scientific Ways

#include "Mapping/MappingFunctionLibrary.h"

#include "Gameplay/GameplayFunctionLibrary.h"

#include "Mapping/ItemSpawner.h"
#include "Mapping/MapPointSpawn.h"
#include "Mapping/DebugPointTeleport.h"

#include "Interfaces/PercentageInterface.h"

//~ Begin Filter
TArray<AMappingActor_Base*> UMappingFunctionLibrary::GetMappingActorsOfClass(const UObject* InWCO, TSubclassOf<AMappingActor_Base> InMappingActorClass, const bool bEnabledOnly)
{
	if (!InWCO || !InWCO->GetWorld())
	{
		return TArray<AMappingActor_Base*>();
	}
	TArray<AMappingActor_Base*> OutMappingActorArray;

	for (TActorIterator<AMappingActor_Base> SampleMappingActor(InWCO->GetWorld(), InMappingActorClass); SampleMappingActor; ++SampleMappingActor)
	{
		if (bEnabledOnly && !SampleMappingActor->IsEnabled())
		{
			continue;
		}
		OutMappingActorArray.Add(*SampleMappingActor);
	}
	return OutMappingActorArray;
}

TArray<AMappingActor_Base*> UMappingFunctionLibrary::FilterMappingActorsByEnabledState(const TArray<AMappingActor_Base*>& InMappingActorArray, const bool bInEnabled, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	TArray<AMappingActor_Base*> OutMappingActorArray;

	for (AMappingActor_Base* SampleMappingActor : InMappingActorArray)
	{
		if (SampleMappingActor->IsEnabled())
		{
			OutMappingActorArray.Add(SampleMappingActor);
			if (bInReturnFirstValidActor)
			{
				return OutMappingActorArray;
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutMappingActorArray.Num() <= 0)
	{
		return InMappingActorArray;
	}
	return OutMappingActorArray;
}

TArray<AMapPointSpawn*> UMappingFunctionLibrary::FilterSpawnPointsByTeam(const TArray<AMapPointSpawn*>& InSpawnPointArray, const TSet<FName>& InTeamSet, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidSpawnPoint)
{
	TArray<AMapPointSpawn*> OutSpawnPointArray;

	for (AMapPointSpawn* SampleSpawnPoint : InSpawnPointArray)
	{
		if (SampleSpawnPoint->GetTeamSet().Includes(InTeamSet))
		{
			OutSpawnPointArray.Add(SampleSpawnPoint);
			if (bInReturnFirstValidSpawnPoint)
			{
				return OutSpawnPointArray;
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutSpawnPointArray.Num() <= 0)
	{
		return InSpawnPointArray;
	}
	return OutSpawnPointArray;
}

TArray<AActor*> UMappingFunctionLibrary::FilterActorsByTag(const TArray<AActor*>& InActorArray, const FName& InTag, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	TArray<AActor*> OutActorArray;

	for (AActor* SampleActor : InActorArray)
	{
		if (SampleActor->ActorHasTag(InTag))
		{
			OutActorArray.Add(SampleActor);
			if (bInReturnFirstValidActor)
			{
				return OutActorArray;
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
}

TArray<AActor*> UMappingFunctionLibrary::FilterActorsByDistance(const TArray<AActor*>& InActorArray, const FVector& InRadiusCenterLocation, const float InRadiusMin, const float InRadiusMax, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	TArray<AActor*> OutActorArray;

	const float RadiusMinSquared = InRadiusMin * InRadiusMin;
	const float RadiusMaxSquared = InRadiusMax * InRadiusMax;

	for (AActor* SampleActor : InActorArray)
	{
		float SampleDistanceSquared = (InRadiusCenterLocation - SampleActor->GetActorLocation()).SizeSquared();

		if (RadiusMinSquared <= SampleDistanceSquared && SampleDistanceSquared <= RadiusMaxSquared)
		{
			OutActorArray.Add(SampleActor);
			if (bInReturnFirstValidActor)
			{
				return OutActorArray;
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
}

TArray<AActor*> UMappingFunctionLibrary::FilterActorsByVisibility(const TArray<AActor*>& InActorArray, const TArray<APawn*>& InVisibilityFilterPawnArray, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	TArray<AActor*> OutActorArray;

	for (AActor* SampleActor : InActorArray)
	{
		bool bVisible = false;

		for (APawn* SampleFilterPawn : InVisibilityFilterPawnArray)
		{
			if (UGameplayFunctionLibrary::CheckPawnHasLineOfSightTo(SampleFilterPawn, SampleActor))
			{
				bVisible = true;
				break;
			}
		}
		if (!bVisible)
		{
			OutActorArray.Add(SampleActor);
			if (bInReturnFirstValidActor)
			{
				return OutActorArray;
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
}

TArray<AActor*> UMappingFunctionLibrary::FilterActorsByPercentage(const TArray<AActor*>& InActorArray, const float InPercetageMin, const float InPercetageMax, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	TArray<AActor*> OutActorArray;

	for (AActor* SampleActor : InActorArray)
	{
		if (SampleActor->Implements<UPercentageInterface>())
		{
			float SamplePercentageMin = IPercentageInterface::Execute_K2_GetPercentageMin(SampleActor);
			float SamplePercentageMax = IPercentageInterface::Execute_K2_GetPercentageMax(SampleActor);

			if (SamplePercentageMin > InPercetageMin)
			{
				continue;
			}
			if (SamplePercentageMax < InPercetageMax)
			{
				continue;
			}
			OutActorArray.Add(SampleActor);
			if (bInReturnFirstValidActor)
			{
				return OutActorArray;
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
}

TArray<AActor*> UMappingFunctionLibrary::FilterActorsByBoxOcclusion(const UObject* InWCO, const TArray<AActor*>& InActorArray, const FVector& InBoxHalfSize, const FVector& InRelativeOffset, const float InHeight, ETraceTypeQuery InTraceChannel, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor, EDrawDebugTrace::Type InDrawDebugType, float InDrawDebugTime)
{
	if (!InWCO/* || !InWCO->GetWorld()*/)
	{
		return TArray<AActor*>();
	}
	TArray<AActor*> OutActorArray;

	for (AActor* SampleActor : InActorArray)
	{
		FVector TraceStart = SampleActor->GetActorLocation() + SampleActor->GetActorRotation().RotateVector(InRelativeOffset);

		FHitResult HitResult;
		const bool bHit = UKismetSystemLibrary::BoxTraceSingle(InWCO, TraceStart + FVector(0.0f, 0.0f, 0.01f), TraceStart + FVector(0.0f, 0.0f, InHeight), InBoxHalfSize, SampleActor->GetActorRotation(), InTraceChannel, false, {SampleActor}, InDrawDebugType, HitResult, true, FLinearColor::Red, FLinearColor::Green, InDrawDebugTime);

		if (!bHit)
		{
			OutActorArray.Add(SampleActor);
			if (bInReturnFirstValidActor)
			{
				return OutActorArray;
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
}

TArray<AActor*> UMappingFunctionLibrary::FilterActorsByPathExistance(const UObject* InWCO, const TArray<AActor*>& InActorArray, const AAIController* ForController, const FVector& FromLocation, TEnumAsByte<EPathExistanceQueryType::Type> InPathQueryType, TSubclassOf<UNavigationQueryFilter> InFilterClass, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	if (!InWCO || !ForController || !InWCO->GetWorld())
	{
		return TArray<AActor*>();
	}
	TArray<AActor*> OutActorArray;

	if (UNavigationSystemV1* NavigationSystem = Cast<UNavigationSystemV1>(InWCO->GetWorld()->GetNavigationSystem()))
	{
		if (const ANavigationData* NavigationData = NavigationSystem->GetNavDataForProps(ForController->GetNavAgentPropertiesRef(), ForController->GetNavAgentLocation()))
		{
			FSharedConstNavQueryFilter QueryFilter = UNavigationQueryFilter::GetQueryFilter(*NavigationData, ForController, InFilterClass);

			for (AActor* SampleActor : InActorArray)
			{
				FVector ToLocation = SampleActor->GetActorLocation();
				bool bHasPath = false;
#if WITH_RECAST
				if (InPathQueryType == EPathExistanceQueryType::NavmeshRaycast2D)
				{
					const ARecastNavMesh* RecastNavMesh = Cast<const ARecastNavMesh>(NavigationData);
					bHasPath = RecastNavMesh && RecastNavMesh->IsSegmentOnNavmesh(FromLocation, ToLocation, QueryFilter);
				}
				else
#endif
				{
					EPathFindingMode::Type TestMode = (InPathQueryType == EPathExistanceQueryType::HierarchicalQuery) ? EPathFindingMode::Hierarchical : EPathFindingMode::Regular;
					bHasPath = NavigationSystem->TestPathSync(FPathFindingQuery(ForController, *NavigationData, FromLocation, ToLocation, QueryFilter), TestMode);
				}
				if (bHasPath)
				{
					OutActorArray.Add(SampleActor);
					if (bInReturnFirstValidActor)
					{
						return OutActorArray;
					}
				}
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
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

void UMappingFunctionLibrary::TeleportPawnToPointActor(const UObject* InWCO, APawn* InPawn, AActor* InActor)
{
	if (InActor == nullptr)
	{
		return;
	}
	const FTransform& SpawnTransform = InActor->GetActorTransform();
	InPawn->TeleportTo(SpawnTransform.GetLocation(), SpawnTransform.Rotator(), false, true);

	InPawn->GetController()->SetControlRotation(SpawnTransform.Rotator());
	//InCharacter->AddActorWorldOffset({0.0f, 0.0f, InCharacter->GetDefaultHalfHeight()});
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

AItemSpawner* UMappingFunctionLibrary::GetItemSpawnerFiltered(const UObject* InWCO, TSubclassOf<AItemSpawner> InFilterItemSpawnerClass, const bool bInFindNearest, FItemSpawnerFilterData& InFilterData)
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
		float SampleDistanceSquared = bInFindNearest ? (SampleItemSpawner->GetActorLocation() - InFilterData.Location).SizeSquared() : 0.0f;
		InFilterData.RadiusSquared = FMath::Min(InFilterData.RadiusSquared, NearestDistanceSquared);

		if (SampleItemSpawner->CheckPassesFilters(InFilterData))
		{
			FilteredItemSpawner = *SampleItemSpawner;
			if (bInFindNearest)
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
