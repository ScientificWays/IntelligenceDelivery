// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDCustomBehavior_Base.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API UIDCustomBehavior_Base : public UObject
{
	GENERATED_BODY()
	
public:

	UIDCustomBehavior_Base();
	
//~ Begin Editor
protected:
#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& InContext) const override; // UObject
#endif
//~ End Editor

//~ Begin CustomBehavior
public:

	template<class T>
	static T* TryGetNewCustomBehaviorObject(UObject* InOuter, TSubclassOf<T> InClass)
	{
		if (InClass)
		{
			T* ClassDefaultObject = InClass->GetDefaultObject<T>();
			return ClassDefaultObject->bInstanced ? NewObject<T>(InOuter, InClass) : ClassDefaultObject;
		}
		else
		{
			return nullptr;
		}
	}

	UFUNCTION(Category = "CustomBehavior", BlueprintCallable, BlueprintPure, meta = (DisplayName = "TryGetNewCustomBehaviorObject", DeterminesOutputType = "InClass"))
	static class UIDCustomBehavior_Base* BP_TryGetNewCustomBehaviorObject(UObject* InOuter, TSubclassOf<UIDCustomBehavior_Base> InClass)
	{
		return TryGetNewCustomBehaviorObject(InOuter, InClass);
	}

	/* If true, new instance will be spawned for each user, so they can have individual state. */
	UPROPERTY(Category = "CustomBehavior", BlueprintReadOnly, EditDefaultsOnly)
	bool bInstanced;
//~ End CustomBehavior
};
