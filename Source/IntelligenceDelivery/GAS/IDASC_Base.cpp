// Scientific Ways

#include "GAS/IDASC_Base.h"

#include "Framework/IDGameState.h"
#include "Framework/IDPlayerController.h"

#include "Gameplay/IDPreview.h"
#include "Gameplay/IDBuilding.h"
#include "Gameplay/Types_Gameplay.h"
#include "Gameplay/IDDamageType_Melee.h"
#include "Gameplay/IDDamageType_Bullet.h"
#include "Gameplay/GameplayFunctionLibrary.h"

#include "GAS/IDGA_Base.h"
#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"
#include "GAS/IDAttributeSet_Base.h"

UIDASC_Base::UIDASC_Base()
{
	AttributeSetClass = UIDAttributeSet_Base::StaticClass();

	StaticFirearmData = FDefaultFirearmData::None;
}

//~ Begin Replication
void UIDASC_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, PreviewActor);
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

	OwnerPlayerController = Cast<AIDPlayerController>(OwnerController);
}

void UIDASC_Base::DestroyActiveState() // UAbilitySystemComponent
{
	Super::DestroyActiveState();

	
}

void UIDASC_Base::OnPlayerControllerSet() // UAbilitySystemComponent
{
	Super::OnPlayerControllerSet();


}

void UIDASC_Base::OnRegister() // UActorComponent
{
	Super::OnRegister();

	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		InitializedAttributeSet = GetOrCreateAttributeSubobject(AttributeSetClass);

		const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();
		check(AttributeSet);

		HealthChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
		MaxHealthChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxHealthAttribute()).AddUObject(this, &ThisClass::OnMaxHealthChanged);

		RegisterGameplayTagEvent(FIDGameplayTags::Get().State_Invisible, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ThisClass::OnInvisibleTagChanged);
	}
}

void UIDASC_Base::BeginPlay() // UActorComponent
{
	Super::BeginPlay();

	IDGameState = GetWorld()->GetGameState<AIDGameState>();
	check(IDGameState);

	if (GetOwnerRole() == ENetRole::ROLE_Authority)
	{
		InitializeStaticAbilities();
	}
}

bool UIDASC_Base::GetShouldTick() const // UGameplayTasksComponent
{
	return Super::GetShouldTick() || AbilityPostEndCooldownTimeLeftMap.Num() > 0;
}

void UIDASC_Base::TickComponent(float InDeltaTime, ELevelTick InTickType, FActorComponentTickFunction* InThisTickFunction)
{
	Super::TickComponent(InDeltaTime, InTickType, InThisTickFunction);

	AbilityPostEndCooldownTick(InDeltaTime);
}
//~ End Initialize

//~ Begin Team
//~ End Team
	
