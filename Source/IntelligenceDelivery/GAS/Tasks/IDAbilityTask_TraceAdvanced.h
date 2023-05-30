// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Framework.h"

#include "IDAbilityTask_TraceAdvanced.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FIDTraceAdvancedSignature, const FHitResult&, InTraceHitResult);

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDAbilityTask_TraceAdvanced : public UAbilityTask
{
	GENERATED_BODY()

	UPROPERTY(BlueprintAssignable)
	FIDTraceAdvancedSignature TraceResult;

	UFUNCTION(BlueprintCallable, Category = "Ability | Tasks", meta = (HidePin = "InOwningAbility", DefaultToSelf = "InOwningAbility", AutoCreateRefTerm = "InTraceDebugData, InActorFilter", BlueprintInternalUseOnly = "true"))
	static UIDAbilityTask_TraceAdvanced* TraceAdvanced(UGameplayAbility* InOwningAbility, bool bMulti, bool bHitActorOnce, FVector InStart, FRotator InBaseDirection, ETraceTypeQuery InTraceTypeQuery, const FTraceDebugData& InTraceDebugData, int32 InTraceNum, float InRadius, float InMaxSpread, float InMaxRange, const TArray<AActor*>& InActorFilter);

//~ Begin Initialize
protected:
	virtual void Activate() override; // UGameplayTask
	virtual void OnDestroy(bool bAbilityIsEnding) override; // UGameplayTask
//~ End Initialize

//~ Begin Trace
	bool bTraceMulti;
	bool bHitActorOnce;

	FVector TraceStart;
	FRotator BaseDirection;

	ETraceTypeQuery TraceTypeQuery;
	FTraceDebugData TraceDebugData;

	int32 TraceNum;

	float TraceRadius;
	float MaxSpread;
	float MaxRange;

	TArray<AActor*> ActorFilter;
//~ End Trace
};
