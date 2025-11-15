// Scientific Ways

#include "GAS/IDASC_Base.h"

#include "Assets/Inventory/FirearmDataAsset.h"

#include "Framework/Analyst.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Gameplay/IDPreview.h"
#include "Gameplay/IDBuilding.h"
#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/IDDamageType_Melee.h"
#include "Gameplay/IDDamageType_Bullet.h"
#include "Gameplay/IDDamageType_Explosion.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/CustomBehavior/IDCustomBehavior_BaseASC.h"

#include "GAS/IDGA_Base.h"
#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"
#include "GAS/IDAttributeSet_Base.h"

FSpawnedFromPreviewActorsData FSpawnedFromPreviewActorsData::Invalid = FSpawnedFromPreviewActorsData();

UIDASC_Base::UIDASC_Base()
{
	AttributeSetClass = UIDAttributeSet_Base::StaticClass();
	ExplosionStumbleMinDuration = 0.4f;
}

//~ Begin Replication
void UIDASC_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(ThisClass, PreviewActor, ELifetimeCondition::COND_AutonomousOnly);
	DOREPLIFETIME_CONDITION(ThisClass, SpawnedFromPreviewActorsDataArray, ELifetimeCondition::COND_AutonomousOnly);
}
//~ End Replication

//~ Begin Initialize
void UIDASC_Base::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) // UAbilitySystemComponent
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	if (!InAvatarActor)
	{
		return;
	}
	OwnerPawn = Cast<APawn>(InAvatarActor);
	check(OwnerPawn);

	OwnerController = OwnerPawn->GetController();
	//check(OwnerController); // Invalid on InitializeComponent() -> InitAbilityActorInfo() call
}

void UIDASC_Base::DestroyActiveState() // UAbilitySystemComponent
{
	Super::DestroyActiveState();

	
}

void UIDASC_Base::OnPlayerControllerSet() // UAbilitySystemComponent
{
	Super::OnPlayerControllerSet();
	OwnerPlayerController = Cast<AIDPlayerController>(AbilityActorInfo->PlayerController);
}

void UIDASC_Base::InitializeComponent() // UActorComponent
{
	Super::InitializeComponent();
	

}

void UIDASC_Base::OnRegister() // UActorComponent
{
	Super::OnRegister();

	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		CustomBehavior = UIDCustomBehavior_Base::TryGetNewCustomBehaviorObject(this, CustomBehaviorClass);
		InitializedAttributeSet = GetOrCreateAttributeSubobject(AttributeSetClass);

		const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();
		check(AttributeSet);

		HealthChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
		MaxHealthChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxHealthAttribute()).AddUObject(this, &ThisClass::OnMaxHealthChanged);

		RegisterGameplayTagEvent(FIDGameplayTags::State_Stumbled, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnStumbledTagChanged);
		RegisterGameplayTagEvent(FIDGameplayTags::State_Captured, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnCapturedTagChanged);
		RegisterGameplayTagEvent(FIDGameplayTags::State_Invisible, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnInvisibleTagChanged);
	}
}

void UIDASC_Base::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	if (IsOwnerActorAuthoritative())
	{
		ApplySpawnEffect();
	}
}

bool UIDASC_Base::GetShouldTick() const // UGameplayTasksComponent
{
	return Super::GetShouldTick() || AbilityPostEndCooldownTimeLeftMap.Num() > 0;
}

void UIDASC_Base::TickComponent(float InDeltaSeconds, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction)
{
	Super::TickComponent(InDeltaSeconds, InTickType, InThisTickFunction);
	AbilityPostEndCooldownTick(InDeltaSeconds);
}
//~ End Initialize

//~ Begin Team
//~ End Team

//~ Begin Info
const FText& UIDASC_Base::GetOwnerPawnDisplayName() const
{
	if (IPawnInterface* OwnerPawnInterface = Cast<IPawnInterface>(OwnerPawn))
	{
		return OwnerPawnInterface->GetPawnDisplayName();
	}
	return FText::GetEmpty();
}

bool UIDASC_Base::IsAlive() const
{
	return !HasMatchingGameplayTag(FIDGameplayTags::State_Dead);
}
//~ End Info

//~ Begin GameplayCue
void UIDASC_Base::ExecuteIDGameplayCue(const FGameplayTag InGameplayCueTag, const FGameplayCueParameters& InGameplayCueParameters)
{
	if (IsOwnerActorAuthoritative())
	{
		NetMulticast_ExecuteIDGameplayCue(InGameplayCueTag, InGameplayCueParameters);
	}
	else
	{
		InvokeGameplayCueEvent(InGameplayCueTag, EGameplayCueEvent::Executed, InGameplayCueParameters);
	}
}

