// Scientific Ways

#pragma once

#include "IntelligenceDelivery.h"

#include "FrameworkTypes.generated.h"

namespace FDefaultTeams
{
	const FName None = FName(TEXT("None"));
	const FName Agent = FName(TEXT("Agent"));
	const FName Interceptor = FName(TEXT("Interceptor"));
	const FName Spectator = FName(TEXT("Spectator"));
}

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
enum class EPopUpInteract : uint8
{
	None,
	Accept,
	Deny,
	Skip
};

UENUM(BlueprintType)
enum class ELobbyType : uint8
{
	None,
	SingleplayerNew,
	MultiplayerNew,
	MultiplayerFind
};

USTRUCT(BlueprintType)
struct FLobbySettings
{
	GENERATED_BODY()

	UPROPERTY(Category = "GameMode", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class UGameModeDataAsset> GameModeDataAsset;

	UPROPERTY(Category = "Map", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class UMapDataAsset> MapDataAsset;

	UPROPERTY(Category = "Config", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<class UConfigDataAsset> ConfigDataAsset;

	UPROPERTY(Category = "Modificator", EditDefaultsOnly, BlueprintReadOnly)
	bool bMarathon;
};

USTRUCT(BlueprintType)
struct FLobbySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = Player, BlueprintReadOnly)
	class AIDPlayerState* IDPlayerState;

	bool IsEmpty() { return IDPlayerState == nullptr; }
};

USTRUCT(BlueprintType)
struct FLobbyUniqueSlot : public FLobbySlot
{
	GENERATED_BODY()

	UPROPERTY(Category = Player, BlueprintReadOnly)
	TSubclassOf<class APlayableCharacter> PlayerCharacterClass;
};

namespace FDefaultLobbySlot
{
	static const FLobbySlot None = FLobbySlot();

	static FLobbySlot NoneEditable = FLobbySlot();
}

USTRUCT(BlueprintType)
struct FLobbyTeamUniqueSlotClassData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Team, EditDefaultsOnly, BlueprintReadOnly)
	FName TeamName;

	UPROPERTY(Category = Player, EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<class APlayableCharacter>> PlayerCharacterClassArray;

	FLobbyTeamUniqueSlotClassData(const FName& InTeamName = FName()) : TeamName(InTeamName) {}
};

namespace FDefaultLobbyTeamUniqueSlotClassData
{
	static const FLobbyTeamUniqueSlotClassData None = FLobbyTeamUniqueSlotClassData();

	static FLobbyTeamUniqueSlotClassData NoneEditable = FLobbyTeamUniqueSlotClassData();
}

USTRUCT(BlueprintType)
struct FLobbyTeamSlotData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Team, BlueprintReadOnly)
	FName TeamName;

	UPROPERTY(Category = Team, BlueprintReadOnly)
	TArray<FLobbyUniqueSlot> UniqueSlotArray;

	UPROPERTY(Category = Team, BlueprintReadOnly)
	TArray<FLobbySlot> CommonSlotArray;

	FLobbyTeamSlotData(const FName& InTeamName = FName(), const TArray<FLobbyUniqueSlot>& InUniqueSlotArray = TArray<FLobbyUniqueSlot>(), const TArray<FLobbySlot>& InCommonSlotArray = TArray<FLobbySlot>()) : TeamName(InTeamName), UniqueSlotArray(InUniqueSlotArray), CommonSlotArray(InCommonSlotArray) {}

	FLobbyTeamSlotData(const FName& InTeamName, int32 InUniqueSlotNum, int32 InCommonSlotNum) : TeamName(InTeamName)
	{
		check(InUniqueSlotNum >= 0);

		UniqueSlotArray.Init(FLobbyUniqueSlot(), InUniqueSlotNum);

		check(InCommonSlotNum >= 0);

		CommonSlotArray.Init(FLobbySlot(), InCommonSlotNum);
	}
};

namespace FDefaultLobbyTeamSlotData
{
	static const FLobbyTeamSlotData None = FLobbyTeamSlotData();

	static FLobbyTeamSlotData NoneEditable = FLobbyTeamSlotData();
}

USTRUCT(BlueprintType)
struct FLobbyTeamData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Team, EditDefaultsOnly, BlueprintReadOnly)
	FName TeamName;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;
	
	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTexture2D> Icon;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 UniqueSlotNum;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<class APlayableCharacter>> UniqueSlotAllowedClassArray;

	UPROPERTY(Category = "Lobby", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0", ClampMax = "1024", UIMin = "0", UIMax = "64"))
	int32 MaxHumanPlayers;
};

namespace FDefaultLobbyTeamData
{
	static const FLobbyTeamData None = FLobbyTeamData();
}

USTRUCT(BlueprintType)
struct FGameStateClassData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class ANonPlayableCharacter> NonPlayableCharacterClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> HealthRestoreEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> BlockItemEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> BlockAllEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> IncapEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> ReviveEffectClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> GhostModeEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ShoveAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ReloadAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> InteractAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> JumpAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> CrouchAbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> WalkAbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> SprintAbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> DropAbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> FlashlightAbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> LadderAbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> ClingAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> CharacterClassDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> NPCTypeDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> ItemDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> FirearmDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> MeleeDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> ThrowableDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> ConsumableDataTable;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UDataTable> PlaceableDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class AIDItem> ItemClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class AIDSupplyBag> SupplyBagClass;
};

USTRUCT(BlueprintType)
struct FTeamIdentity
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FName TeamName;

	UPROPERTY(BlueprintReadWrite)
	int32 UniqueSlotIndex;

	FTeamIdentity(const FName& InTeamName = FName(), int32 InUniqueSlotIndex = INDEX_NONE) : TeamName(InTeamName), UniqueSlotIndex(InUniqueSlotIndex) {}

	bool operator==(const FTeamIdentity& InTeamIdentity) const
	{
		return TeamName == InTeamIdentity.TeamName && UniqueSlotIndex == InTeamIdentity.UniqueSlotIndex;
	}

	bool operator!=(const FTeamIdentity& InTeamIdentity) const
	{
		return !operator==(InTeamIdentity);
	}
};

namespace FDefaultTeamIdentity
{
	const FTeamIdentity None = FTeamIdentity(FDefaultTeams::None, INDEX_NONE);

	const FTeamIdentity Spectator = FTeamIdentity(FDefaultTeams::Spectator, INDEX_NONE);
}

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
struct FGeometryMaterialData
{
	GENERATED_BODY()
		
	UPROPERTY(Category = Materials, Transient, EditInstanceOnly)
	FVector TextureSize;

	UPROPERTY(Category = Materials, Transient, EditInstanceOnly)
	FVector TextureOffset;

	UPROPERTY(Category = Materials, Transient, EditInstanceOnly, meta = (ClampMin = "-180.0", ClampMax = "180.0"))
	float TextureRotation;
};

namespace FDefaultGeometryMaterialData
{
	static const FGeometryMaterialData Initial = { {100.0f, 100.0f, 100.0f}, {0.0f, 0.0f, 0.0f}, 0.0f };
}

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
