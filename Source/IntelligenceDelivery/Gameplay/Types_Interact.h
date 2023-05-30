// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Interact.generated.h"

USTRUCT(BlueprintType)
struct FInteractData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	TObjectPtr<AActor> SourceActor = nullptr;

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	TObjectPtr<AActor> TargetActor = nullptr;

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	float StartTime = 0.0f;

	UPROPERTY(Category = "Interact", Transient, BlueprintReadOnly)
	float FinishTime = 0.0f;
};

namespace FDefaultInteractData
{
	const FInteractData Invalid = FInteractData();
}