//~ Begin GameplayCue
void UIDASC_Base::ExecuteIDGameplayCue(const FGameplayTag InGameplayCueTag, const FGameplayCueParameters& InGameplayCueParameters)
{
	if (GetOwnerRole() == ENetRole::ROLE_Authority)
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
void UIDASC_Base::OnHealthChanged(const FOnAttributeChangeData& InData)
{
	
}

void UIDASC_Base::OnMaxHealthChanged(const FOnAttributeChangeData& InData)
{

}

void UIDASC_Base::SetHealthAttribute(float InNewHealth)
{
	// TODO: apply effect which sets health to InNewHealth instead
	const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();
	check(AttributeSet);

	SetNumericAttributeBase(AttributeSet->GetHealthAttribute(), InNewHealth);
}
//~ End Attributes

//~ Begin Tags
void UIDASC_Base::OnInvisibleTagChanged(const FGameplayTag InCallbackTag, int32 InNewCount)
{
	UpdateLocalInvisibleState();
}

void UIDASC_Base::UpdateLocalInvisibleState()
{
	const FGameplayTag& InvisibleTag = FIDGameplayTags::Get().State_Invisible;

	if (GetGameplayTagCount(InvisibleTag) > 0)
	{
		EnablePawnHiddenInGameSource_Local(InvisibleTag.GetTagName());
	}
	else
	{
		DisablePawnHiddenInGameSource_Local(InvisibleTag.GetTagName());
	}
}
//~ End Tags

//~ Begin Damage
void UIDASC_Base::ReceiveDamage(float InDamage, const TSubclassOf<UDamageType>& InDamageTypeClass, AController* InInstigator, AActor* InSource)
{
	check(GetOwnerRole() == ENetRole::ROLE_Authority);

	const bool bBlocked = TryBlockDamage(InDamage, InDamageTypeClass, InInstigator, InSource);

	if (bBlocked)
	{
		OnDamageBlocked.Broadcast(InDamage, InDamageTypeClass, InInstigator, InSource);
	}
	else
	{
		FGameplayEffectContextHandle DamageEffectContext = MakeEffectContext();
		DamageEffectContext.AddSourceObject(this);
		DamageEffectContext.AddInstigator(InInstigator, InSource);

		FGameplayEffectSpecHandle DamageEffectHandle = MakeOutgoingSpec(IDGameState->GetClassData().DamageEffectClass, 1.0f, DamageEffectContext);
		DamageEffectHandle.Data->SetSetByCallerMagnitude(FIDGameplayTags::Get().SetByCaller_Damage, -InDamage);
		ApplyGameplayEffectSpecToSelf(*DamageEffectHandle.Data.Get());

		OnDamageTaken.Broadcast(InDamage, InDamageTypeClass, InInstigator, InSource);
	}
	PostReceiveDamage(bBlocked, InDamage, InDamageTypeClass, InInstigator, InSource);
}

bool UIDASC_Base::TryBlockDamage(float& InOutAdjustedDamage, const TSubclassOf<UDamageType>& InDamageTypeClass, AController* InInstigator, AActor* InSource)
{
	check(GetOwnerRole() == ENetRole::ROLE_Authority);

	if (HasMatchingGameplayTag(FIDGameplayTags::Get().Effect_BlockAttack_Bullet) && InDamageTypeClass == UIDDamageType_Bullet::StaticClass())
	{
		return true;
	}
	else if (HasMatchingGameplayTag(FIDGameplayTags::Get().Effect_BlockAttack_Melee) && InDamageTypeClass == UIDDamageType_Melee::StaticClass())
	{
		return true;
	}
	return false;
}
//~ End Damage

//~ Begin Shove
void UIDASC_Base::ReceiveShove(float InStumbleDuration, const TSubclassOf<UGameplayEffect>& InStumbleEffect, UIDASC_Character* InShovingASC)
{
	check(GetOwnerRole() == ENetRole::ROLE_Authority);

	const bool bBlocked = TryBlockShove(InStumbleDuration, InStumbleEffect, InShovingASC);

	if (bBlocked)
	{
		OnShoveBlocked.Broadcast(InStumbleDuration, InStumbleEffect, InShovingASC);
	}
	else
	{
		FGameplayEffectSpecHandle StumbleEffectHandle = MakeOutgoingSpec(InStumbleEffect, 1.0f, MakeEffectContext());
		StumbleEffectHandle.Data->SetSetByCallerMagnitude(FIDGameplayTags::Get().SetByCaller_Duration, InStumbleDuration);
		ApplyGameplayEffectSpecToSelf(*StumbleEffectHandle.Data, InShovingASC->GetPredictionKeyForNewAction());

		CancelAbilities(&FIDGameplayTags::Get().Ability_Cancel_StumbleReceive.GetSingleTagContainer());

		OnShoveReceived.Broadcast(InStumbleDuration, InStumbleEffect, InShovingASC);
	}
}

bool UIDASC_Base::TryBlockShove(float& InOutAdjustedDuration, const TSubclassOf<UGameplayEffect>& InStumbleEffect, UIDASC_Character* InShovingASC)
{
	check(GetOwnerRole() == ENetRole::ROLE_Authority);

	if (HasMatchingGameplayTag(FIDGameplayTags::Get().Effect_BlockAttack_Shove))
	{
		return true;
	}
	return false;
}
//~ End Shove

//~ Begin Animations
//~ End Animations

//~ Begin Firearm
FVector UIDASC_Base::GetShootLocation() const
{
	return OwnerPawn ? OwnerPawn->GetPawnViewLocation() : FVector::ZeroVector;
}

FRotator UIDASC_Base::GetShootRotation() const
{
	return OwnerPawn ? OwnerPawn->GetBaseAimRotation() : FRotator::ZeroRotator;
}

const FFirearmData& UIDASC_Base::GetRelevantFirearmData() const
{
	return StaticFirearmData;
}

float UIDASC_Base::GetCurrentFirearmSpread(const bool bWithLastTimeShootAdditive) const
{
	return GetRelevantFirearmData().SpreadBase;
}

void UIDASC_Base::OnShoot()
{
	LastFirearmShootTime = GetWorld()->GetTimeSeconds();

	OnShootDelegate.Broadcast();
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
	//UGameplayFunctionLibrary::ClientCreateShootTracerFX(this, GetRelevantFirearmData(), GetTracerShootMuzzleFlashLocation(), InImpactPoints);
}
//~ End Tracers

//~ Begin Abilities
void UIDASC_Base::GetAbilitiesByInput(EIDAbilityInputID InInputID, TArray<UIDGA_Base*>& OutAbilityArray) const
{
	//ABILITYLIST_SCOPE_LOCK();

	OutAbilityArray.Empty();

	for (const FGameplayAbilitySpec& SampleSpec : GetActivatableAbilities())
	{
		if (SampleSpec.InputID != static_cast<int32>(InInputID))
		{
			continue;
		}
		TArray<UGameplayAbility*> SampleInstanceArray = SampleSpec.GetAbilityInstances();

		if (SampleInstanceArray.Num())
		{
			for (UGameplayAbility* SampleInstance : SampleInstanceArray)
			{
				if (UIDGA_Base* SampleAbility = Cast<UIDGA_Base>(SampleInstance))
				{
					OutAbilityArray.Add(SampleAbility);
				}
			}
		}
		else
		{
			if (UIDGA_Base* SampleAbilityCDO = Cast<UIDGA_Base>(SampleSpec.Ability))
			{
				OutAbilityArray.Add(SampleAbilityCDO);
			}
		}
	}
}

void UIDASC_Base::SetInputAbilities(const EIDAbilityInputID InInputID, TArray<TSubclassOf<UGameplayAbility>> InAbilityArray)
{
	ClearAllAbilitiesWithInputID(static_cast<int32>(InInputID));
	
	for (TSubclassOf<UGameplayAbility>& SampleAbility : InAbilityArray)
	{
		AddInputAbility(InInputID, SampleAbility);
	}
}

FGameplayAbilitySpecHandle UIDASC_Base::AddInputAbility(const EIDAbilityInputID InInputID, TSubclassOf<UGameplayAbility> InAbilityClass)
{
	if (InAbilityClass)
	{
		FGameplayAbilitySpec AbilitySpec = BuildAbilitySpecFromClass(InAbilityClass, 1, static_cast<int32>(InInputID));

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

float UIDASC_Base::GetAbilityPostEndCooldownTimeLeft(const UIDGA_Base* InAbility) const
{
	if (const float* CooldownPtr = AbilityPostEndCooldownTimeLeftMap.Find(InAbility))
	{
		return *CooldownPtr;
	}
	return 0.0f;
}

void UIDASC_Base::SetAbilityPostEndCooldownTime(const UIDGA_Base* InAbility, float InCooldown)
{
	AbilityPostEndCooldownTimeLeftMap.Add(InAbility, InCooldown);

	UpdateShouldTick();
}

void UIDASC_Base::AbilityPostEndCooldownTick(float InDeltaTime)
{
	if (AbilityPostEndCooldownTimeLeftMap.Num() == 0)
	{
		UpdateShouldTick();
		return;
	}
	TMap<const UIDGA_Base*, float> AbilityPostEndCooldownTimeLeftMapCopy = AbilityPostEndCooldownTimeLeftMap;

	for (TPair<const UIDGA_Base*, float>& AbilityAndCooldownTimeLeft : AbilityPostEndCooldownTimeLeftMapCopy)
	{
		float& CooldownTimeLeft = *AbilityPostEndCooldownTimeLeftMap.Find(AbilityAndCooldownTimeLeft.Key);
		
		CooldownTimeLeft -= InDeltaTime;

		if (CooldownTimeLeft <= 0.0f)
		{
			AbilityPostEndCooldownTimeLeftMap.Remove(AbilityAndCooldownTimeLeft.Key);
		}
	}
}

void UIDASC_Base::InitializeStaticAbilities()
{
	TryRemoveAbility(UsePrimaryAbilityHandle);
	TryRemoveAbility(UseSecondaryAbilityHandle);
	TryRemoveAbility(ReloadAbilityHandle);

	UsePrimaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UsePrimary, StaticAbilityPrimary);
	UseSecondaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UseSecondary, StaticAbilitySecondary);
	ReloadAbilityHandle = AddInputAbility(EIDAbilityInputID::Reload, StaticAbilityReload);
}
//~ End Abilities

//~ Begin Effects
FActiveGameplayEffectHandle UIDASC_Base::TryApplyGameplayEffectByClass(TSubclassOf<UGameplayEffect> InClass, float InDuration, float InLevel)
{
	if (InClass == nullptr)
	{
		return FActiveGameplayEffectHandle();
	}
	FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingSpec(InClass, InLevel, MakeEffectContext());

	if (InDuration > 0.0f)
	{
		EffectSpecHandle.Data->SetSetByCallerMagnitude(FIDGameplayTags::Get().SetByCaller_Duration, InDuration);
	}
	return ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data);
}
//~ End Effects

