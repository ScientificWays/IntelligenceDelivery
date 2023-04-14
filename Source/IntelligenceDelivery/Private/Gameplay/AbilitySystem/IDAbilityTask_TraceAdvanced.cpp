// Scientific Ways

#include "Gameplay/AbilitySystem/IDAbilityTask_TraceAdvanced.h"

UIDAbilityTask_TraceAdvanced* UIDAbilityTask_TraceAdvanced::TraceAdvanced(UGameplayAbility* InOwningAbility, bool bMulti, bool bHitActorOnce, FVector InStart, FRotator InBaseDirection, ETraceTypeQuery InTraceTypeQuery, const FTraceDebugData& InTraceDebugData, int32 InTraceNum, float InRadius, float InMaxSpread, float InMaxRange, const TArray<AActor*>& InActorFilter)
{
	UIDAbilityTask_TraceAdvanced* OutTaskObject = NewAbilityTask<UIDAbilityTask_TraceAdvanced>(InOwningAbility);

	OutTaskObject->bTraceMulti = bMulti;
	OutTaskObject->bHitActorOnce = bHitActorOnce;

	OutTaskObject->TraceStart = InStart;
	OutTaskObject->BaseDirection = InBaseDirection;

	OutTaskObject->TraceTypeQuery = InTraceTypeQuery;
	OutTaskObject->TraceDebugData = InTraceDebugData;

	OutTaskObject->TraceNum = InTraceNum;

	OutTaskObject->TraceRadius = InRadius;
	OutTaskObject->MaxSpread = InMaxSpread;
	OutTaskObject->MaxRange = InMaxRange;

	OutTaskObject->ActorFilter = InActorFilter;

	return OutTaskObject;
}

void UIDAbilityTask_TraceAdvanced::Activate()
{
	Super::Activate();

	for (int32 i = 0; i < TraceNum; ++i)
	{
		FVector OutHitLocation = FVector::ZeroVector;

		AActor* OutHitActor = nullptr;

		FRotator FinalDirection = BaseDirection;

		FinalDirection.Yaw += FMath::RandRange(-MaxSpread, MaxSpread);

		FinalDirection.Pitch += FMath::RandRange(-MaxSpread, MaxSpread);

		FVector TraceEnd = TraceStart + (FinalDirection.Vector() * MaxRange);

		if (bTraceMulti)
		{
			TArray<FHitResult> TraceHitResultArray;

			UKismetSystemLibrary::SphereTraceMulti(this, TraceStart, TraceEnd, TraceRadius, TraceTypeQuery, false, ActorFilter, TraceDebugData.DrawDebugType, TraceHitResultArray, false, TraceDebugData.TraceColor, TraceDebugData.TraceHitColor, TraceDebugData.DrawTime);

			TSet<AActor*> HitActorSet;

			for (const FHitResult& SampleHitResult : TraceHitResultArray)
			{
				if (bHitActorOnce)
				{
					bool bAlreadyInSet = false;

					HitActorSet.Add(SampleHitResult.GetActor(), &bAlreadyInSet);

					if (bAlreadyInSet)
					{
						continue;
					}
				}
				TraceResult.Broadcast(SampleHitResult);
			}
		}
		else
		{
			FHitResult TraceHitResult;

			if (UKismetSystemLibrary::SphereTraceSingle(this, TraceStart, TraceEnd, TraceRadius, TraceTypeQuery, false, ActorFilter, TraceDebugData.DrawDebugType, TraceHitResult, false, TraceDebugData.TraceColor, TraceDebugData.TraceHitColor, TraceDebugData.DrawTime))
			{
				TraceResult.Broadcast(TraceHitResult);
			}
		}
	}
	EndTask();
}

void UIDAbilityTask_TraceAdvanced::OnDestroy(bool bAbilityIsEnding)
{
	

	Super::OnDestroy(bAbilityIsEnding);
}
