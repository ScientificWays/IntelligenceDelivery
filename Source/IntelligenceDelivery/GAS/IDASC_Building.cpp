// Scientific Ways

#include "GAS/IDASC_Building.h"

#include "Animation/IDAnimInstance_Building.h"

#include "Assets/Inventory/FirearmDataAsset.h"

#include "Gameplay/IDBuilding.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "GAS/IDGameplayTags.h"
#include "GAS/IDAttributeSet_Building.h"

UIDASC_Building::UIDASC_Building()
{
	AttributeSetClass = UIDAttributeSet_Building::StaticClass();

	
}

//~ Begin Replication
void UIDASC_Building::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);


}
//~ End Replication

//~ Begin Initialize
void UIDASC_Building::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) // UAbilitySystemComponent
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	OwnerBuilding = Cast<AIDBuilding>(InAvatarActor ? InAvatarActor : InOwnerActor);
	check(OwnerBuilding);
}

void UIDASC_Building::InitializeComponent() // UActorComponent
{
	Super::InitializeComponent();
	OwnerBuilding = GetOwner<AIDBuilding>();
	SetLooseGameplayTagCount(FIDGameplayTags::Effect_BlockAttack_Shove, 1);
}

void UIDASC_Building::BeginPlay() // UActorComponent
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Team
const FTeamIdentity& UIDASC_Building::GetTeamIdentity() const
{
	check(OwnerBuilding);
	return OwnerBuilding->GetTeamIdentity();
}
//~ End Team

//~ Begin Info
//~ End Info

//~ Begin Attributes
void UIDASC_Building::OnHealthChanged(const FOnAttributeChangeData& InData) // UIDASC_Base
{
	Super::OnHealthChanged(InData);
	OwnerBuilding->OnHealthChanged(InData.OldValue, InData.NewValue);
}

void UIDASC_Building::OnMaxHealthChanged(const FOnAttributeChangeData& InData) // UIDASC_Base
{
	Super::OnMaxHealthChanged(InData);
	OwnerBuilding->OnMaxHealthChanged(InData.NewValue);
}
//~ End Attributes

//~ Begin Animation
void UIDASC_Building::PlayFirearmShootMontages_Local() // UIDASC_Base
{
	if (const UFirearmDataAsset* ActiveFirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>())
	{
		PlayBuildingMontages_Local({ ActiveFirearmAsset->ShootMontageData.ThirdPersonMontage });
	}
}

void UIDASC_Building::PlayBuildingMontages_Replicated(const FBuildingMontageData& InMontageData, float InStartTime, float InOverrideTimeMul)
{
	NetMulticast_PlayBuildingMontages(InMontageData, InOverrideTimeMul, InStartTime);
}

void UIDASC_Building::PlayBuildingMontages_Local(const FBuildingMontageData& InMontageData, float InStartTime, float InOverrideTimeMul)
{
	float TimeMul = InOverrideTimeMul > 0.0f ? InOverrideTimeMul : InMontageData.TimeMul;

	if (UAnimMontage* MeshMontage = InMontageData.MeshMontage)
	{
		if (UIDAnimInstance_Building* BuildingAnimInstance = OwnerBuilding->GetBuildingAnimInstance())
		{
			BuildingAnimInstance->Montage_Stop(MeshMontage->GetDefaultBlendOutTime(), MeshMontage);
			BuildingAnimInstance->Montage_Play(MeshMontage, 1.0f / TimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
		}
	}
}

void UIDASC_Building::NetMulticast_PlayBuildingMontages_Implementation(const FBuildingMontageData& InMontageData, float InTimeMul, float InStartTime)
{
	PlayBuildingMontages_Local(InMontageData, InTimeMul, InStartTime);
}

void UIDASC_Building::StopBuildingMontages_Replicated(const FBuildingMontageData& InMontageData, float InBlendOutTime)
{
	NetMulticast_StopBuildingMontages(InMontageData, InBlendOutTime);
}

void UIDASC_Building::StopBuildingMontages_Local(const FBuildingMontageData& InMontageData, float InBlendOutTime)
{
	if (UAnimMontage* MeshMontage = InMontageData.MeshMontage)
	{
		if (UIDAnimInstance_Building* BuildingAnimInstance = OwnerBuilding->GetBuildingAnimInstance())
		{
			BuildingAnimInstance->Montage_Stop(InBlendOutTime, MeshMontage);
		}
	}
}

void UIDASC_Building::NetMulticast_StopBuildingMontages_Implementation(const FBuildingMontageData& InMontageData, float InBlendOutTime)
{
	StopBuildingMontages_Local(InMontageData, InBlendOutTime);
}
//~ End Animation

//~ Begin Firearm
FVector UIDASC_Building::GetShootLocation() const // UIDASC_Base
{
	return OwnerBuilding ? GetTracerShootMuzzleFlashLocation() : Super::GetShootLocation();
}

FRotator UIDASC_Building::GetShootRotation() const // UIDASC_Base
{
	return OwnerBuilding ? OwnerBuilding->GetBaseAimRotation() : Super::GetShootRotation();
}
//~ End Firearm

//~ Begin Tracers
FVector UIDASC_Building::GetTracerShootMuzzleFlashLocation() const
{
	USkeletalMeshComponent* BuildingMesh = OwnerBuilding->GetMeshComponent();
	check(BuildingMesh);

	FVector MuzzleFlashLocation = BuildingMesh->GetSocketLocation(TEXT("MuzzleFlash"));
	return MuzzleFlashLocation;
}
//~ End Tracers
