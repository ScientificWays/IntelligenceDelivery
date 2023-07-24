// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Framework/Types_Delegates.h"

#include "MappingActor_Base.generated.h"

/**
*	Base class for mapping actors
*	Allows integration with common mapping actor features such as searching, filtering using UMappingFunctionLibrary
*/
UCLASS(Abstract)
class INTELLIGENCEDELIVERY_API AMappingActor_Base : public AActor
{
	GENERATED_BODY()
	
public:	

	AMappingActor_Base(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());

//~ Begin Editor
#if WITH_EDITOR
protected:
	virtual void EditorReplacedActor(AActor* InOldActor) override; // AActor
#endif // WITH_EDITOR	
//~ End Editor

//~ Begin Initialize
protected:
	void PostInitializeComponents() override; // AActor
//~ End Initialize

//~ Begin Components
protected:
#if WITH_EDITORONLY_DATA
	UPROPERTY(Category = "Components", VisibleDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UBillboardComponent> BillboardComponent;

	UPROPERTY(Category = "Components", VisibleDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UArrowComponent> ArrowComponent;
#endif // WITH_EDITORONLY_DATA
//~ End Components

//~ Begin Common
public:

	UFUNCTION(Category = "Common", BlueprintCallable)
	bool IsEnabled() const { return bEnabled; }
	
	UFUNCTION(Category = "Common", BlueprintCallable)
	void SetEnabled(const bool bNewEnabled);
	
	//UFUNCTION(Category = "Common", BlueprintCallable)
	//const TSet<FName>& GetMapTagSet() const { return MapTagSet; }
	
	//UFUNCTION(Category = "Common", BlueprintCallable, meta = (AutoCreateRefTerm = InMapTag))
	//bool HasMapTag(const FName& InMapTag) const { return MapTagSet.Contains(InMapTag); }
	
	//UFUNCTION(Category = "Common", BlueprintCallable, meta = (AutoCreateRefTerm = InMapTag))
	//bool HasMapTagSet(const TSet<FName>& InMapTagSet) const { return MapTagSet.Includes(InMapTagSet); }
	
	UPROPERTY(Category = "Common", BlueprintAssignable, meta = (DisplayName = "On Enabled"))
	FDefaultEventSignature OnEnabledDelegate;
	
	UPROPERTY(Category = "Common", BlueprintAssignable, meta = (DisplayName = "On Disabled"))
	FDefaultEventSignature OnDisabledDelegate;
	
protected:
	virtual void OnEnable() { bEnabled = true; }
	virtual void OnDisable() { bEnabled = false; }

	UPROPERTY(Category = "Common", EditInstanceOnly)
	bool bEnabled;

	//UPROPERTY(Category = "Common", EditInstanceOnly)
	//TSet<FName> MapTagSet;
//~ End Common
};
