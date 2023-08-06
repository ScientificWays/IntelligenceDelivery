// Scientific Ways

#include "Gameplay/Characters/InterceptorCharacter.h"

#include "Gameplay/GameplayFunctionLibrary.h"
#include "GAS/IDGA_Base.h"
#include "GAS/IDASC_Character.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "AI/IDAIController.h"
#include "Framework/IDPlayerController.h"
#include "Framework/FrameworkFunctionLibrary.h"

#include "Animation/IDAnimInstance_FirstPerson.h"
#include "Animation/IDAnimInstance_ThirdPerson.h"

AInterceptorCharacter::AInterceptorCharacter()
{
	DefaultCapsuleCollisionProfile = TEXT("PawnB");
	GetCapsuleComponent()->SetCollisionProfileName(DefaultCapsuleCollisionProfile);

	CharacterType = TEXT("Interceptor");
	DefaultTeamIdentity = FTeamIdentity(FDefaultTeamNames::Interceptors);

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
}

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

	
}

void AInterceptorCharacter::Tick(float InDeltaTime) // AActor
{
	Super::Tick(InDeltaTime);

	if (IsInGhostMode())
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

//~ Begin Controller
void AInterceptorCharacter::BecomeViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::BecomeViewTarget(InPlayerController);

	if (InPlayerController->IsLocalController())
	{
		NightvisionComponent->SetVisibility(true);
	}
}

void AInterceptorCharacter::EndViewTarget(APlayerController* InPlayerController) // AActor
{
	Super::EndViewTarget(InPlayerController);

	if (InPlayerController->IsLocalController())
	{
		NightvisionComponent->SetVisibility(false);
	}
}
//~ End Controller

//~ Begin GhostMode
void AInterceptorCharacter::HandleGhostModeChanged() // APlayerCharacter
{
	if (!IsInGhostMode())
	{
		if (HasAuthority())
		{
			if (CharacterASC->IsInventoryBased() && CharacterASC->IsDelayedInventoryInitialize())
			{
				CharacterASC->InitializeInventoryDataFromItemNameArray(CharacterASC->InitialItemArray);
			}
		}
	}
	Super::HandleGhostModeChanged();
}
//~ End GhostMode
