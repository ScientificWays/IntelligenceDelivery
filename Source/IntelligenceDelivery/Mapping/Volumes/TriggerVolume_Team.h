// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Mapping/Volumes/IDTriggerVolume_Base.h"

#include "TriggerVolume_Team.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTeamTriggerVolumeInterfaceSignature, ATriggerVolume_Team*, InTeamTriggerVolume, TScriptInterface<class ITeamInterface>, InTeamInterface);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTeamTriggerVolumeSignature, ATriggerVolume_Team*, InTeamTriggerVolume);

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

	UPROPERTY(Category = "Trigger", EditAnywhere)
	bool bDestroyAfterTeamMemberBeginOverlap;

	UPROPERTY(Category = "Trigger", EditAnywhere)
	bool bDestroyAfterTeamMemberEndOverlap;

	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On Team Member Begin Overlap"))
	FTeamTriggerVolumeInterfaceSignature OnTeamMemberBeginOverlapDelegate;
	
	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On Team Member End Overlap"))
	FTeamTriggerVolumeInterfaceSignature OnTeamMemberEndOverlapDelegate;
	
	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On All Team Members Overlap"))
	FTeamTriggerVolumeSignature OnAllTeamMembersOverlapDelegate;
	
	UPROPERTY(Category = "Trigger", BlueprintAssignable, meta = (DisplayName = "On None Team Members Overlap"))
	FTeamTriggerVolumeSignature OnNoneTeamMembersOverlapDelegate;

protected:
	virtual void NotifyActorBeginOverlap(AActor* InOtherActor) override; // AActor
	virtual void NotifyActorEndOverlap(AActor* InOtherActor) override; // AActor
//~ End Trigger
};