void UIDASC_Base::NetMulticast_ExecuteIDGameplayCue_Implementation(const FGameplayTag InGameplayCueTag, const FGameplayCueParameters& InGameplayCueParameters)
{
	InvokeGameplayCueEvent(InGameplayCueTag, EGameplayCueEvent::Executed, InGameplayCueParameters);
}
//~ End GameplayCue

//~ Begin Attributes
bool UIDASC_Base::IsFullHealth() const
{
	return CachedHealth == CachedMaxHealth;
}

void UIDASC_Base::AddHealth(float InHealth)
{
	if (IDGameState == nullptr)
	{
		return;
	}
	if (TSubclassOf<UGameplayEffect> AddHealthEffectClass = IDGameState->GetClassData().AddHealthEffectClass)
	{
		TryApplyGameplayEffectByClass(AddHealthEffectClass, -1.0f, InHealth);
	}
	else
	{
		UE_LOG(LogAbilitySystemComponent, Warning, TEXT("UIDASC_Base::AddHealth() AddHealthEffectClass == nullptr! Can't add health."));
	}
}

void UIDASC_Base::SetHealth(float InHealth)
{
	if (IDGameState == nullptr)
	{
		return;
	}
	if (TSubclassOf<UGameplayEffect> SetHealthEffectClass = IDGameState->GetClassData().SetHealthEffectClass)
	{
		TryApplyGameplayEffectByClass(SetHealthEffectClass, -1.0f, InHealth);
	}
	else
	{
		UE_LOG(LogAbilitySystemComponent, Warning, TEXT("UIDASC_Base::SetHealth() SetHealthEffectClass == nullptr! Can't set health."));
	}
}

void UIDASC_Base::OnHealthChanged(const FOnAttributeChangeData& InData)
{
	CachedHealth = InData.NewValue;
}

void UIDASC_Base::OnMaxHealthChanged(const FOnAttributeChangeData& InData)
{
	CachedMaxHealth = InData.NewValue;
}

void UIDASC_Base::ApplySpawnEffect()
{
	if (SpawnEffectClass)
	{
		TryApplyGameplayEffectByClass(SpawnEffectClass);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s UIDASC_Base::ApplySpawnEffect() Invalid SpawnEffectClass! Possibly OnZeroHealth() will be called."), *GetName()));
	}
}
//~ End Attributes

//~ Begin Tags
void UIDASC_Base::OnStumbledTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	if (InNewCount > 0)
	{
		auto TagContainer = FIDGameplayTags::Ability_CancelBy_Stumbled.GetTag().GetSingleTagContainer();
		CancelAbilities(&TagContainer);
	}
}

void UIDASC_Base::OnCapturedTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	if (InNewCount > 0)
	{
		auto TagContainer = FIDGameplayTags::Ability_CancelBy_Captured.GetTag().GetSingleTagContainer();
		CancelAbilities(&TagContainer);
	}
}

void UIDASC_Base::OnInvisibleTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateLocalInvisibleState();
}

void UIDASC_Base::UpdateLocalInvisibleState()
{
	const FGameplayTag& InvisibleTag = FIDGameplayTags::State_Invisible;
	const bool bHideActor = HasMatchingGameplayTag(InvisibleTag) && !OwnerPawn->IsLocallyViewed();

	UFrameworkFunctionLibrary::TryUpdateActorHiddenInGameSource(OwnerPawn, InvisibleTag.GetTagName(), bHideActor);
}
//~ End Tags

//~ Begin Weapons
const UWeaponDataAsset* UIDASC_Base::GetRelevantWeaponAsset() const
{
	if (CustomBehavior && CustomBehavior->IsGetRelevantWeaponAssetImplemented())
	{
		return CustomBehavior->BP_GetRelevantWeaponAsset(this);
	}
	return nullptr;
}
//~ End Weapons

//~ Begin Damage
bool UIDASC_Base::ReceiveDamage(float InDamage, const FReceiveDamageData& InData)
{
	check(IsOwnerActorAuthoritative());

	float DirectionYaw = InData.Direction.Rotation().Yaw;

	if (IDGameState == nullptr)
	{
		return 0.0f;
	}
	UAISense_Damage::ReportDamageEvent(this, OwnerPawn, InData.Source, InDamage, InData.HitResult.ImpactPoint, InData.Source->GetActorLocation());

	if (TryIgnoreDamage(InDamage, InData))
	{
		return false;
	}
	else if (TryBlockDamage(InDamage, InData))
	{
		OnDamageBlocked.Broadcast(InDamage, InData);
		PostBlockDamage(InDamage, InData);

		if (OwnerPlayerController)
		{
			OwnerPlayerController->Client_NotifyDirectionEvent(EDirectionEventType::BlockDamage, InDamage, DirectionYaw);
		}
		return false;
	}
	else if (TryEvadeDamage(InDamage, InData))
	{
		OnDamageEvaded.Broadcast(InDamage, InData);
		PostEvadeDamage(InDamage, InData);

		if (OwnerPlayerController)
		{
			OwnerPlayerController->Client_NotifyDirectionEvent(EDirectionEventType::EvadeDamage, InDamage, DirectionYaw);
		}
		return false;
	}
	else if (TryTakeDamage(InDamage, InData))
	{
		OnDamageTaken.Broadcast(InDamage, InData);
		PostTakeDamage(InDamage, InData);

		if (OwnerPlayerController)
		{
			OwnerPlayerController->Client_NotifyDirectionEvent(EDirectionEventType::TakeDamage, InDamage, DirectionYaw);
		}
		return true;
	}
	else
	{
		return false;
	}
}

