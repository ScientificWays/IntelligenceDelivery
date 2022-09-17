// Scientific Ways

#include "Gameplay/Characters/InterceptorCharacter.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "Gameplay/AbilitySystem/IDGA_Base.h"
#include "Gameplay/AbilitySystem/IDASC_Character.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Gameplay/AI/IDAIController.h"
#include "Framework/IDPlayerController.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

AInterceptorCharacter::AInterceptorCharacter()
{
	DefaultCapsuleCollisionProfile = TEXT("PawnB");
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	NightvisionComponent = CreateDefaultSubobject<UPointLightComponent>(TEXT("NightvisionComponent"));
	NightvisionComponent->SetVisibility(false);
	NightvisionComponent->bUseTemperature = true;
	NightvisionComponent->Temperature = 12000.0f;
	NightvisionComponent->CastShadows = false;
	NightvisionComponent->Intensity = 0.1f;
	NightvisionComponent->AttenuationRadius = 1000.0f;
	NightvisionComponent->bUseInverseSquaredFalloff = false;
	NightvisionComponent->LightFalloffExponent = 2.0f;
	NightvisionComponent->SetupAttachment(CameraComponent);

	bSpawnInGhostMode = true;

	CharacterType = TEXT("Intercetor");
}

//~ Begin Controller
void AInterceptorCharacter::BecomeViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::BecomeViewTarget(InPlayerController);

	NightvisionComponent->SetVisibility(true);
}

void AInterceptorCharacter::EndViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::EndViewTarget(InPlayerController);

	NightvisionComponent->SetVisibility(false);
}
//~ End Controller

//~ Begin Initialize
void AInterceptorCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);


}

void AInterceptorCharacter::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}

void AInterceptorCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();

	Initialize();
}

void AInterceptorCharacter::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);

	if (bGhostMode)
	{
		UWorld* World = GetWorld();

		check(World);

		float TimeSeconds = World->GetTimeSeconds();

		if (LastCanLeaveGhostModeCheckTime + 1.0f < TimeSeconds)
		{
			UpdateCanLeaveGhostMode();

			LastCanLeaveGhostModeCheckTime = TimeSeconds;
		}
	}
}
//~ End Initialize

//~ Begin Type
void AInterceptorCharacter::Initialize()
{
	InitializeAnimationData();

	if (HasAuthority())
	{
		if (bInventoryBased)
		{
			UGameplayFunctionLibrary::InitInventoryFromArray(AbilitySystemComponent, ItemArray);
		}
		else
		{
			AbilitySystemComponent->InitInventoryData(0);

			AbilitySystemComponent->InitStaticAbilities(AbilityPrimary, AbilitySecondary, AbilityReload);
		}
	}
}

void AInterceptorCharacter::InitializeAnimationData()
{
	if (!bInventoryBased)
	{
		UIDAnimInstance_FirstPerson* FistPersonAnimInstance = GetFirstPersonAnimInstance();

		check(FistPersonAnimInstance);

		FistPersonAnimInstance->SetStaticAnimationData(FirstPersonStaticAnimationData);

		UIDAnimInstance_ThirdPerson* ThirdPersonAnimInstance = GetThirdPersonAnimInstance();

		check(ThirdPersonAnimInstance);

		ThirdPersonAnimInstance->SetStaticAnimationData(ThirdPersonStaticAnimationData);
	}
}
//~ End Type

//~ Begin GhostMode
void AInterceptorCharacter::PostGhostModeChanged() // APlayableCharacter
{
	if (HasAuthority())
	{
		if (!bGhostMode && bInventoryBased)
		{
			UGameplayFunctionLibrary::InitInventoryFromArray(AbilitySystemComponent, ItemArray);
		}
	}
	Super::PostGhostModeChanged();
}
//~ End GhostMode
