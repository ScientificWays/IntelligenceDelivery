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

	//UPROPERTY(Category = "Characters", BlueprintReadOnly, EditDefaultsOnly)
	//TSubclassOf<class ANonPlayerCharacter> NonPlayerCharacterClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> HealthRestoreEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> BlockItemEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> BlockAllEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> IncapEffectClass = nullptr;

	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> ReviveEffectClass = nullptr;
	
	UPROPERTY(Category = "Effects", BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> GhostModeEffectClass = nullptr;
	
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
	TObjectPtr<UDataTable> NPCTypeDataTable = nullptr;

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
};

USTRUCT(BlueprintType)
struct FUniqueSlot
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TSubclassOf<class APlayerCharacter> PlayerCharacterClass = nullptr;

	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TObjectPtr<class APlayerCharacter> PlayerCharacter = nullptr;
	
	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> PlayerState = nullptr;

	//UPROPERTY(Category = "UniqueSlot"/*, NotReplicated*/, BlueprintReadOnly)
	//TObjectPtr<class AIDPlayerController> PlayerController = nullptr;

	UPROPERTY(Category = "UniqueSlot", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> BotPlayerState = nullptr;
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
	FName TeamName = NAME_None;
	
	UPROPERTY(Category = "Players", BlueprintReadOnly)
	TArray<FUniqueSlot> UniqueSlotArray = TArray<FUniqueSlot>();
	
	UPROPERTY(Category = "Players", BlueprintReadOnly)
	int32 MaxHumanPlayers = 0;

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

/*USTRUCT(BlueprintType)
struct FTeamPlayerInfo
{
	GENERATED_BODY()
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	bool bLocalPlayer = false;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	bool bUniqueSlot = false;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	bool bAlive = false;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	TSubclassOf<class APlayerCharacter> RelevantPlayerCharacterClass = nullptr;
		
	UPROPERTY(Category = "Info", BlueprintReadOnly)
	TObjectPtr<class APlayerCharacter> PlayerCharacter = nullptr;

	UPROPERTY(Category = "Info", BlueprintReadOnly)
	TObjectPtr<class AIDPlayerState> PlayerState = nullptr;
};*/

USTRUCT(BlueprintType)
struct FStageData
{
	GENERATED_BODY()

	//UPROPERTY(BlueprintReadOnly)
	//TArray<class AMapPointSpawn*> SpawnActorArray;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<class ASafeAreaVolume> SafeAreaActor;
};

USTRUCT(BlueprintType)
struct FStatInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FName StatType = NAME_None;

	UPROPERTY(BlueprintReadOnly)
	float StatValue = 0.0f;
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
