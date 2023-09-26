// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "UObject/NoExportTypes.h"

#include "AITargetFilter_Base.generated.h"

/**
 * 
 */
UCLASS(Abstract, Const, EditInlineNew, Blueprintable)
class INTELLIGENCEDELIVERY_API UAITargetFilter_Base : public UObject
{
	GENERATED_BODY()
	
public:

	UAITargetFilter_Base();
	
//~ Begin Editor
#if WITH_EDITOR
	/**
	 * Allow each Target Filter to validate its own data. Any warnings/errors will immediately show up in the Editor.
	 * The default implementation ensures we only have a single type of any given class.
	 */
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& InContext) const override; // UObject
#endif
//~ End Editor

//~ Begin Filter
public:
	uint8 GetCostValue() const { return static_cast<uint8>(Cost); }
	virtual void InitializeFromAsset(UBehaviorTree& InTreeAsset);
	virtual void FilterActors(UBehaviorTreeComponent& InOwnerTree, TArray<AActor*>& InOutActorArray) const;
protected:

	enum EFilterCost : uint8
	{
		/** Linearly scaled reading, math operations. */
		Low,
		/** Exponentially scaled for actors number or processing data from multiple sources. */
		Medium,
		/** Really expensive calls (e.g. visibility traces, pathfinding).  */
		High
	};

	EFilterCost Cost;
//~ End Filter
};
