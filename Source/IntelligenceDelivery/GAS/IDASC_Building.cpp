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

//~ Begin Initialize
void UIDASC_Building::InitializeComponent() // UActorComponent
{
	Super::InitializeComponent();

	SetLooseGameplayTagCount(FIDGameplayTags::Get().Effect_BlockAttack_Shove, 1);

	CurrentAmmo = FirearmData.MaxMagazineAmmo;
}
//~ End Initialize

//~ Begin Team
const FTeamIdentity& UIDASC_Building::GetTeamIdentity() const
{
	check(OwnerBuilding);

	return OwnerBuilding->GetTeamIdentity();
}
//~ End Team

//~ Begin Replication
void UIDASC_Building::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	
}
//~ End Replication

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
void UIDASC_Building::TryPlayAnimation(const FBuildingMontageData_Replicated& InReplicatedData)
{
	MulticastPlayAnimation(InReplicatedData);
}

void UIDASC_Building::TryStopAnimation(const FBuildingMontageData_Replicated& InReplicatedData, float InBlendOutTime)
{
	MulticastStopAnimation(InReplicatedData, InBlendOutTime);
}

void UIDASC_Building::MulticastPlayAnimation_Implementation(const FBuildingMontageData_Replicated& InReplicatedData)
{
	check(!IsRunningDedicatedServer());

	const FBuildingMontageData& MontageData = InReplicatedData.MontageData;

	if (MontageData.MeshMontage)
	{
		if (UIDAnimInstance_Building* BuildingAnimInstance = OwnerBuilding->GetBuildingAnimInstance())
		{
			BuildingAnimInstance->Montage_Play(MontageData.MeshMontage, 1.0f / InReplicatedData.TimeMul, EMontagePlayReturnType::MontageLength, InReplicatedData.StartTime, false);
		}
	}
}

void UIDASC_Building::MulticastStopAnimation_Implementation(const FBuildingMontageData_Replicated& InReplicatedData, float InBlendOutTime)
{
	check(!IsRunningDedicatedServer());

	const FBuildingMontageData& MontageData = InReplicatedData.MontageData;

	if (MontageData.MeshMontage)
	{
		if (UIDAnimInstance_Building* BuildingAnimInstance = OwnerBuilding->GetBuildingAnimInstance())
		{
			BuildingAnimInstance->Montage_Stop(InBlendOutTime, MontageData.MeshMontage);
		}
	}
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
	return FirearmData;
}

void UIDASC_Building::GetActiveFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) // UIDASC_Base
{
	OutMagazineAmmo = CurrentAmmo;
	OutMaxMagazineAmmo = FirearmData.MaxMagazineAmmo;
	OutReserveAmmo = 0;
	OutMaxReserveAmmo = 0;
}

void UIDASC_Building::SetActiveFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo, const bool bClamp) // UIDASC_Base
{
	CurrentAmmo = bMagazineOverride ? InMagazineAmmo : CurrentAmmo + InMagazineAmmo;

	if (bClamp)
	{
		CurrentAmmo = FMath::Clamp(CurrentAmmo, 0, FirearmData.MaxMagazineAmmo);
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
