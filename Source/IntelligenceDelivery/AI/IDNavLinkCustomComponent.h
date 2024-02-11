// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "NavLinkCustomComponent.h"

#include "IDNavLinkCustomComponent.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDNavLinkCustomComponent : public UNavLinkCustomComponent
{
	GENERATED_BODY()
	
	DECLARE_DELEGATE_TwoParams(FOnMoveFinishedLink, UIDNavLinkCustomComponent*, UObject*);
	DECLARE_DELEGATE_RetVal_TwoParams(bool, FLinkFilter, const UIDNavLinkCustomComponent*, const UObject*);

public:

	UIDNavLinkCustomComponent();
	
//~ Begin Update
public:

	UFUNCTION(Category = "Update", BlueprintCallable, meta = (DisplayName = "SetLinkData", AutoCreateRefTerm = "InRelativeStart, InRelativeEnd"))
	void BP_SetLinkData(const FVector& InRelativeStart, const FVector& InRelativeEnd, ENavLinkDirection::Type InDirection);

	void SetMoveFinishedLink(FOnMoveFinishedLink const& InDelegate);

	template<class UserClass>
	FORCEINLINE void SetMoveFinishedLink(UserClass* InTarget, typename FOnMoveFinishedLink::TMethodPtr<UserClass> InFunction)
	{
		SetMoveFinishedLink(FOnMoveFinishedLink::CreateUObject(InTarget, InFunction));
	}
protected:
	virtual bool OnLinkMoveStarted(UObject* InPathingAgent, const FVector& InDestinationPoint) override; // INavLinkCustomInterface
	virtual void OnLinkMoveFinished(UObject* InPathingAgent) override; // INavLinkCustomInterface

	FOnMoveFinishedLink OnMoveFinishedLink;
//~ End Update

//~ Begin Filter
public:
	void SetLinkFilter(FLinkFilter const& InDelegate);

	template<class UserClass>
	FORCEINLINE void SetLinkFilter(UserClass* InTarget, typename FLinkFilter::TConstMethodPtr<UserClass> InFunction)
	{
		SetLinkFilter(FLinkFilter::CreateUObject(InTarget, InFunction));
	}
protected:
	virtual bool IsLinkPathfindingAllowed(const UObject* InQuerier) const override; // INavLinkCustomInterface

	FLinkFilter LinkFilter;
//~ End Filter
};
