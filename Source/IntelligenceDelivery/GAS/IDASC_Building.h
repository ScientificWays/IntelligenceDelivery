// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "GAS/IDASC_Base.h"

#include "IDASC_Building.generated.h"

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDASC_Building : public UIDASC_Base
{
	GENERATED_BODY()
	
public:

	UIDASC_Building();
	
//~ Begin Replication
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin Initialize
protected:
	void InitializeComponent() override; // UActorComponent
//~ End Initialize
	
//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // UIDASC_Base
//~ End Team
	
//~ Begin Info
public:
	virtual const FText& GetOwnerDisplayName() const override; // UIDASC_Base
//~ End Info

//~ Begin Attributes
protected:
	virtual void OnHealthChanged(const FOnAttributeChangeData& InData) override; // UIDASC_Base
	virtual void OnMaxHealthChanged(const FOnAttributeChangeData& InData) override; // UIDASC_Base
//~ End Attributes

//~ Begin AbilitySystemComponent
public:
	void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override; // UAbilitySystemComponent
//~ End AbilitySystemComponent
	
//~ Begin Animation
public:
	virtual void PlayFirearmShootMontages_Local() override; // UIDASC_Base

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void PlayBuildingMontages_Replicated(const FBuildingMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void PlayBuildingMontages_Local(const FBuildingMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f);
	
	UFUNCTION(Category = "Animation", BlueprintCallable, NetMulticast, UnReliable)
	void NetMulticast_PlayBuildingMontages(const FBuildingMontageData& InMontageData, float InTimeMul = 1.0f, float InStartTime = 0.0f);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void StopBuildingMontages_Replicated(const FBuildingMontageData& InMontageData, float InBlendOutTime = 0.25f);

	UFUNCTION(Category = "Animation", BlueprintCallable, BlueprintCosmetic)
	void StopBuildingMontages_Local(const FBuildingMontageData& InMontageData, float InBlendOutTime = 0.25f);
	
	UFUNCTION(Category = "Animation", BlueprintCallable, NetMulticast, UnReliable)
	void NetMulticast_StopBuildingMontages(const FBuildingMontageData& InMontageData, float InBlendOutTime = 0.25f);
//~ End Animation
	
//~ Begin Firearm
public:
	virtual FVector GetShootLocation() const override; // UIDASC_Base
	virtual FRotator GetShootRotation() const override; // UIDASC_Base
	virtual const FFirearmData& GetRelevantFirearmData() const override; // UIDASC_Base
	virtual void GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) override; // UIDASC_Base
	virtual void SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp) override; // UIDASC_Base
protected:

	UPROPERTY(Category = "Firearm", EditAnywhere, BlueprintReadWrite)
	int32 CurrentAmmo;
//~ End Firearm
	
//~ Begin Tracers
public:
	FVector GetTracerShootMuzzleFlashLocation() const override; // UIDASC_Base
//~ End Tracers

//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	TObjectPtr<class AIDBuilding> OwnerBuilding;
//~ End Cached
};
