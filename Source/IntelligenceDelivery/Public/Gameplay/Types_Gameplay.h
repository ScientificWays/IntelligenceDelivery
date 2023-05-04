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
	Flashlight
};

UENUM(BlueprintType)
enum class EIDCustomMovementMode : uint8
{
	None = 0u,
	Ladder = 1u,
	Cling = 2u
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
enum class ELocationContextType : uint8
{
	Actor,
	Location
};

USTRUCT(BlueprintType)
struct FCharacterClassData : public FTableRowBase
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Class", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class APlayableCharacter> PlayerCharacterClass;
		
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
		
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> DisplayIconAlive;
		
	UPROPERTY(Category = "Appearance", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> DisplayIconDead;
};

namespace FDefaultCharacterClassData
{
	const FCharacterClassData Invalid = FCharacterClassData();
}

USTRUCT(BlueprintType)
struct FIntelligenceData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Intelligence", EditDefaultsOnly, BlueprintReadOnly)
	float ExtraAttackPriority;

	UPROPERTY(Category = "Intelligence", EditDefaultsOnly, BlueprintReadOnly)
	float DamageBlockPercentage;

	UPROPERTY(Category = "Intelligence", EditDefaultsOnly, BlueprintReadOnly)
	float DroppedChargeDamage;

	UPROPERTY(Category = "Intelligence", EditDefaultsOnly, BlueprintReadOnly)
	float UnlockTime;
};

USTRUCT(BlueprintType)
struct FIDGameplayAbilityActorInfo : public FGameplayAbilityActorInfo
{
	GENERATED_BODY()

	virtual void InitFromActor(AActor* InOwnerActor, AActor* InAvatarActor, UAbilitySystemComponent* InAbilitySystemComponent) override;
};
