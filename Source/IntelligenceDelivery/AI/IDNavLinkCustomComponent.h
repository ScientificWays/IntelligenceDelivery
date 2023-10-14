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

public:

	UIDNavLinkCustomComponent();
	
//~ Begin Update
public:

	UFUNCTION(Category = "Update", BlueprintCallable, meta = (DisplayName = "SetLinkData", AutoCreateRefTerm = "InRelativeStart, InRelativeEnd"))
	void K2_SetLinkData(const FVector& InRelativeStart, const FVector& InRelativeEnd, ENavLinkDirection::Type InDirection);

	void SetMoveFinishedLink(FOnMoveFinishedLink const& InDelegate);

	//////////////////////////////////////////////////////////////////////////
	// Helper functions for setting delegates
	template<class UserClass>
	FORCEINLINE void SetMoveFinishedLink(UserClass* InTarget, typename FOnMoveFinishedLink::TMethodPtr<UserClass> InFunction)
	{
		SetMoveFinishedLink(FOnMoveFinishedLink::CreateUObject(InTarget, InFunction));
	}
	template<class UserClass>
	FORCEINLINE void SetMoveFinishedLink(UserClass* InTarget, typename FOnMoveFinishedLink::TConstMethodPtr<UserClass> InFunction)
	{
		SetMoveFinishedLink(FOnMoveFinishedLink::CreateUObject(InTarget, InFunction));
	}
protected:
	virtual bool OnLinkMoveStarted(UObject* InPathingAgent, const FVector& InDestinationPoint) override; // INavLinkCustomInterface
	virtual void OnLinkMoveFinished(UObject* InPathingAgent) override; // INavLinkCustomInterface

	FOnMoveFinishedLink OnMoveFinishedLink;
//~ End Update
};
