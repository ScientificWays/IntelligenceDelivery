// Scientific Ways

#include "Gameplay/AbilitySystem/IDASC_Building.h"

#include "Gameplay/IDBuilding.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Building.h"

#include "Animation/IDAnimInstance_Building.h"

UIDASC_Building::UIDASC_Building()
{
	AttributeSetClass = UIDAttributeSet_Building::StaticClass();
}

//~ Begin Initialize
void UIDASC_Building::InitializeComponent() // UActorComponent
{
	Super::InitializeComponent();

	SetLooseGameplayTagCount(FGameplayTag::RequestGameplayTag("Effect.BlockAttack.Shove"), 1);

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
void UIDASC_Building::GetShootLocationAndRotation(FVector& OutLocation, FRotator& OutRotation) // UIDASC_Base
{
	OutLocation = GetTracerShootMuzzleFlashLocation();

	OutRotation = OwnerController->GetControlRotation();
}

const FFirearmData& UIDASC_Building::GetRelevantFirearmData() const // UIDASC_Base
{
	return FirearmData;
}

void UIDASC_Building::GetRelevantFirearmAmmo(int32& OutMagazineAmmo, int32& OutMaxMagazineAmmo, int32& OutReserveAmmo, int32& OutMaxReserveAmmo) // UIDASC_Base
{
	OutMagazineAmmo = CurrentAmmo;
	OutMaxMagazineAmmo = FirearmData.MaxMagazineAmmo;
	OutReserveAmmo = 0;
	OutMaxReserveAmmo = 0;
}

void UIDASC_Building::SetRelevantFirearmAmmo(const bool bMagazineOverride, int32 InMagazineAmmo, const bool bReserveOverride, int32 InReserveAmmo) // UIDASC_Base
{
	CurrentAmmo = FMath::Clamp(bMagazineOverride ? InMagazineAmmo : CurrentAmmo + InMagazineAmmo, 0, FirearmData.MaxMagazineAmmo);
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