bool UIDASC_Base::ShouldIgnoreAnyAttackFrom(AController* InInstigator) const
{
	if (InInstigator == nullptr || InInstigator == OwnerController)
	{
		return false;
	}
	if (IDGameState->ShouldIgnoreDamageFromFriendlyBots() && !InInstigator->IsPlayerController())
	{
		if (ITeamInterface* PawnTeamInterface = Cast<ITeamInterface>(OwnerPawn))
		{
			if (ITeamInterface* InstigatorTeamInterface = Cast<ITeamInterface>(InInstigator))
			{
				if (PawnTeamInterface->GetTeamName() == InstigatorTeamInterface->GetTeamName())
				{
					return true;
				}
			}
		}
	}
	if (HasMatchingGameplayTag(FIDGameplayTags::State_Captured))
	{
		if (ITeamInterface* PawnTeamInterface = Cast<ITeamInterface>(OwnerPawn))
		{
			if (ITeamInterface* InstigatorTeamInterface = Cast<ITeamInterface>(InInstigator))
			{
				if (PawnTeamInterface->GetTeamName() == InstigatorTeamInterface->GetTeamName())
				{
					return true;
				}
			}
		}
	}
	return false;
}

bool UIDASC_Base::TryIgnoreDamage(float& InOutAdjustedDamage, const FReceiveDamageData& InData)
{
	check(IsOwnerActorAuthoritative());

	if (HasMatchingGameplayTag(FIDGameplayTags::Effect_IgnoreAttack_Bullet) && InData.DamageTypeClass->IsChildOf(UIDDamageType_Bullet::StaticClass()))
	{
		return true;
	}
	else if (HasMatchingGameplayTag(FIDGameplayTags::Effect_IgnoreAttack_Melee) && InData.DamageTypeClass->IsChildOf(UIDDamageType_Melee::StaticClass()))
	{
		return true;
	}
	else if (ShouldIgnoreAnyAttackFrom(InData.Instigator))
	{
		return true;
	}
	return false;
}

bool UIDASC_Base::TryBlockDamage(float& InOutAdjustedDamage, const FReceiveDamageData& InData)
{
	check(IsOwnerActorAuthoritative());

	if (HasMatchingGameplayTag(FIDGameplayTags::Effect_BlockAttack_Bullet) && InData.DamageTypeClass->IsChildOf(UIDDamageType_Bullet::StaticClass()))
	{
		return true;
	}
	else if (HasMatchingGameplayTag(FIDGameplayTags::Effect_BlockAttack_Melee) && InData.DamageTypeClass->IsChildOf(UIDDamageType_Melee::StaticClass()))
	{
		return true;
	}
	return false;
}

bool UIDASC_Base::TryEvadeDamage(float& InOutAdjustedDamage, const FReceiveDamageData& InData)
{
	check(IsOwnerActorAuthoritative());

	const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();
	check(AttributeSet);

	float EvasionChance = 0.0f;

	if (InData.DamageTypeClass->IsChildOf(UIDDamageType_Bullet::StaticClass()))
	{
		EvasionChance = AttributeSet->GetBulletEvasionChance();
	}
	else if (InData.DamageTypeClass->IsChildOf(UIDDamageType_Melee::StaticClass()))
	{
		EvasionChance = AttributeSet->GetMeleeEvasionChance();
	}
	return FMath::FRand() <= EvasionChance;
}

