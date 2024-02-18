// Scientific Ways

#include "GAS/Cues/IDGCN_Firearm_Shoot.h"

#include "Assets/Inventory/FirearmDataAsset.h"

#include "Framework/Types_Framework.h"

#include "Framework/IDGameState.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "GAS/IDASC_Base.h"
#include "GAS/IDGameplayTags.h"
#include "GAS/IDAbilitySystemGlobals.h"

#include "GameplayTagsManager.h"

static TAutoConsoleVariable<int32> CVarProcessBulletFX(
	TEXT("ProcessBulletFX"),
	2,
	TEXT("Process bullet tracers and hit impacts. 0 - do not process, 1 - process only local player, 2 - process all."),
	ECVF_SetByGameSetting
);

UIDGCN_Firearm_Shoot::UIDGCN_Firearm_Shoot()
{
	UGameplayTagsManager::Get().CallOrRegister_OnDoneAddingNativeTagsDelegate(FSimpleDelegate::CreateUObject(this, &ThisClass::DoneAddingNativeTags));
}

void UIDGCN_Firearm_Shoot::DoneAddingNativeTags()
{
	if (HasAnyFlags(RF_ClassDefaultObject))
	{
		GameplayCueTag = FIDGameplayTags::GameplayCue_Firearm_Shoot;
	}
}

//~ Begin Execute
bool UIDGCN_Firearm_Shoot::OnExecute_Implementation(AActor* InTarget, const FGameplayCueParameters& InParameters) const // UGameplayCueNotify_Static
{
	UIDASC_Base* BaseASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(InTarget);

	if (BaseASC == nullptr)
	{
		return false;
	}
	const UFirearmDataAsset* FirearmAsset = BaseASC->GetRelevantWeaponAsset_Template<UFirearmDataAsset>();
	float RecoilScale = FirearmAsset->RecoilScale;

	if (BaseASC->HasMatchingGameplayTag(FIDGameplayTags::State_Aiming))
	{
		RecoilScale *= 0.5f;
	}
	BaseASC->PlayFirearmShootMontages_Local();

	int32 ProcessBulletFXCVar = CVarProcessBulletFX.GetValueOnGameThread();
	if (ProcessBulletFXCVar == 0 || (ProcessBulletFXCVar == 1 && !BaseASC->AbilityActorInfo->IsLocallyControlledPlayer()) || FirearmAsset->ShootBulletNum <= 0)
	{
		return false;
	}
	FVector TraceLocation = BaseASC->GetShootLocation();
	FRotator TraceRotation = (InParameters.Location - TraceLocation).Rotation();

	TArray<FVector> TraceEndLocationArray;
	TArray<FHitResult> ImpactHitResultArray;
	UGameplayFunctionLibrary::SphereTraceAdvanced(
		this,
		/*bInMulti = */false,
		/*bInHitActorOnce = */false,
		TraceLocation,
		TraceRotation,
		TraceTypeQuery_Shoot,
		FTraceDebugData(),
		FirearmAsset->ShootBulletNum,
		FirearmAsset->BulletData.CaliberRadius,
		BaseASC->GetFirearmSpread(true),
		FirearmAsset->ShootMaxRange,
		{ InTarget },
		TraceEndLocationArray,
		ImpactHitResultArray
	);

	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		FVector ShootLocation = BaseASC->GetTracerShootMuzzleFlashLocation();

		for (const FVector& SampleImpactLocation : TraceEndLocationArray)
		{
			IDGameState->Local_CreateBulletTracerFX(FirearmAsset, ShootLocation, SampleImpactLocation);
		}
		for (const FHitResult& SampleHitResult : ImpactHitResultArray)
		{
			IDGameState->Local_CreateBulletImpactFX(FirearmAsset, SampleHitResult);
		}
	}
	return false;
}
//~ End Execute
