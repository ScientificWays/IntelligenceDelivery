// Scientific Ways

#include "GAS/IDASC_Building.h"

#include "Animation/IDAnimInstance_Building.h"

#include "Gameplay/IDBuilding.h"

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
void UIDASC_Building::InitializeComponent() // UActorComponent
{
	Super::InitializeComponent();
	SetLooseGameplayTagCount(FIDGameplayTags::Get().Effect_BlockAttack_Shove, 1);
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
const FText& UIDASC_Building::GetOwnerDisplayName() const
{
	return OwnerBuilding ? OwnerBuilding->GetBuildingDisplayName() : FText::GetEmpty();
}
//~ End Info

//~ Begin Attributes
void UIDASC_Building::OnHealthChanged(const FOnAttributeChangeData& InData) // UIDASC_Base
{
	Super::OnHealthChanged(InData);
	OwnerBuilding->OnHealthChanged(InData.NewValue);
}

void UIDASC_Building::OnMaxHealthChanged(const FOnAttributeChangeData& InData) // UIDASC_Base
{
	Super::OnMaxHealthChanged(InData);
	OwnerBuilding->OnMaxHealthChanged(InData.NewValue);
}
//~ End Attributes

//~ Begin AbilitySystemComponent
void UIDASC_Building::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	OwnerBuilding = Cast<AIDBuilding>(InAvatarActor);
	check(OwnerBuilding);
}
//~ End AbilitySystemComponent

//~ Begin Animation
void UIDASC_Building::PlayFirearmShootMontages_Local() // UIDASC_Base
{
	const FFirearmData& RelevantFirearmData = GetRelevantFirearmData();
	PlayBuildingMontages_Local({ RelevantFirearmData.ShootMontageData.ThirdPersonMontage });
}

void UIDASC_Building::PlayBuildingMontages_Replicated(const FBuildingMontageData& InMontageData, float InTimeMul, float InStartTime)
{
	NetMulticast_PlayBuildingMontages(InMontageData, InTimeMul, InStartTime);
}

void UIDASC_Building::PlayBuildingMontages_Local(const FBuildingMontageData& InMontageData, float InTimeMul, float InStartTime)
{
	if (InMontageData.MeshMontage)
	{
		if (UIDAnimInstance_Building* BuildingAnimInstance = OwnerBuilding->GetBuildingAnimInstance())
		{
			BuildingAnimInstance->Montage_Stop(InMontageData.MeshMontage->GetDefaultBlendOutTime(), InMontageData.MeshMontage);
			BuildingAnimInstance->Montage_Play(InMontageData.MeshMontage, 1.0f / InTimeMul, EMontagePlayReturnType::MontageLength, InStartTime, false);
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
	if (InMontageData.MeshMontage)
	{
		if (UIDAnimInstance_Building* BuildingAnimInstance = OwnerBuilding->GetBuildingAnimInstance())
		{
			BuildingAnimInstance->Montage_Stop(InBlendOutTime, InMontageData.MeshMontage);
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

const FFirearmData& UIDASC_Building::GetRelevantFirearmData() const // UIDASC_Base
{
	return Super::GetRelevantFirearmData();
}

void UIDASC_Building::GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) // UIDASC_Base
{
	OutMagazineAmmo = CurrentAmmo;
	OutMaxMagazineAmmo = StaticFirearmData.MaxMagazineAmmo;
	OutReserveAmmo = 0;
	OutMaxReserveAmmo = 0;
}

void UIDASC_Building::SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp) // UIDASC_Base
{
	CurrentAmmo = bMagazineOverride ? InMagazineAmmo : CurrentAmmo + InMagazineAmmo;

	if (bClamp)
	{
		CurrentAmmo = FMath::Clamp(CurrentAmmo, 0, StaticFirearmData.MaxMagazineAmmo);
	}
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