bool UIDASC_Base::TryTakeDamage(float InDamage, const FReceiveDamageData& InData)
{
	check(IsOwnerActorAuthoritative());

	InDamage = AdjustIncomingDamage(InDamage, InData);

	if (InDamage <= 0.0f)
	{
		return false;
	}
	OwnerPawn->LastHitBy = InData.Instigator;
	LastHitByDamageType = InData.DamageTypeClass;

	if (UIDDamageType_Explosion* ExplosionDamageType = Cast<UIDDamageType_Explosion>(InData.DamageTypeClass.GetDefaultObject()))
	{
		if (ExplosionDamageType->StumbleEffectClass && ExplosionDamageType->DamageToStumbleDurationCurve)
		{
			float ExplosionStumbleDuration = ExplosionDamageType->DamageToStumbleDurationCurve->GetFloatValue(InDamage);
			if (ExplosionStumbleDuration >= ExplosionStumbleMinDuration)
			{
				TryApplyGameplayEffectByClass(ExplosionDamageType->StumbleEffectClass, ExplosionStumbleDuration);
			}
		}
	}
	if (TSubclassOf<UGameplayEffect> DamageEffectClass = IDGameState->GetClassData().DamageEffectClass)
	{
		FGameplayEffectContextHandle DamageEffectContext = MakeEffectContext();
		DamageEffectContext.AddSourceObject(this);
		DamageEffectContext.AddInstigator(InData.Instigator, InData.Source);

		float OldHealth = GetHealth();
		
		FGameplayEffectSpecHandle DamageEffectHandle = MakeOutgoingSpec(DamageEffectClass, 1.0f, DamageEffectContext);
		DamageEffectHandle.Data->SetSetByCallerMagnitude(FIDGameplayTags::SetByCaller_Magnitude, -InDamage);
		FActiveGameplayEffectHandle EffectHandle = ApplyGameplayEffectSpecToSelf(*DamageEffectHandle.Data.Get());

		if (EffectHandle.WasSuccessfullyApplied())
		{
			if (InDamage > OldHealth)
			{
				if (IPawnInterface* OwnerPawnInterface = Cast<IPawnInterface>(OwnerPawn))
				{
					OwnerPawnInterface->HandleZeroHealthDamageRemainder(InDamage - OldHealth, InData);
				}
			}
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		UE_LOG(LogAbilitySystemComponent, Log, TEXT("UIDASC_Base::TryTakeDamage() DamageEffectClass == nullptr! Can't apply damage."));
		return false;
	}
}

float UIDASC_Base::AdjustIncomingDamage(float InDamage, const FReceiveDamageData& InData) const
{
	bool bApplyBoneDamageMul = true;
	bool bApplyTeamDamageMul = true;

	if (CustomBehavior && CustomBehavior->IsAdjustIncomingDamageImplemented())
	{
		InDamage = CustomBehavior->BP_AdjustIncomingDamage(this, InDamage, InData, bApplyBoneDamageMul, bApplyTeamDamageMul);
	}
	if (bApplyBoneDamageMul && !InData.HitResult.BoneName.IsNone())
	{
		InDamage *= IDGameState->BP_GetBoneDamageMul(InData.HitResult.BoneName);
	}
	if (bApplyTeamDamageMul)
	{
		if (ITeamInterface* PawnTeamInterface = Cast<ITeamInterface>(OwnerPawn))
		{
			if (ITeamInterface* InstigatorTeamInterface = Cast<ITeamInterface>(InData.Instigator))
			{
				const FTeamIdentity& PawnTeam = PawnTeamInterface->GetTeamIdentity();
				const FTeamIdentity& InstigatorTeam = InstigatorTeamInterface->GetTeamIdentity();
				InDamage *= IDGameState->BP_GetTeamDamageMul(InstigatorTeam, PawnTeam);
			}
		}
	}
	return IDGameState->BP_AdjustIncomingDamage(OwnerPawn, InDamage, InData);
}
//~ End Damage

//~ Begin Shove
bool UIDASC_Base::ReceiveShove(float InDuration, const FReceiveShoveData& InData)
{
	check(IsOwnerActorAuthoritative());

	float DirectionYaw = InData.Direction.Rotation().Yaw;

	if (TryIgnoreShove(InDuration, InData))
	{
		return false;
	}
	else if (TryBlockShove(InDuration, InData))
	{
		OnShoveBlocked.Broadcast(InDuration, InData);
		PostBlockShove(InDuration, InData);

		if (OwnerPlayerController)
		{
			OwnerPlayerController->Client_NotifyDirectionEvent(EDirectionEventType::BlockShove, InDuration, DirectionYaw);
		}
		return false;
	}
	else if (TryEvadeShove(InDuration, InData))
	{
		OnShoveEvaded.Broadcast(InDuration, InData);
		PostEvadeShove(InDuration, InData);

		if (OwnerPlayerController)
		{
			OwnerPlayerController->Client_NotifyDirectionEvent(EDirectionEventType::EvadeShove, InDuration, DirectionYaw);
		}
		return false;
	}
	else if (TryTakeShove(InDuration, InData))
	{
		OnShoveTaken.Broadcast(InDuration, InData);
		PostTakeShove(InDuration, InData);

		if (OwnerPlayerController)
		{
			OwnerPlayerController->Client_NotifyDirectionEvent(EDirectionEventType::TakeShove, InDuration, DirectionYaw);
		}
		return true;
	}
	else
	{
		return false;
	}
}

bool UIDASC_Base::TryIgnoreShove(float& InOutAdjustedDuration, const FReceiveShoveData& InData)
{
	check(IsOwnerActorAuthoritative());

	if (HasMatchingGameplayTag(FIDGameplayTags::Effect_IgnoreAttack_Shove))
	{
		return true;
	}
	else if (InData.ShovingASC && ShouldIgnoreAnyAttackFrom(InData.ShovingASC->GetOwnerController()))
	{
		return true;
	}
	return false;
}

bool UIDASC_Base::TryBlockShove(float& InOutAdjustedDuration, const FReceiveShoveData& InData)
{
	check(IsOwnerActorAuthoritative());

	if (HasMatchingGameplayTag(FIDGameplayTags::Effect_BlockAttack_Shove))
	{
		return true;
	}
	return false;
}

bool UIDASC_Base::TryEvadeShove(float& InOutAdjustedDuration, const FReceiveShoveData& InData)
{
	check(IsOwnerActorAuthoritative());

	const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();
	check(AttributeSet);

	float ShoveEvasionChance = AttributeSet->GetShoveEvasionChance();
	return FMath::FRand() <= ShoveEvasionChance;
}

bool UIDASC_Base::TryTakeShove(float InDuration, const FReceiveShoveData& InData)
{
	check(IsOwnerActorAuthoritative());

	InDuration = AdjustIncomingStumbleDuration(InDuration, InData);

	if (InDuration <= 0.0f)
	{
		return false;
	}
	if (TryApplyGameplayEffectByClass(InData.StumbleEffectClass, InDuration).IsValid())
	{
		return true;
	}
	return false;
}

float UIDASC_Base::AdjustIncomingStumbleDuration(float InDuration, const FReceiveShoveData& InData) const
{
	if (CustomBehavior && CustomBehavior->IsAdjustIncomingStumbleDurationImplemented())
	{
		InDuration = CustomBehavior->BP_AdjustIncomingStumbleDuration(this, InDuration, InData);
	}
	return IDGameState->BP_AdjustIncomingStumbleDuration(OwnerPawn, InDuration, InData);
}
//~ End Shove

//~ Begin Animation
void UIDASC_Base::PlayFirearmShootMontages_Local()
{

}
//~ End Animation

//~ Begin Firearm
int32 UIDASC_Base::GetFirearmAmmo() const
{
	if (CustomBehavior && CustomBehavior->IsGetFirearmAmmoImplemented())
	{
		return CustomBehavior->BP_GetFirearmAmmo(this);
	}
	return 0;
}

int32 UIDASC_Base::GetFirearmMaxAmmo() const
{
	if (CustomBehavior && CustomBehavior->IsGetFirearmMaxAmmoImplemented())
	{
		return CustomBehavior->BP_GetFirearmMaxAmmo(this);
	}
	const UFirearmDataAsset* RelevantFirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>();
	return RelevantFirearmAsset ? RelevantFirearmAsset->MagazineCapacity : 0.0f;
}

float UIDASC_Base::GetFirearmSpread(const bool bInWithLastTimeShootAdditive) const
{
	if (CustomBehavior && CustomBehavior->IsGetFirearmSpreadImplemented())
	{
		return CustomBehavior->BP_GetFirearmSpread(this, bInWithLastTimeShootAdditive);
	}
	const UFirearmDataAsset* RelevantFirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>();
	return RelevantFirearmAsset ? RelevantFirearmAsset->SpreadBase : 0.0f;
}

void UIDASC_Base::AddFirearmAmmo(int32 InAmmo, const bool bInOverride)
{
	if (CustomBehavior && CustomBehavior->IsAddFirearmAmmoImplemented())
	{
		CustomBehavior->BP_AddFirearmAmmo(this, InAmmo, bInOverride);
	}
}

bool UIDASC_Base::CanShoot() const
{
	return GetFirearmAmmo() > 0;
}

FVector UIDASC_Base::GetShootLocation() const
{
	return OwnerPawn ? OwnerPawn->GetPawnViewLocation() : FVector::ZeroVector;
}

FRotator UIDASC_Base::GetShootRotation() const
{
	return OwnerPawn ? OwnerPawn->GetBaseAimRotation() : FRotator::ZeroRotator;
}

void UIDASC_Base::HandlePostShoot()
{
	if (const UFirearmDataAsset* RelevantFirearmAsset = GetRelevantWeaponAsset_Template<UFirearmDataAsset>())
	{
		LastShootTime = GetWorld()->GetTimeSeconds();

		if (IsOwnerActorAuthoritative())
		{
			if (AAnalyst* Analyst = AAnalyst::GetAnalyst(this))
			{
				Analyst->HandleLoundEvent(OwnerPawn, ELoudEventType::Shoot, RelevantFirearmAsset->ShootLoudnessMultiplier);
			}
		}
		OnShootDelegate.Broadcast();
	}
}

void UIDASC_Base::HandleFirearmAmmoDepleted()
{
	OnFirearmAmmoDepletedDelegate.Broadcast();
}
//~ End Firearm

//~ Start Tracers
FVector UIDASC_Base::GetTracerShootMuzzleFlashLocation() const
{
	FVector MuzzleFlashLocation = GetAvatarActor() ? GetAvatarActor()->GetActorLocation() : FVector::ZeroVector;
	return MuzzleFlashLocation;
}

void UIDASC_Base::TryCreateTracerShootFX(const TArray<FVector>& InImpactPoints)
{
	MulticastTracerShootFX(InImpactPoints);
}

void UIDASC_Base::MulticastTracerShootFX_Implementation(const TArray<FVector>& InImpactPoints)
{
	//UGameplayFunctionLibrary::ClientCreateShootTracerFX(this, GetFirearmData(), GetTracerShootMuzzleFlashLocation(), InImpactPoints);
}
//~ End Tracers

//~ Begin Abilities
UGameplayAbility* UIDASC_Base::TryFindAbilityByClass(const TSubclassOf<UGameplayAbility> InClass) const
{
	if (InClass)
	{
		for (const FGameplayAbilitySpec& SampleSpec : GetActivatableAbilities())
		{
			if (SampleSpec.Ability->GetClass() == InClass)
			{
				TArray<UGameplayAbility*> AbilityArray;
				AppendAbilityInstancesOrCDO(SampleSpec, AbilityArray);

				if (AbilityArray.IsValidIndex(0))
				{
					return AbilityArray[0];
				}
			}
		}
	}
	return nullptr;
}

void UIDASC_Base::GetAbilitiesByInput(EIDAbilityInputID InInputID, TArray<UGameplayAbility*>& OutAbilityArray) const
{
	OutAbilityArray.Empty();

	for (const FGameplayAbilitySpec& SampleSpec : GetActivatableAbilities())
	{
		if (SampleSpec.InputID != static_cast<int32>(InInputID))
		{
			continue;
		}
		AppendAbilityInstancesOrCDO(SampleSpec, OutAbilityArray);
	}
}

void UIDASC_Base::SetInputAbilities(const EIDAbilityInputID InInputID, const TArray<TSubclassOf<UGameplayAbility>>& InClassArray)
{
	ClearAllAbilitiesWithInputID(static_cast<int32>(InInputID));
	
	for (const TSubclassOf<UGameplayAbility>& SampleClass : InClassArray)
	{
		AddInputAbility(InInputID, SampleClass);
	}
}

FGameplayAbilitySpecHandle UIDASC_Base::AddInputAbility(const EIDAbilityInputID InInputID, const TSubclassOf<UGameplayAbility> InClass)
{
	if (InClass)
	{
		FGameplayAbilitySpec AbilitySpec = BuildAbilitySpecFromClass(InClass, 1, static_cast<int32>(InInputID));
		return GiveAbility(AbilitySpec);
	}
	return FGameplayAbilitySpecHandle();
}

void UIDASC_Base::TryCancelAbilitiesByTag(const FGameplayTagContainer& InWithTags, const FGameplayTagContainer& InWithoutTags, UGameplayAbility* InIgnoreInstance)
{
	CancelAbilities(&InWithTags, &InWithoutTags, InIgnoreInstance);
}

bool UIDASC_Base::TryRemoveAbility(const FGameplayAbilitySpecHandle& InHandle)
{
	if (InHandle.IsValid())
	{
		ClearAbility(InHandle);

		return true;
	}
	return false;
}

float UIDASC_Base::GetAbilityPostEndCooldownTimeLeft(const UGameplayAbility* InAbilityCDO) const
{
	if (const float* CooldownPtr = AbilityPostEndCooldownTimeLeftMap.Find(InAbilityCDO))
	{
		return *CooldownPtr;
	}
	return 0.0f;
}

void UIDASC_Base::SetAbilityPostEndCooldownTime(const UGameplayAbility* InAbilityCDO, float InCooldown)
{
	check(InAbilityCDO->HasAnyFlags(RF_ClassDefaultObject));
	AbilityPostEndCooldownTimeLeftMap.Add(InAbilityCDO, InCooldown);
	UpdateShouldTick();
}

template<class T>
void UIDASC_Base::AppendAbilityInstancesOrCDO(const FGameplayAbilitySpec& InSpec, TArray<T*>& OutArray) const
{
	TArray<UGameplayAbility*> SampleInstanceArray = InSpec.GetAbilityInstances();

	if (SampleInstanceArray.Num())
	{
		for (UGameplayAbility* SampleInstance : SampleInstanceArray)
		{
			if (T* SampleAbility = Cast<T>(SampleInstance))
			{
				OutArray.Add(SampleAbility);
			}
		}
	}
	else
	{
		if (T* SampleAbilityCDO = Cast<T>(InSpec.Ability))
		{
			OutArray.Add(SampleAbilityCDO);
		}
	}
}

void UIDASC_Base::AbilityPostEndCooldownTick(float InDeltaSeconds)
{
	if (AbilityPostEndCooldownTimeLeftMap.Num() == 0)
	{
		UpdateShouldTick();
		return;
	}
	TMap<const UGameplayAbility*, float> AbilityPostEndCooldownTimeLeftMapCopy = AbilityPostEndCooldownTimeLeftMap;

	for (TPair<const UGameplayAbility*, float>& AbilityAndCooldownTimeLeft : AbilityPostEndCooldownTimeLeftMapCopy)
	{
		float& CooldownTimeLeft = *AbilityPostEndCooldownTimeLeftMap.Find(AbilityAndCooldownTimeLeft.Key);
		
		CooldownTimeLeft -= InDeltaSeconds;

		if (CooldownTimeLeft <= 0.0f)
		{
			AbilityPostEndCooldownTimeLeftMap.Remove(AbilityAndCooldownTimeLeft.Key);
		}
	}
}
//~ End Abilities

//~ Begin Effects
FActiveGameplayEffectHandle UIDASC_Base::TryApplyGameplayEffectByClass(TSubclassOf<UGameplayEffect> InClass, float InDuration, float InMagnitude, float InLevel)
{
	if (InClass == nullptr)
	{
		UE_LOG(LogAbilitySystemComponent, Warning, TEXT("UIDASC_Base::TryApplyGameplayEffectByClass() InClass == nullptr! Can't apply GameplayEffect by class."));
		return FActiveGameplayEffectHandle();
	}
	FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingSpec(InClass, InLevel, MakeEffectContext());

	if (InDuration > 0.0f)
	{
		EffectSpecHandle.Data->SetSetByCallerMagnitude(FIDGameplayTags::SetByCaller_Duration, InDuration);
	}
	EffectSpecHandle.Data->SetSetByCallerMagnitude(FIDGameplayTags::SetByCaller_Magnitude, InMagnitude);
	return ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data);
}

