// Scientific Ways

#include "GAS/Cues/IDGCN_Firearm_Shoot.h"

#include "Framework/Types_Framework.h"

#include "Framework/IDGameState.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"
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
		GameplayCueTag = FIDGameplayTags::Get().GameplayCue_Firearm_Shoot;
	}
}

//~ Begin Execute
bool UIDGCN_Firearm_Shoot::OnExecute_Implementation(AActor* InTarget, const FGameplayCueParameters& InParameters) const // UGameplayCueNotify_Static
{
	UIDASC_Character* CharacterASC = UIDAbilitySystemGlobals::GetCharacterASCFromActor(InTarget);
	const FFirearmData* FirearmData = CharacterASC->GetItemCacheBySlotType(ESlotType::Active).FirearmData;

	if (FirearmData == nullptr)
	{
		return false;
	}
	float RecoilScale = FirearmData->RecoilScale;

	if (CharacterASC->HasMatchingGameplayTag(FIDGameplayTags::Get().State_Aiming))
	{
		RecoilScale *= 0.5f;
	}
	CharacterASC->PlayCharacterMontages_Local(FirearmData->ShootMontageData, 1.0f, 0.0f, RecoilScale);

	int32 ProcessBulletFXValue = CVarProcessBulletFX.GetValueOnGameThread();

	if (ProcessBulletFXValue == 0 || (ProcessBulletFXValue == 1 && !CharacterASC->AbilityActorInfo->IsLocallyControlledPlayer()))
	{
		return false;
	}
	FVector TraceLocation = CharacterASC->GetShootLocation();
	FRotator TraceRotation = (InParameters.Location - TraceLocation).Rotation();

	TArray<FVector> TraceEndLocationArray;
	TArray<FHitResult> ImpactHitResultArray;
	UGameplayFunctionLibrary::SphereTraceAdvanced(
		this,
		false,
		false,
		TraceLocation,
		TraceRotation,
		TraceTypeQuery_Shoot,
		FTraceDebugData(),
		FirearmData->ShootBulletCount,
		FirearmData->BulletData.CaliberRadius,
		CharacterASC->GetCurrentFirearmSpread(true),
		FirearmData->ShootMaxRange,
		{ InTarget },
		TraceEndLocationArray,
		ImpactHitResultArray
	);

	if (AIDGameState* IDGameState = GetWorld()->GetGameState<AIDGameState>())
	{
		FVector ShootLocation = CharacterASC->GetTracerShootMuzzleFlashLocation();

		for (const FVector& SampleImpactLocation : TraceEndLocationArray)
		{
			IDGameState->Local_CreateBulletTracerFX(*FirearmData, ShootLocation, SampleImpactLocation);
		}
		for (const FHitResult& SampleHitResult : ImpactHitResultArray)
		{
			IDGameState->Local_CreateBulletImpactFX(*FirearmData, SampleHitResult);
		}
	}
	return false;
}
//~ End Execute
