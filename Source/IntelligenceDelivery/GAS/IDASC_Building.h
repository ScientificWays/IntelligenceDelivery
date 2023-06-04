// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

//#include "Gameplay/Types_Gameplay.h"
#include "GAS/IDASC_Base.h"

#include "IDASC_Building.generated.h"

USTRUCT(BlueprintType)
struct FBuildingMontageData_Replicated
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Montage, EditAnywhere, BlueprintReadWrite)
	FBuildingMontageData MontageData;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	float TimeMul = 1.0f;

	UPROPERTY(Category = "Settings", EditAnywhere, BlueprintReadWrite)
	float StartTime = 0.0f;
};

/**
 * 
 */
UCLASS()
class INTELLIGENCEDELIVERY_API UIDASC_Building : public UIDASC_Base
{
	GENERATED_BODY()
	
public:

	UIDASC_Building();
	
//~ Begin Initialize
protected:
	void InitializeComponent() override; // UActorComponent
//~ End Initialize
	
//~ Begin Team
public:
	const FTeamIdentity& GetTeamIdentity() const override; // UIDASC_Base
//~ End Team
	
//~ Begin Replication
protected:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
//~ End Replication

//~ Begin AbilitySystemComponent
public:
	void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override; // UAbilitySystemComponent
//~ End AbilitySystemComponent
	
//~ Begin Animation
public:

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void TryPlayAnimation(const FBuildingMontageData_Replicated& InReplicatedData);

	UFUNCTION(Category = "Animation", BlueprintCallable)
	void TryStopAnimation(const FBuildingMontageData_Replicated& InReplicatedData, float InBlendOutTime = 0.25f);
	
protected:
	
	UFUNCTION(NetMulticast, Unreliable, BlueprintCosmetic)
	void MulticastPlayAnimation(const FBuildingMontageData_Replicated& InReplicatedData);

	UFUNCTION(NetMulticast, Unreliable, BlueprintCosmetic)
	void MulticastStopAnimation(const FBuildingMontageData_Replicated& InReplicatedData, float InBlendOutTime);
//~ End Animation
	
//~ Begin Firearm
public:
	virtual FVector GetShootLocation() const override; // UIDASC_Base
	virtual FRotator GetShootRotation() const override; // UIDASC_Base
	const FFirearmData& GetRelevantFirearmData() const override; // UIDASC_Base
	void GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) override; // UIDASC_Base
	void SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp) override; // UIDASC_Base
protected:

	UPROPERTY(Category = "Firearm", EditDefaultsOnly)
	FFirearmData FirearmData;
	
	UPROPERTY()
	int32 CurrentAmmo;
//~ End Firearm
	
//~ Begin Tracers
public:
	FVector GetTracerShootMuzzleFlashLocation() const override; // UIDASC_Base
//~ End Tracers

//~ Begin Cached
public:

	UPROPERTY(Category = "Cached", BlueprintReadOnly)
	class AIDBuilding* OwnerBuilding;
//~ End Cached
};