int32 UIDASC_Base::TryRemoveGameplayEffectByClass(TSubclassOf<UGameplayEffect> InClass, int32 InStacksToRemove)
{
	if (InClass == nullptr)
	{
		UE_LOG(LogAbilitySystemComponent, Warning, TEXT("UIDASC_Base::TryRemoveGameplayEffectByClass() InClass == nullptr! Can't remove GameplayEffect by class."));
		return 0;
	}
	FGameplayEffectQuery RemoveQuery = FGameplayEffectQuery();
	RemoveQuery.EffectDefinition = InClass;
	return RemoveActiveEffects(RemoveQuery, 1);
}
//~ End Effects

//~ Begin GhostMode
bool UIDASC_Base::IsInGhostMode() const
{
	return HasMatchingGameplayTag(FIDGameplayTags::State_Ghost);
}
//~ End GhostMode

//~ Begin Input
bool UIDASC_Base::IsInputIDPressed(int32 InInputID) const
{
	return PressedInputIDSet.Contains(InInputID);
}

bool UIDASC_Base::IsInputIDPressedByEnum(EIDAbilityInputID InInputID) const
{
	return PressedInputIDSet.Contains(static_cast<int32>(InInputID));
}

void UIDASC_Base::PressInputIDByEnum(EIDAbilityInputID InInputID)
{
	PressInputID(static_cast<int32>(InInputID));
}

