// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "Types_Framework.generated.h"

namespace FDefaultPhases
{
	const FName None = FName("None");
	const FName Prepare = FName("Prepare");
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

	UPROPERTY(Category = "Characters", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class ANonPlayableCharacter> NonPlayableCharacterClass;

	UPROPERTY(Category = "Effects", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(Category = "Effects", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> HealthRestoreEffectClass;

	UPROPERTY(Category = "Effects", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> BlockItemEffectClass;

	UPROPERTY(Category = "Effects", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> BlockAllEffectClass;

	UPROPERTY(Category = "Effects", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> IncapEffectClass;

	UPROPERTY(Category = "Effects", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ReviveEffectClass;
	
	UPROPERTY(Category = "Effects", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> GhostModeEffectClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> JumpAbilityClass;

	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> CrouchAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> InteractAbilityClass;

	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ReloadAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> SprintAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> WalkAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ShoveAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> DropAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> FlashlightAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> LadderAbilityClass;
	
	UPROPERTY(Category = "Abilities", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ClingAbilityClass;

	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> CharacterClassDataTable;

	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> NPCTypeDataTable;

	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> ItemDataTable;

	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> FirearmDataTable;

	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> MeleeDataTable;

	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> ThrowableDataTable;

	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> ConsumableDataTable;
	
	UPROPERTY(Category = "Data tables", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> PlaceableDataTable;

	UPROPERTY(Category = "Items", EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class AIDItem> ItemClass;
};

USTRUCT(BlueprintType)
struct FUniqueSlot
{
	GENERATED_BODY()
		
	UPROPERTY(Category = UniqueSlot, BlueprintReadOnly)
	TSubclassOf<class APlayableCharacter> PlayerCharacterClass;

	UPROPERTY(Category = UniqueSlot, BlueprintReadOnly)
	class APlayableCharacter* PlayerCharacter;

	UPROPERTY(Category = UniqueSlot/*, NotReplicated*/, BlueprintReadOnly)
	class AIDPlayerController* PlayerController;

	//UPROPERTY(Category = UniqueSlot, BlueprintReadOnly)
	//class AIDPlayerState* BotPlayerState;
};

namespace FDefaultUniqueSlot
{
	const FUniqueSlot Invalid = FUniqueSlot();
}

USTRUCT(BlueprintType)
struct FTeamData
{
	GENERATED_BODY()

	UPROPERTY(Category = "Info", BlueprintReadOnly)
	FName TeamName;
	
	UPROPERTY(Category = UniqueSlots, BlueprintReadOnly)
	TArray<FUniqueSlot> UniqueSlotArray;
	
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	int32 MaxHumanPlayers;

	FTeamData(const FName& InTeamName = FName(), int32 InUniqueSlotNum = 0, int32 InMaxHumanPlayers = INDEX_NONE) : TeamName(InTeamName), MaxHumanPlayers(InMaxHumanPlayers)
	{
		UniqueSlotArray.Init(FUniqueSlot(), InUniqueSlotNum);
	}
};

namespace FDefaultTeamData
{
	static const FTeamData None = FTeamData();

	static FTeamData NoneEditable = FTeamData();
}

USTRUCT(BlueprintType)
struct FTeamPlayerInfo
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	bool bLocalPlayer;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	bool bUniqueSlot;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	bool bAlive;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	TSubclassOf<class APlayableCharacter> RelevantPlayerCharacterClass;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	class APlayableCharacter* PlayerCharacter;

	UPROPERTY(Category = "Info", BlueprintReadOnly)
	class AIDPlayerState* PlayerState;
};

USTRUCT(BlueprintType)
struct FStageData
{
	GENERATED_BODY()

	//UPROPERTY(BlueprintReadOnly)
	//TArray<class AMapPointSpawn*> SpawnActorArray;

	UPROPERTY(BlueprintReadWrite)
	class ASafeAreaVolume* SafeAreaActor;
};

USTRUCT(BlueprintType)
struct FStatInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FName StatType;

	UPROPERTY(BlueprintReadOnly)
	float StatValue;
};

USTRUCT(BlueprintType)
struct FPopUpInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FName Type;

	UPROPERTY(BlueprintReadOnly)
	TArray<FName> AffectedTeamArray;
};

USTRUCT(BlueprintType)
struct FProceduralData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	int32 Seed;

	UPROPERTY(EditDefaultsOnly)
	TArray<FName> StageOverrideList;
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
