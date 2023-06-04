// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Gameplay/Characters/IDCharacter_Base.h"

#include "NonPlayerCharacter.generated.h"

/**
* 
*/
UCLASS(Abstract, Blueprintable)
class INTELLIGENCEDELIVERY_API ANonPlayerCharacter : public AIDCharacter_Base
{
	GENERATED_BODY()

public:

	ANonPlayerCharacter(const FObjectInitializer& InObjectInitializer = FObjectInitializer::Get());
	
//~ Begin Initialize
public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // UObject
	virtual void PostInitializeComponents() override; // AActor
	virtual void BeginPlay() override; // AActor
	virtual void Tick(float InDeltaTime) override; // AActor
protected:
//~ End Initialize
	
//~ Begin Info
public:
	virtual bool IsPlayerCharacter() const override { return false; } // AIDCharacter_Base
//~ End Info
	
//~ Begin Team
public:

	UFUNCTION(Category = "Team", BlueprintCallable, meta = (GetByRef))
	const FName& GetDefaultTeamName() const { return DefaultTeamName; }

	virtual const FTeamIdentity& GetTeamIdentity() const override { return TeamIdentity; } // ITeamInterface
protected:

	UPROPERTY(Category = "Team", EditDefaultsOnly)
	FName DefaultTeamName;

	FTeamIdentity TeamIdentity;
//~ End Team
	
//~ Begin Health
protected:
	virtual void OnDie() override; // AIDCharacter_Base
//~ End Health
	
//~ Begin Input
protected:
	virtual void SetupPlayerInputComponent(UInputComponent* InInputComponent) override; // APawn
//~ End Input
};