void UIDASC_Base::ReleaseInputIDByEnum(EIDAbilityInputID InInputID)
{
	ReleaseInputID(static_cast<int32>(InInputID));
}

void UIDASC_Base::ForceReleaseAllInputs()
{
	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& SampleSpec : ActivatableAbilities.Items)
	{
		SampleSpec.InputPressed = false;
		if (SampleSpec.Ability && SampleSpec.IsActive())
		{
			if (SampleSpec.Ability->bReplicateInputDirectly && IsOwnerActorAuthoritative() == false)
			{
				ServerSetInputReleased(SampleSpec.Handle);
			}
			AbilitySpecInputReleased(SampleSpec);
			InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, SampleSpec.Handle, SampleSpec.Ability->GetCurrentActivationInfo().GetActivationPredictionKey());
		}
	}
}

bool UIDASC_Base::Server_SetInputPressedFromWaitInputTask_Validate(int32 InInputID)
{
	return true;
}

void UIDASC_Base::Server_SetInputPressedFromWaitInputTask_Implementation(int32 InInputID)
{
	AbilityLocalInputPressed(InInputID);
}

bool UIDASC_Base::Server_SetInputReleasedFromWaitInputTask_Validate(int32 InInputID)
{
	return true;
}

void UIDASC_Base::Server_SetInputReleasedFromWaitInputTask_Implementation(int32 InInputID)
{
	AbilityLocalInputReleased(InInputID);
}

