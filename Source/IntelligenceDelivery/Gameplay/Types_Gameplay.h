// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Gameplay.generated.h"

UENUM(BlueprintType)
enum class EIDAbilityInputID : uint8
{
	UsePrimary,
	UseSecondary,
	Jump,
	Crouch,
	Interact,
	Reload,
	Sprint,
	Walk,
	Shove,
	Drop,
	Flashlight,
	Special
};

UENUM(BlueprintType)
enum class EIDCustomMovementMode : uint8
{
	None = 0u,
	Ladder = 1u,
	Cling = 2u,
	InVehicle = 3u
};

UENUM(BlueprintType)
enum class EBattlefieldZoneType : uint8
{
	None,
	TeamZone,
	Front,
	Rear,
	Flank
};

template<typename VertexType>
struct FVertexData
{
	FVertexData() {}

	FVertexData(VertexType& InVertex) : Vertex(InVertex) {}

	VertexType Vertex;
};

template<typename FirstVertexType, typename SecondVertexType>
struct FLinkData
{
	FLinkData() {}

	FLinkData(FirstVertexType& InFirstVertex, SecondVertexType& InSecondVertex) : FirstVertex(InFirstVertex), SecondVertex(InSecondVertex) {}

	FirstVertexType FirstVertex;

	SecondVertexType SecondVertex;
};

UENUM(BlueprintType)
enum class EDangerLevel : uint8
{
	VeryDangerous		= 4u,
	Dangerous			= 3u,
	Average				= 2u,
	BelowTheAverage		= 1u,
	AlmostHarmless		= 0u
};

USTRUCT(BlueprintType)
struct FCharacterClassData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Class", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class AIDCharacter_Base> CharacterClass = nullptr;
};

namespace FDefaultCharacterClassData
{
	const FCharacterClassData Invalid = FCharacterClassData();
}

USTRUCT(BlueprintType)
struct FIntelligenceData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Intelligence", BlueprintReadOnly, EditDefaultsOnly)
	float ExtraAttackPriority = 1.0f;

	UPROPERTY(Category = "Intelligence", BlueprintReadOnly, EditDefaultsOnly)
	float DamageBlockPercentage = 0.5f;

	UPROPERTY(Category = "Intelligence", BlueprintReadOnly, EditDefaultsOnly)
	float DroppedChargeDamage = 10.0f;

	UPROPERTY(Category = "Intelligence", BlueprintReadOnly, EditDefaultsOnly)
	float UnLockTime = 1.0f;
};

USTRUCT(BlueprintType)
struct FIDGameplayAbilityActorInfo : public FGameplayAbilityActorInfo
{
	GENERATED_BODY()

	virtual void InitFromActor(AActor* InOwnerActor, AActor* InAvatarActor, UAbilitySystemComponent* InAbilitySystemComponent) override;
};

USTRUCT(BlueprintType)
struct FGameModeGameplayDebugData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Debug", BlueprintReadWrite, EditAnywhere)
	FLinearColor TextColor = FLinearColor::White;

	UPROPERTY(Category = "Debug", BlueprintReadWrite, EditAnywhere)
	FString Text = FString();
};
