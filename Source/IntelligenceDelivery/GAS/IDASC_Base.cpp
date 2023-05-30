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
}

//~ Begin Initialize
void UIDASC_Base::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) // UAbilitySystemComponent
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
	OwnerController = Cast<AController>(InOwnerActor);

	OwnerPlayerController = Cast<AIDPlayerController>(InOwnerActor);

	//check(OwnerController);
}

void UIDASC_Base::OnRegister() // UActorComponent
{
	Super::OnRegister();

	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		IDGameState = GetWorld()->GetGameState<AIDGameState>();
		check(IDGameState);

		InitializedAttributeSet = GetOrCreateAttributeSubobject(AttributeSetClass);

		const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();
		check(AttributeSet);

		HealthChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetHealthAttribute()).AddUObject(this, &UIDASC_Base::OnHealthChanged);
		MaxHealthChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetMaxHealthAttribute()).AddUObject(this, &UIDASC_Base::OnMaxHealthChanged);
	}
}

void UIDASC_Base::BeginPlay() // UActorComponent
{
	Super::BeginPlay();


}
//~ End Initialize

//~ Begin Team
//~ End Team
	
//~ Begin Replication
void UIDASC_Base::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UIDASC_Base, PreviewActor);
}
//~ End Replication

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
void UIDASC_Base::GetShootLocationAndRotation(FVector& OutLocation, FRotator& OutRotation)
{
	if (OwnerController)
	{
		OwnerController->GetPlayerViewPoint(OutLocation, OutRotation);
	}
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
	UGameplayFunctionLibrary::ClientCreateShootTracerFX(this, GetRelevantFirearmData(), GetTracerShootMuzzleFlashLocation(), InImpactPoints);
}
//~ End Tracers

//~ Begin Abilities
void UIDASC_Base::GetAbilitiesByInput(EIDAbilityInputID InInputID, TArray<UIDGA_Base*>& OutAbilityArray) const
{
	//ABILITYLIST_SCOPE_LOCK();

	OutAbilityArray.Empty();

	for (const FGameplayAbilitySpec& SampleSpec : ActivatableAbilities.Items)
	{
		if (SampleSpec.InputID != static_cast<int32>(InInputID))
		{
			continue;
		}
		if (UIDGA_Base* SampleAbility = Cast<UIDGA_Base>(SampleSpec.Ability))
		{
			OutAbilityArray.Add(SampleAbility);
		}
	}
}

void UIDASC_Base::InitStaticAbilities(TSubclassOf<UGameplayAbility> InAbilityPrimaryClass, TSubclassOf<UGameplayAbility> InAbilitySecondaryClass, TSubclassOf<UGameplayAbility> InAbilityReloadClass)
{
	TryRemoveAbility(UsePrimaryAbilityHandle);

	TryRemoveAbility(UseSecondaryAbilityHandle);

	TryRemoveAbility(ReloadAbilityHandle);

	UsePrimaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UsePrimary, InAbilityPrimaryClass);

	UseSecondaryAbilityHandle = AddInputAbility(EIDAbilityInputID::UseSecondary, InAbilitySecondaryClass);

	ReloadAbilityHandle = AddInputAbility(EIDAbilityInputID::Reload, InAbilityReloadClass);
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

		ActorSpawnParams.Owner = OwnerController;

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