//~ Begin Input
bool UIDASC_Base::IsInputPressed(int32 InInputID) const
{
	return PressedInputSet.Contains(InInputID);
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
	PressedInputSet.Add(InInputID);
	OnInputPressedDelegate.Broadcast(InInputID);

	if (InInputID == static_cast<int32>(EIDAbilityInputID::Reload))
	{
		CancelAbilities(&FIDGameplayTags::Get().Ability_Cancel_ReloadInputPress.GetSingleTagContainer());
	}
	Super::AbilityLocalInputPressed(InInputID);
}

void UIDASC_Base::AbilityLocalInputReleased(int32 InInputID) // UAbilitySystemComponent
{
	PressedInputSet.Remove(InInputID);
	OnInputReleasedDelegate.Broadcast(InInputID);

	Super::AbilityLocalInputReleased(InInputID);
}
//~ End Input

//~ Begin Preview
bool UIDASC_Base::SetPreviewActor(TSubclassOf<AIDPreview> InPreviewActorClass, float InInitialYawOffset)
{
	check(IsOwnerActorAuthoritative());

	if (InPreviewActorClass)
	{
		FActorSpawnParameters ActorSpawnParams;

		ActorSpawnParams.Owner = GetOwnerActor();

		ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		if (AIDPreview* SpawnedPreviewActor = GetWorld()->SpawnActor<AIDPreview>(InPreviewActorClass, ActorSpawnParams))
		{
			ResetPreviewActor();

			PreviewActor = SpawnedPreviewActor;

			PreviewActor->SetPreviewRotationOffset({ 0.0f, InInitialYawOffset, 0.0f });

			return true;
		}
	}
	return false;
}

bool UIDASC_Base::ResetPreviewActor()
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
//~ End Preview

//~ Begin HiddenInGame
void UIDASC_Base::EnablePawnHiddenInGameSource_Local(const FName& InSourceName)
{
	PawnHiddenInGameSourceSet.Add(InSourceName);
	UpdatePawnHiddenInGameState_Local();
}

void UIDASC_Base::DisablePawnHiddenInGameSource_Local(const FName& InSourceName)
{
	PawnHiddenInGameSourceSet.Remove(InSourceName);
	UpdatePawnHiddenInGameState_Local();
}

void UIDASC_Base::UpdatePawnHiddenInGameState_Local()
{
	if (PawnHiddenInGameSourceSet.Num() > 0)
	{
		OwnerPawn->SetActorHiddenInGame(true);
	}
	else
	{
		OwnerPawn->SetActorHiddenInGame(false);
	}
}
//~ End HiddenInGame
