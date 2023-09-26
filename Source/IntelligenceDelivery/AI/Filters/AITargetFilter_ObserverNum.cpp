// Scientific Ways

#include "AI/Filters/AITargetFilter_ObserverNum.h"

#include "AI/IDAIFunctionLibrary.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDAbilitySystemGlobals.h"

UAITargetFilter_ObserverNum::UAITargetFilter_ObserverNum()
{
	Cost = EFilterCost::Medium;
	bLeastOrMostObservers = false;
}

//~ Begin Filter
void UAITargetFilter_ObserverNum::FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const // UAITargetFilter_Base
{
	struct FObserverData
	{
		AActor* Actor;
		int32 ObserverNum;
	};
	TArray<FObserverData> ActorObserverDataArray;
	ActorObserverDataArray.Reserve(InOutActorArray.Num());

	for (AActor* SampleActor : InOutActorArray)
	{
		FObserverData Data = { SampleActor, UIDAIFunctionLibrary::GetActorObserversNumFromActorArray(SampleActor, InOutActorArray) };
		ActorObserverDataArray.Add(Data);
	}
	ActorObserverDataArray.Sort([this](const FObserverData& InFirst, const FObserverData& InSecond)
	{
		return bLeastOrMostObservers ? InFirst.ObserverNum < InSecond.ObserverNum : InFirst.ObserverNum > InSecond.ObserverNum;
	});
	check(ActorObserverDataArray.Num() == InOutActorArray.Num());

	for (int32 SampleIndex = 0; SampleIndex < ActorObserverDataArray.Num(); ++SampleIndex)
	{
		InOutActorArray[SampleIndex] = ActorObserverDataArray[SampleIndex].Actor;
	}
}
//~ End Filter