void UIDASC_Base::AbilityLocalInputPressed(int32 InInputID) // UAbilitySystemComponent
{
	PressedInputIDSet.Add(InInputID);
	OnInputPressedDelegate.Broadcast(InInputID);

	if (InInputID == static_cast<int32>(EIDAbilityInputID::Reload))
	{
		auto TagContainer = FIDGameplayTags::Ability_CancelBy_ReloadInputPress.GetTag().GetSingleTagContainer();
		CancelAbilities(&TagContainer);
	}
	Super::AbilityLocalInputPressed(InInputID);
}

void UIDASC_Base::AbilityLocalInputReleased(int32 InInputID) // UAbilitySystemComponent
{
	PressedInputIDSet.Remove(InInputID);
	OnInputReleasedDelegate.Broadcast(InInputID);

	Super::AbilityLocalInputReleased(InInputID);
}
//~ End Input

//~ Begin Preview
bool UIDASC_Base::CanPlacePreviewActor() const
{
	return PreviewActor && PreviewActor->CanBePlaced();
}

bool UIDASC_Base::SpawnPreviewActor(TSubclassOf<AIDPreview> InPreviewActorClass, float InInitialYawOffset)
{
	check(IsOwnerActorAuthoritative());

	if (InPreviewActorClass)
	{
		DestroyPreviewActor();
		check(OwnerPawn && OwnerController);
		if (AIDPreview* SpawnedPreviewActor = GetWorld()->SpawnActorDeferred<AIDPreview>(InPreviewActorClass, OwnerPawn->GetActorTransform(), OwnerController->GetViewTarget(), OwnerPawn, ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
		{
			PreviewActor = SpawnedPreviewActor;
			PreviewActor->SetPreviewRotationOffset({ 0.0f, InInitialYawOffset, 0.0f });
			PreviewActor->FinishSpawning(FTransform(), true);
			return true;
		}
	}
	return false;
}

bool UIDASC_Base::DestroyPreviewActor()
{
	check(IsOwnerActorAuthoritative());

	if (PreviewActor)
	{
		PreviewActor->Destroy();
		PreviewActor = nullptr;
		return true;
	}
	return false;
}

const FSpawnedFromPreviewActorsData& UIDASC_Base::GetSpawnedFromPreviewActorsData(TSubclassOf<AActor> ForActorClass) const
{
	int32 DataIndex = SpawnedFromPreviewActorsDataArray.Find(FSpawnedFromPreviewActorsData(ForActorClass));

	if (SpawnedFromPreviewActorsDataArray.IsValidIndex(DataIndex))
	{
		return SpawnedFromPreviewActorsDataArray[DataIndex];
	}
	return FSpawnedFromPreviewActorsData::Invalid;
}

int32 UIDASC_Base::GetSpawnedFromPreviewActorsNum(TSubclassOf<AActor> ForActorClass) const
{
	return GetSpawnedFromPreviewActorsData(ForActorClass).ActorArray.Num();
}

void UIDASC_Base::RegisterSpawnedFromPreviewActor(AActor* InActor)
{
	check(IsOwnerActorAuthoritative());

	int32 ArrayIndex = SpawnedFromPreviewActorsDataArray.Contains(FSpawnedFromPreviewActorsData(InActor->GetClass()))
		? SpawnedFromPreviewActorsDataArray.Find(FSpawnedFromPreviewActorsData(InActor->GetClass()))
		: SpawnedFromPreviewActorsDataArray.AddUnique(FSpawnedFromPreviewActorsData(InActor->GetClass()));
	check(SpawnedFromPreviewActorsDataArray.IsValidIndex(ArrayIndex));

	SpawnedFromPreviewActorsDataArray[ArrayIndex].ActorArray.AddUnique(InActor);
	InActor->OnDestroyed.AddDynamic(this, &UIDASC_Base::UnRegisterSpawnedFromPreviewActor);
}

void UIDASC_Base::UnRegisterSpawnedFromPreviewActor(AActor* InActor)
{
	check(IsOwnerActorAuthoritative());

	int32 ArrayIndex = SpawnedFromPreviewActorsDataArray.Find(FSpawnedFromPreviewActorsData(InActor->GetClass()));

	if (SpawnedFromPreviewActorsDataArray.IsValidIndex(ArrayIndex))
	{
		InActor->OnDestroyed.RemoveDynamic(this, &UIDASC_Base::UnRegisterSpawnedFromPreviewActor);
		SpawnedFromPreviewActorsDataArray[ArrayIndex].ActorArray.Remove(InActor);

		if (SpawnedFromPreviewActorsDataArray[ArrayIndex].ActorArray.Num() <= 0)
		{
			SpawnedFromPreviewActorsDataArray.RemoveAtSwap(ArrayIndex);
		}
	}
}
//~ End Preview
