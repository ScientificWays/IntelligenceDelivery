// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/Volumes/IDTriggerVolume_Base.h"

#include "TriggerVolume_Team.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API ATriggerVolume_Team : public AIDTriggerVolume_Base
{
	GENERATED_BODY()
	
public:

	ATriggerVolume_Team();
	
//~ Begin Initialize
	void PostInitializeComponents() override; // AActor
	void BeginPlay() override; // AActor
//~ End Initialize
	
//~ Begin Trigger
public:

	UFUNCTION(Category = "Trigger", BlueprintCallable)
	bool CheckAllTeamMembersOverlap() const;
	
	UFUNCTION(Category = "Trigger", BlueprintCallable)
	bool CheckNoneTeamMembersOverlap() const;
	
	UPROPERTY(Category = "Trigger", EditAnywhere)
	TSet<FName> TargetTeamSet;
	
	UPROPERTY(Category = "Trigger", EditAnywhere)
	bool bCheckForAllTeamMembers;

	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On Team Member Begin Overlap"))
	FTeamInterfaceSignature OnTeamMemberBeginOverlapDelegate;
	
	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On Team Member End Overlap"))
	FTeamInterfaceSignature OnTeamMemberEndOverlapDelegate;
	
	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On All Team Members Overlap"))
	FDefaultEventSignature OnAllTeamMembersOverlapDelegate;
	
	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On None Team Members Overlap"))
	FDefaultEventSignature OnNoneTeamMembersOverlapDelegate;

protected:
	virtual void NotifyActorBeginOverlap(AActor* InOtherActor) override; // AActor
	virtual void NotifyActorEndOverlap(AActor* InOtherActor) override; // AActor
//~ End Trigger
};
