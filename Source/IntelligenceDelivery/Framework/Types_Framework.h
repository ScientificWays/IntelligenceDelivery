// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Framework.generated.h"

namespace FDefaultPhases
{
	const FName None = FName("None");
	const FName Prepare = FName("Prepare");
}

namespace FDefaultContainers
{
	const FString EmptyString = FString();
	const FName EmptyName = NAME_None;
}

UENUM(BlueprintType)
enum class EAspectRatioType : uint8
{
	Square,
	FourThree,
	SixteenNine,
	SixteenTen
};

UENUM(BlueprintType)
enum class EAddonType : uint8
{
	Undefined,
	Map,
	GameMode,
	Item,
	Vehicle,
	Model,
	Effects
};

UENUM(BlueprintType)
enum class EConfigType : uint8
{
	Client,
	GameMode
};

UENUM(BlueprintType)
enum class ERespawnType : uint8
{
	None,
	Restart,
	Teleport
};

UENUM(BlueprintType)
enum class ELoudEventType : uint8
{
	None,
	Shoot,
	Incap,
	VehicleBump,
	Environment
};

UENUM(BlueprintType)
enum class EExtraWidgetType : uint8
{
	None,
	GameInfo,
	ChangeTeam
};

UENUM(BlueprintType)
enum class EPopUpInteract : uint8
{
	None,
	Accept,
	Deny,
	Skip
};

USTRUCT(BlueprintType)
struct FGameStateClassData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> AddHealthEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> SetHealthEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> SetRestorableHealthEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> HealthRestoreEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> BlockItemEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> BlockAllEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> IncapEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> BeingRevivedEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ReviveEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> GhostModeEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> FreezeEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> RagdollEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> VehicleEffectClass = nullptr;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> JumpAbilityClass = nullptr;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> CrouchAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> InteractAbilityClass = nullptr;

	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> ReloadAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> SprintAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> WalkAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> ShoveAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> DropAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> FlashlightAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> LadderAbilityClass = nullptr;
	
	UPROPERTY(Category = "Abilities", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayAbility> ClingAbilityClass = nullptr;
	
	UPROPERTY(Category = "Data tables", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UDataTable> CharacterClassDataTable = nullptr;

	UPROPERTY(Category = "Data tables", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UDataTable> ItemDataTable = nullptr;

	UPROPERTY(Category = "Data tables", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UDataTable> FirearmDataTable = nullptr;

	UPROPERTY(Category = "Data tables", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UDataTable> MeleeDataTable = nullptr;

	UPROPERTY(Category = "Data tables", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UDataTable> ThrowableDataTable = nullptr;

	UPROPERTY(Category = "Data tables", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UDataTable> ConsumableDataTable = nullptr;
	
	UPROPERTY(Category = "Data tables", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UDataTable> PlaceableDataTable = nullptr;

	UPROPERTY(Category = "Items", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<class AIDItem> ItemClass = nullptr;
	
	UPROPERTY(Category = "Curves", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UCurveFloat> VelocityToFallDamageCurve;
};

USTRUCT(BlueprintType)
struct FPlayerStatInfo
{
	GENERATED_BODY()

	UPROPERTY(Category = "Stats", BlueprintReadOnly)
	FName Type = NAME_None;

	UPROPERTY(Category = "Stats", BlueprintReadOnly)
	float Value = 0.0f;

	FORCEINLINE bool operator==(const FPlayerStatInfo& InOther) const { return Type == InOther.Type; }
	FORCEINLINE bool operator!=(const FPlayerStatInfo& InOther) const { return !(*this == InOther); }
};

USTRUCT(BlueprintType)
struct FPlayerPerTeamStatsData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Stats", BlueprintReadOnly)
	FName TeamName = NAME_None;

	UPROPERTY(Category = "Stats", BlueprintReadOnly)
	TArray<FPlayerStatInfo> StatsArray = TArray<FPlayerStatInfo>();

	FORCEINLINE bool operator==(const FPlayerPerTeamStatsData& InOther) const { return TeamName == InOther.TeamName; }
	FORCEINLINE bool operator!=(const FPlayerPerTeamStatsData& InOther) const { return !(*this == InOther); }
};

USTRUCT(BlueprintType)
struct FPlayerStatTypeInfo : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(Category = "Stats", BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UTexture2D> Image = nullptr;

	UPROPERTY(Category = "Stats", BlueprintReadOnly, EditDefaultsOnly)
	FText DisplayName = FText::GetEmpty();

	UPROPERTY(Category = "Stats", BlueprintReadOnly, EditDefaultsOnly)
	FText Category = FText::GetEmpty();
};

USTRUCT(BlueprintType)
struct FPopUpInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FName Type = NAME_None;

	UPROPERTY(BlueprintReadOnly)
	TArray<FName> AffectedTeamArray = TArray<FName>();
};

USTRUCT(BlueprintType)
struct FProceduralData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	int32 Seed = 0;

	UPROPERTY(EditDefaultsOnly)
	TArray<FName> StageOverrideList = TArray<FName>();
};

USTRUCT(BlueprintType)
struct FTraceDebugData
{
	GENERATED_BODY()

	UPROPERTY(Category = Trace, BlueprintReadWrite)
	TEnumAsByte<EDrawDebugTrace::Type> DrawDebugType = EDrawDebugTrace::None;

	UPROPERTY(Category = Trace, BlueprintReadWrite)
	float DrawTime = 10.0f;

	UPROPERTY(Category = Trace, BlueprintReadWrite)
	FLinearColor TraceColor = FLinearColor::Green;

	UPROPERTY(Category = Trace, BlueprintReadWrite)
	FLinearColor TraceHitColor = FLinearColor::Red;
};
