// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "IDLevelActor.generated.h"

/**
* 
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AIDLevelActor : public AActor
{
	GENERATED_BODY()
	
public:	

	AIDLevelActor(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize
	
//~ Begin Base
public:

	UFUNCTION(Category = "Base", BlueprintCallable)
	bool IsEnabled() const { return bEnabled; }
	
	UFUNCTION(Category = "Base", BlueprintCallable)
	const TSet<FName>& GetMapTagSet() const { return MapTagSet; }
	
	UFUNCTION(Category = "Base", BlueprintCallable, meta = (AutoCreateRefTerm = InMapTag))
	bool HasMapTag(const FName& InMapTag) const { return MapTagSet.Contains(InMapTag); }
	
	UFUNCTION(Category = "Base", BlueprintCallable, meta = (AutoCreateRefTerm = InMapTag))
	bool HasMapTagSet(const TSet<FName>& InMapTagSet) const { return MapTagSet.Includes(InMapTagSet); }

protected:
	virtual void OnEnable() { bEnabled = true; }
	virtual void OnDisable() { bEnabled = false; }

#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Base", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBillboardComponent> BillboardComponent;

	UPROPERTY(Category = "Base", VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UArrowComponent> ArrowComponent;
#endif // WITH_EDITORONLY_DATA

	UPROPERTY(Category = "Base", EditInstanceOnly)
	bool bEnabled;

	UPROPERTY(Category = "Base", EditInstanceOnly)
	TSet<FName> MapTagSet;
//~ End Base
};
