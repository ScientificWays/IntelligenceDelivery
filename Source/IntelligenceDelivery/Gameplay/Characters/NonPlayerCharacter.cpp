// Scientific Ways

#include "Gameplay/Characters/NonPlayerCharacter.h"

#include "AI/IDAIController_NPC.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"

#include "GAS/IDASC_Character.h"

ANonPlayerCharacter::ANonPlayerCharacter(const FObjectInitializer& InObjectInitializer)
{
	AIControllerClass = AIDAIController_NPC::StaticClass();

	CharacterType = TEXT("GenericNPC");
	DefaultTeamIdentity = FDefaultTeamNames::Neutrals;

	NavigationInvokerComponent->SetGenerationRadii(3000.0f, 5000.0f);
}

//~ Begin Initialize
void ANonPlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const // UObject
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	
}

void ANonPlayerCharacter::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();

	if (!GetWorld() || !GetWorld()->IsGameWorld())
	{
		return;
	}
}

void ANonPlayerCharacter::BeginPlay() // AActor
{
	Super::BeginPlay();
	
	check(IDGameState && IDGameMode);
}

void ANonPlayerCharacter::Tick(float InDeltaSeconds) // AActor
{
	Super::Tick(InDeltaSeconds);

	
}
//~ End Initalize

//~ Begin Input
void ANonPlayerCharacter::SetupPlayerInputComponent(UInputComponent* InInputComponent)
{
	check(InInputComponent);

	CharacterASC->BindAbilityActivationToInputComponent(InInputComponent, FGameplayAbilityInputBinds(FString("UsePrimary"), FString("UseSecondary"), FTopLevelAssetPath(FName("/Script/IntelligenceDelivery"), FName("EIDAbilityInputID"))));
}
//~ End Input

//~ Begin Info
//~ End Info

//~ Begin Team
void ANonPlayerCharacter::SetTeamIdentity(const FTeamIdentity& InTeamIdentity) // ITeamInderface
{
	Super::SetTeamIdentity(InTeamIdentity);


}
//~ End Team

//~ Begin Death
void ANonPlayerCharacter::HandleDeath() // AIDCharacter_Base
{
	check(HasAuthority() && IDGameMode);

	IDGameMode->OnNPCDied(this);

	Super::HandleDeath();
}
//~ End Death
