// Scientific Ways

#include "Gameplay/AbilitySystem/IDASC_Base.h"

#include "Framework/IDPlayerController.h"

#include "Gameplay/IDBuilding.h"
#include "Gameplay/IDPreview.h"
#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDAttributeSet_Base.h"

UIDASC_Base::UIDASC_Base()
{
	AttributeSetClass = UIDAttributeSet_Base::StaticClass();

	DurationTag = FGameplayTag::RequestGameplayTag("Data.Duration");
	InputReloadCancelTag = FGameplayTag::RequestGameplayTag("Ability.InputReloadCancel");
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

void UIDASC_Base::PostSpawnInitialize()
{

}

void UIDASC_Base::OnRegister() // UActorComponent
{
	Super::OnRegister();

	InitializedAttributeSet = GetOrCreateAttributeSubobject(AttributeSetClass);

	const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();

	check(AttributeSet);

	HealthChangedDelegateHandle = GetGameplayAttributeValueChangeDelegate(AttributeSet->GetHealthAttribute()).AddUObject(this, &UIDASC_Base::OnHealthChanged);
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

void UIDASC_Base::SetHealthAttribute(float InNewHealth)
{
	// TODO: apply effect which sets health to InNewHealth instead
	const UIDAttributeSet_Base* AttributeSet = GetAttributeSet<UIDAttributeSet_Base>();

	check(AttributeSet);

	SetNumericAttributeBase(AttributeSet->GetHealthAttribute(), InNewHealth);
}
//~ End Attributes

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

//~ Begin Input
void UIDASC_Base::AbilityLocalInputPressed(int32 InInputID) // UAbilitySystemComponent
{
	if (InInputID == static_cast<int32>(EIDAbilityInputID::Reload))
	{
		CancelAbilities(&InputReloadCancelTag.GetSingleTagContainer());
	}
	Super::AbilityLocalInputPressed(InInputID);
}

void UIDASC_Base::AbilityLocalInputReleased(int32 InInputID) // UAbilitySystemComponent
{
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
