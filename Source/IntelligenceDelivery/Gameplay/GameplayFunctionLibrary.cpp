// Scientific Ways

#include "Gameplay/GameplayFunctionLibrary.h"

#include "Animation/SkeletalMeshActor.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/Types_Framework.h"
#include "Framework/IDGameState_MainMenu.h"

#include "Gameplay/IDItem.h"
#include "Gameplay/IDPreview.h"
#include "Gameplay/IDRagdoll.h"
#include "Gameplay/IDBuilding.h"
#include "Gameplay/IDSupplyBag.h"
#include "Gameplay/Types_Physics.h"
#include "Gameplay/Types_Characters.h"
#include "Gameplay/IDDamageType_Melee.h"
#include "Gameplay/IDDamageType_Bullet.h"
#include "Gameplay/IDDamageType_Explosion.h"
#include "Gameplay/Characters/PlayerCharacter.h"
#include "Gameplay/Characters/NonPlayerCharacter.h"

#include "GAS/IDGA_Base.h"
#include "GAS/IDGameplayTags.h"
#include "GAS/IDASC_Character.h"
#include "GAS/IDAbilitySystemGlobals.h"
#include "GAS/IDAttributeSet_Character.h"

#include "Camera/IDPlayerCameraManager.h"

#include "Mapping/PathNode.h"

//~ Begin Info
const FText& UGameplayFunctionLibrary::TryGetPawnDisplayName(APawn* InPawn)
{
	if (TScriptInterface<IPawnInterface> OwnerPawnInterface = InPawn)
	{
		return OwnerPawnInterface->GetPawnDisplayName();
	}
	return FText::GetEmpty();
}

const FText& UGameplayFunctionLibrary::TryGetPawnDisplayNameFromClass(TSubclassOf<APawn> InPawnClass)
{
	return TryGetPawnDisplayName(InPawnClass.GetDefaultObject());
}

const FString& UGameplayFunctionLibrary::TryGetPawnBotName(APawn* InPawn)
{
	if (TScriptInterface<IPawnInterface> OwnerPawnInterface = InPawn)
	{
		return OwnerPawnInterface->GetPawnBotName();
	}
	return FDefaultContainers::EmptyString;
}

const FString& UGameplayFunctionLibrary::TryGetPawnBotNameFromClass(TSubclassOf<APawn> InPawnClass)
{
	return TryGetPawnBotName(InPawnClass.GetDefaultObject());
}

const FTeamIdentity& UGameplayFunctionLibrary::TryGetActorTeamIdentity(AActor* InActor)
{
	if (TScriptInterface<ITeamInterface> OwnerTeamInterface = InActor)
	{
		return OwnerTeamInterface->GetTeamIdentity();
	}
	return FDefaultTeamIdentity::None;
}

const FTeamIdentity& UGameplayFunctionLibrary::TryGetActorTeamIdentityFromClass(TSubclassOf<AActor> InActorClass)
{
	return TryGetActorTeamIdentity(InActorClass.GetDefaultObject());
}

const FLobbyTeamData& UGameplayFunctionLibrary::TryGetLobbyTeamDataForTeam(const UObject* InWCO, const FName& InTeamName)
{
	UWorld* World = InWCO->GetWorld();
	check(World);

	if (AIDGameState* IDGameState = World->GetGameState<AIDGameState>())
	{
		return IDGameState->GetLobbyTeamData(InTeamName);
	}
	else if (AIDGameState_MainMenu* IDGameState_MainMenu = World->GetGameState<AIDGameState_MainMenu>())
	{
		return IDGameState_MainMenu->GetLobbyTeamData(InTeamName);
	}
	return FDefaultLobbyTeamData::None;
}

#define LOCTEXT_NAMESPACE "GameplayEvents"
void UGameplayFunctionLibrary::BuildSourceToTargetEvent_PawnDied(
	const UObject* InWCO,
	TSubclassOf<APawn> InDiedPawnClass,
	TSubclassOf<UDamageType> InLastHitByDamageType,
	class AIDPlayerState* InDiedPlayerState,
	APawn* InInstigatorPawn,
	FText& OutSourceText,
	FText& OutEventText,
	TSoftObjectPtr<UTexture2D>& OutEventImage,
	FText& OutTargetText,
	FLinearColor& OutSourceColor,
	FLinearColor& OutEventColor,
	FLinearColor& OutTargetColor
)
{
	AIDPlayerState* InstigatorPlayerState = InInstigatorPawn ? InInstigatorPawn->GetPlayerState<AIDPlayerState>() : nullptr;
	OutSourceText = FText::FromString(InstigatorPlayerState ? InstigatorPlayerState->GetPlayerName() : TryGetPawnBotName(InInstigatorPawn));
	OutSourceColor = TryGetLobbyTeamDataForTeam(InWCO, TryGetActorTeamIdentity(InInstigatorPawn).TeamName).PrimaryColor;

	if (UIDDamageType_Base* DamageTypeCDO = Cast<UIDDamageType_Base>(InLastHitByDamageType.GetDefaultObject()))
	{
		OutEventText = DamageTypeCDO->DisplayName;
		OutEventImage = DamageTypeCDO->Image;
	}
	else
	{
		OutEventText = FText::GetEmpty();
		OutEventImage = nullptr;
	}
	OutEventColor = { 1.0f, 0.1f, 0.0f, 0.8f };

	OutTargetText = FText::FromString(InDiedPlayerState ? InDiedPlayerState->GetPlayerName() : TryGetPawnBotNameFromClass(InDiedPawnClass));
	OutTargetColor = TryGetLobbyTeamDataForTeam(InWCO, (InDiedPlayerState ? TryGetActorTeamIdentity(InDiedPlayerState) : TryGetActorTeamIdentityFromClass(InDiedPawnClass)).TeamName).PrimaryColor;
	
}

void UGameplayFunctionLibrary::BuildSourceToTargetEvent_Incapped(
	const UObject* InWCO,
	APlayerCharacter* InPlayerCharacter,
	TSubclassOf<UDamageType> InLastHitByDamageType,
	APawn* InInstigatorPawn,
	FText& OutSourceText,
	FText& OutEventText,
	TSoftObjectPtr<UTexture2D>& OutEventImage,
	FText& OutTargetText,
	FLinearColor& OutSourceColor,
	FLinearColor& OutEventColor,
	FLinearColor& OutTargetColor
)
{
	AIDPlayerState* InstigatorPlayerState = InInstigatorPawn ? InInstigatorPawn->GetPlayerState<AIDPlayerState>() : nullptr;
	OutSourceText = FText::FromString(InstigatorPlayerState ? InstigatorPlayerState->GetPlayerName() : TryGetPawnBotName(InInstigatorPawn));
	OutSourceColor = TryGetLobbyTeamDataForTeam(InWCO, TryGetActorTeamIdentity(InInstigatorPawn).TeamName).PrimaryColor;

	OutEventText = LOCTEXT("Incapped", "incapped");
	OutEventImage = nullptr;
	OutEventColor = { 1.0f, 0.4f, 0.0f, 0.8f };

	AIDPlayerState* IncappedPlayerState = InPlayerCharacter ? InPlayerCharacter->GetPlayerState<AIDPlayerState>() : nullptr;
	OutTargetText = FText::FromString(IncappedPlayerState ? IncappedPlayerState->GetPlayerName() : InPlayerCharacter->GetPawnBotName());
	OutTargetColor = TryGetLobbyTeamDataForTeam(InWCO, TryGetActorTeamIdentity(InPlayerCharacter).TeamName).PrimaryColor;
}

void UGameplayFunctionLibrary::BuildSourceToTargetEvent_Revived(
	const UObject* InWCO,
	APlayerCharacter* InRevivedPlayerCharacter,
	APlayerCharacter* InInstigatorPlayerCharacter,
	FText& OutSourceText,
	FText& OutEventText,
	TSoftObjectPtr<UTexture2D>& OutEventImage,
	FText& OutTargetText,
	FLinearColor& OutSourceColor,
	FLinearColor& OutEventColor,
	FLinearColor& OutTargetColor
)
{
	AIDPlayerState* InstigatorPlayerState = InInstigatorPlayerCharacter ? InInstigatorPlayerCharacter->GetPlayerState<AIDPlayerState>() : nullptr;
	OutSourceText = FText::FromString(InstigatorPlayerState ? InstigatorPlayerState->GetPlayerName() : InInstigatorPlayerCharacter->GetPawnBotName());
	OutSourceColor = TryGetLobbyTeamDataForTeam(InWCO, InInstigatorPlayerCharacter->GetTeamIdentity().TeamName).PrimaryColor;

	OutEventText = LOCTEXT("Revived", "revived");
	OutEventImage = nullptr;
	OutEventColor = { 0.75f, 1.0f, 0.25f, 0.8f };

	AIDPlayerState* RevivedPlayerState = InRevivedPlayerCharacter ? InRevivedPlayerCharacter->GetPlayerState<AIDPlayerState>() : nullptr;
	OutTargetText = FText::FromString(RevivedPlayerState ? RevivedPlayerState->GetPlayerName() : InRevivedPlayerCharacter->GetPawnBotName());
	OutTargetColor = TryGetLobbyTeamDataForTeam(InWCO, InRevivedPlayerCharacter->GetTeamIdentity().TeamName).PrimaryColor;
}
#undef LOCTEXT_NAMESPACE
//~ End Info

//~ Begin Trace
bool UGameplayFunctionLibrary::SphereTraceAdvanced(const UObject* InWCO, bool bMulti, bool bHitActorOnce, FVector InStart, FRotator InBaseDirection, ETraceTypeQuery InTraceTypeQuery, const FTraceDebugData& InTraceDebugData, int32 InTraceNum, float InRadius, float InMaxSpread, float InMaxRange, const TArray<AActor*>& InActorFilterArray, TArray<FVector>& OutTraceEndLocationArray, TArray<FHitResult>& OutHitResultArray)
{
	OutTraceEndLocationArray.Empty();
	OutHitResultArray.Empty();

	for (int32 i = 0; i < InTraceNum; ++i)
	{
		FRotator FinalDirection = InBaseDirection;
		FinalDirection.Yaw += FMath::RandRange(-InMaxSpread, InMaxSpread);
		FinalDirection.Pitch += FMath::RandRange(-InMaxSpread, InMaxSpread);

		FVector TraceEnd;
		GetTraceEndFromTraceStartAndRotation(InStart, FinalDirection, InMaxRange, TraceEnd);

		if (bMulti)
		{
			TArray<FHitResult> TraceHitResultArray;
			UKismetSystemLibrary::SphereTraceMulti(InWCO, InStart, TraceEnd, InRadius, InTraceTypeQuery, false, InActorFilterArray, InTraceDebugData.DrawDebugType, TraceHitResultArray, false, InTraceDebugData.TraceColor, InTraceDebugData.TraceHitColor, InTraceDebugData.DrawTime);
			if (TraceHitResultArray.Num() > 0)
			{
				FVector& LastBlockingHitLocation = TraceHitResultArray[0].Location;

				TSet<AActor*> HitActorSet;
				for (const FHitResult& SampleHitResult : TraceHitResultArray)
				{
					if (bHitActorOnce)
					{
						bool bAlreadyInSet = false;
						HitActorSet.Add(SampleHitResult.GetActor(), &bAlreadyInSet);

						if (bAlreadyInSet)
						{
							continue;
						}
					}
					OutHitResultArray.Add(SampleHitResult);

					if (SampleHitResult.bBlockingHit)
					{
						LastBlockingHitLocation = SampleHitResult.Location;
					}
				}
				OutTraceEndLocationArray.Add(LastBlockingHitLocation);
			}
			else
			{
				OutTraceEndLocationArray.Add(TraceEnd);
			}
		}
		else
		{
			FHitResult TraceHitResult;
			if (UKismetSystemLibrary::SphereTraceSingle(InWCO, InStart, TraceEnd, InRadius, InTraceTypeQuery, false, InActorFilterArray, InTraceDebugData.DrawDebugType, TraceHitResult, false, InTraceDebugData.TraceColor, InTraceDebugData.TraceHitColor, InTraceDebugData.DrawTime))
			{
				OutHitResultArray.Add(TraceHitResult);
				OutTraceEndLocationArray.Add(TraceEnd);
			}
			else
			{
				OutTraceEndLocationArray.Add(TraceEnd);
			}
		}
	}
	check(OutTraceEndLocationArray.Num() == InTraceNum);
	return OutHitResultArray.Num() > 0;
}

void UGameplayFunctionLibrary::GetTraceEndFromTraceStartAndRotation(const FVector& InStart, const FRotator& InRotation, float InDistance, FVector& OutEnd)
{
	OutEnd = InStart + (InRotation.Vector() * InDistance);
}
//~ End Trace

//~ Begin Visibility
bool UGameplayFunctionLibrary::CheckPawnHasLineOfSightTo(/*const */APawn* InPawn, const AActor* ToActor)
{
	if (InPawn == nullptr || ToActor == nullptr)
	{
		return false;
	}
	if (AController* PawnController = InPawn->GetController())
	{
		return PawnController->LineOfSightTo(ToActor);
	}
	else
	{
		const FVector& PawnViewLocation = InPawn->GetPawnViewLocation();
		FVector TargetLocation = ToActor->GetTargetLocation(InPawn);
		
		FCollisionQueryParams CollisionParms(SCENE_QUERY_STAT(LineOfSight), true, ToActor);
		CollisionParms.AddIgnoredActor(InPawn);

		return !InPawn->GetWorld()->LineTraceTestByChannel(PawnViewLocation, TargetLocation, ECC_Visibility, CollisionParms);
	}
}
//~ End Visibility

//~ Begin Teams
bool UGameplayFunctionLibrary::HasTeamLOS(const UObject* InWCO, const FName& InTeamName, const FVector& InLocation, const bool bAliveOnly, const bool bAnyPlayer)
{
	UWorld* World = InWCO->GetWorld();
	check(World);

	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
	check(IDGameState);

	const TArray<FUniqueSlot>& UniqueSlotArray = IDGameState->GetTeamData(InTeamName).UniqueSlotArray;

	for (const FUniqueSlot& SampleUniqueSlot : UniqueSlotArray)
	{
		if (!bAliveOnly || SampleUniqueSlot.PlayerCharacter)
		{
			//DrawDebugLine(World, SampleUniqueSlot.Character->GetPawnViewLocation(), InLocation, FColor::Green, false, 15.0f);

			const bool bHasLOS = !World->LineTraceTestByChannel(SampleUniqueSlot.PlayerCharacter->GetViewLocation(), InLocation, ECollisionChannel::ECC_Visibility);

			if (bAnyPlayer)
			{
				if (bHasLOS)
				{
					return true;
				}
			}
			else
			{
				if (!bHasLOS)
				{
					return false;
				}
			}
		}
	}
	return false;
}
//~ End Teams

//~ Begin Characters
bool UGameplayFunctionLibrary::IsVolumeOverlappingAnyCharacter(const AVolume* InVolume, TArray<AIDCharacter_Base*> InCharacterArray)
{
	if (InVolume == nullptr)
	{
		return false;
	}
	for (AIDCharacter_Base* SampleCharacter : InCharacterArray)
	{
		if (InVolume->IsOverlappingActor(SampleCharacter))
		{
			return true;
		}
	}
	return false;
}

bool UGameplayFunctionLibrary::IsVolumeOverlappingAllCharacters(const AVolume* InVolume, TArray<AIDCharacter_Base*> InCharacterArray)
{
	if (InVolume == nullptr)
	{
		return false;
	}
	for (AIDCharacter_Base* SampleCharacter : InCharacterArray)
	{
		if (!InVolume->IsOverlappingActor(SampleCharacter))
		{
			return false;
		}
	}
	return true;
}

bool UGameplayFunctionLibrary::IsVolumeOverlappingAllCharactersOfTeam(const AVolume* InVolume, const FName& InTeamName)
{
	if (InVolume == nullptr)
	{
		return false;
	}
	UWorld* World = InVolume->GetWorld();
	check(World);

	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
	check(IDGameState);

	TArray<AIDCharacter_Base*> TeamCharacterArray;
	IDGameState->GetTeamCharacterArray({ InTeamName }, TeamCharacterArray);

	return IsVolumeOverlappingAllCharacters(InVolume, TeamCharacterArray);
}

bool UGameplayFunctionLibrary::IsCharacterInsideWall(ACharacter* InCharacter)
{
	const FVector& CharacterLocation = InCharacter->GetActorLocation();
	const UCapsuleComponent* CapsuleComponent = InCharacter->GetCapsuleComponent();

	EDrawDebugTrace::Type DrawDebugTraceType = /*EDrawDebugTrace::ForDuration*/EDrawDebugTrace::None;
	FHitResult TraceHitResult;
	const bool bBlockingHit = UKismetSystemLibrary::CapsuleTraceSingleForObjects(InCharacter, CharacterLocation, CharacterLocation, CapsuleComponent->GetScaledCapsuleRadius(), CapsuleComponent->GetScaledCapsuleHalfHeight(), { EObjectTypeQuery::ObjectTypeQuery1, EObjectTypeQuery::ObjectTypeQuery2 }, false, { InCharacter }, DrawDebugTraceType, TraceHitResult, true);

	return bBlockingHit;
}

TArray<ACharacter*> UGameplayFunctionLibrary::GetAllCharactersInRadius(const UObject* InWCO, const FVector& InSearchLocation, const float InRadius, TSubclassOf<AIDCharacter_Base> InFilterCharacterClass)
{
	float RadiusSquared = InRadius * InRadius;

	TArray<ACharacter*> OutCharacterArray;

	for (TActorIterator<ACharacter> SampleCharacter(InWCO->GetWorld(), InFilterCharacterClass ? *InFilterCharacterClass : AIDCharacter_Base::StaticClass()); SampleCharacter; ++SampleCharacter)
	{
		float DistanceSquared = (InSearchLocation - SampleCharacter->GetActorLocation()).SizeSquared();

		if (DistanceSquared > RadiusSquared)
		{
			continue;
		}
		OutCharacterArray.Add(*SampleCharacter);
	}
	return OutCharacterArray;
}

TArray<ACharacter*> UGameplayFunctionLibrary::FilterCharactersByVisibility(const UObject* InWCO, const TArray<ACharacter*>& InCharacterArray, const FVector& InCheckLocation, const bool bExcludeVisible)
{
	UWorld* World = InWCO->GetWorld();
	check(World);

	TArray<ACharacter*> OutCharacterArray;

	for (ACharacter* SampleCharacter : InCharacterArray)
	{
		const bool bHasLOS = !World->LineTraceTestByChannel(SampleCharacter->GetPawnViewLocation(), InCheckLocation, ECollisionChannel::ECC_Visibility);

		if (bExcludeVisible ? bHasLOS : !bHasLOS)
		{
			continue;
		}
		OutCharacterArray.Add(SampleCharacter);
	}
	return OutCharacterArray;
}

TArray<ACharacter*> UGameplayFunctionLibrary::FilterCharactersByTeam(const TArray<ACharacter*>& InCharacterArray, const FName& InTeamName, const bool bExcludeTeam)
{
	TArray<ACharacter*> OutCharacterArray;

	for (ACharacter* SampleCharacter : InCharacterArray)
	{
		if (TScriptInterface<ITeamInterface> SampleTeamInterface = SampleCharacter)
		{
			const FName& SampleTeam = SampleTeamInterface->GetTeamIdentity().TeamName;

			if (bExcludeTeam ? SampleTeam == InTeamName : SampleTeam != InTeamName)
			{
				continue;
			}
			OutCharacterArray.Add(SampleCharacter);
		}
	}
	return OutCharacterArray;
}

void UGameplayFunctionLibrary::GetCharacterSaveData(class AIDCharacter_Base* InCharacter, FCharacterSaveData& OutData)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (UIDASC_Character* CharacterASC = InCharacter->GetCharacterASC())
	{
		OutData.bValidTransform = true;
		OutData.Transform = InCharacter->GetActorTransform();
		OutData.Health = CharacterASC->GetHealth();
		OutData.RestorableHealth = CharacterASC->GetRestorableHealth();
		CharacterASC->GetItemArray(OutData.InventoryItemArray);
		OutData.InventoryActiveSlotIndex = CharacterASC->GetActiveSlotIndex();
	}
}

void UGameplayFunctionLibrary::ApplyCharacterSaveData(class AIDCharacter_Base* InCharacter, const FCharacterSaveData& InData)
{
	if (InCharacter == nullptr)
	{
		return;
	}
	if (UIDASC_Character* CharacterASC = InCharacter->GetCharacterASC())
	{
		if (InData.bValidTransform)
		{
			InCharacter->SetActorTransform(InData.Transform);
		}
		CharacterASC->SetHealth(InData.Health);
		CharacterASC->SetRestorableHealth(InData.RestorableHealth);
		CharacterASC->InitializeInventoryDataFromItemArray(InData.InventoryItemArray);
		CharacterASC->TrySwitchToItemBySlotIndex(InData.InventoryActiveSlotIndex);
	}
}
//~ End Characters

//~ Begin Items
AIDItem* UGameplayFunctionLibrary::SpawnItem(const UObject* InWCO, const FInventoryItem& InItem, const FTransform& InTransform, ESpawnActorCollisionHandlingMethod InCollisionHandlingMethod, const bool bSimulatePhysics, const bool bUnLimitedPickUp, const bool bLockPickUp, AIDCharacter_Base* InInstigator, float InInstigatorDropImpulseMul)
{
	UWorld* World = InWCO->GetWorld();
	check(World);
	check(!World->IsNetMode(ENetMode::NM_Client));

	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
	if (IDGameState == nullptr)
	{
		return nullptr;
	}
	const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;
	const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(InItem.ItemName, FString());

	if (ItemData == nullptr)
	{
		UE_LOG(LogGameplay, Error, TEXT("UGameplayFunctionLibrary::SpawnItem() Trying to spawn invalid item!"), *InItem.ItemName.ToString());
		return nullptr;
	}
	AIDItem* SpawnedItem = World->SpawnActorDeferred<AIDItem>(IDGameState->GetClassData().ItemClass, InTransform, nullptr, InInstigator, InCollisionHandlingMethod);
	SpawnedItem->GetItemMeshComponent()->BodyInstance.bSimulatePhysics = bSimulatePhysics;
	SpawnedItem->SetUnLimitedPickUp(bUnLimitedPickUp);
	SpawnedItem->SetLockPickUp(bLockPickUp);
	SpawnedItem->SetInstigatorDropImpulseMul(InInstigatorDropImpulseMul);
	SpawnedItem->SetItem(InItem);
	SpawnedItem->FinishSpawning(FTransform(), true);
	return SpawnedItem;
}

void UGameplayFunctionLibrary::GetItemsInRadius(const UObject* InWCO, const FName& InItemName, TSubclassOf<AIDItem> InFilterItemClass, const FVector& InLocation, float InRadius, TArray<AIDItem*>& OutItemArray)
{
	OutItemArray.Empty();

	TArray<AActor*> NearbyItemArray;
	UKismetSystemLibrary::SphereOverlapActors(InWCO, InLocation, InRadius, {}, InFilterItemClass, {}, NearbyItemArray);

	for (AActor* SampleItemActor : NearbyItemArray)
	{
		AIDItem* SampleItem = Cast<AIDItem>(SampleItemActor);
		check(SampleItem);

		if (SampleItem->GetItem().ItemName == InItemName)
		{
			OutItemArray.Add(SampleItem);
		}
	}
}

AIDItem* UGameplayFunctionLibrary::GetItemFiltered(const UObject* InWCO, TSubclassOf<AIDItem> InFilterItemClass, const bool bFindNearest, FItemFilterData& InFilterData)
{
	if (InWCO == nullptr)
	{
		return nullptr;
	}
	float NearestDistanceSquared = FLT_MAX;
	AIDItem* FilteredItem = nullptr;
	for (TActorIterator<AIDItem> SampleItem(InWCO->GetWorld(), InFilterItemClass ? *InFilterItemClass : AIDItem::StaticClass()); SampleItem; ++SampleItem)
	{
		float SampleDistanceSquared = bFindNearest ? (SampleItem->GetActorLocation() - InFilterData.Location).SizeSquared() : 0.0f;
		InFilterData.RadiusSquared = FMath::Min(InFilterData.RadiusSquared, NearestDistanceSquared);

		if (SampleItem->CheckPassesFilters(InFilterData))
		{
			FilteredItem = *SampleItem;

			if (bFindNearest)
			{
				NearestDistanceSquared = SampleDistanceSquared;
			}
			else
			{
				break;
			}
		}
	}
	return FilteredItem;
}

bool UGameplayFunctionLibrary::TryGiveItemToCharacter(AIDCharacter_Base* InCharacter, const FName& InItemName)
{
	UIDASC_Character* CharacterASC = InCharacter->GetCharacterASC();
	check(!CharacterASC->IsNetMode(ENetMode::NM_Client));
	return CharacterASC->TryGiveItem(FInventoryItem(InItemName, GetExtraDataForItem(CharacterASC, InItemName)));
}

TArray<int32> UGameplayFunctionLibrary::GetExtraDataForItem(const UObject* InWCO, const FName& InItemName)
{
	UWorld* World = InWCO->GetWorld();
	check(World);

	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
	if (IDGameState == nullptr)
	{
		return TArray<int32>();
	}
	const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;
	if (ItemDataTable == nullptr)
	{
		return TArray<int32>();
	}
	const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(InItemName, FString());
	if (ItemData == nullptr)
	{
		return TArray<int32>();
	}
	TArray<int32> OutExtraData;
	switch (ItemData->ItemType)
	{
		case EItemType::Firearm:
		{
			const UDataTable* FirearmDataTable = IDGameState->GetClassData().FirearmDataTable;
			check(FirearmDataTable);

			if (const FFirearmData* FirearmData = FirearmDataTable->FindRow<FFirearmData>(ItemData->ExtraDataTableRow, FString()))
			{
				OutExtraData.Add(FirearmData->MaxMagazineAmmo);
				OutExtraData.Add(FirearmData->MaxReserveAmmo);
			}
			else
			{
				UE_LOG(LogServer, Error, TEXT("GetExtraDataForItem() FirearmData is nullptr!"));
			}
			break;
		}
		case EItemType::Melee:
		{
			break;
		}
		case EItemType::Throwable:
		{
			break;
		}
		case EItemType::Consumable:
		{
			const UDataTable* ConsumableDataTable = IDGameState->GetClassData().ConsumableDataTable;
			check(ConsumableDataTable);

			if (const FConsumableData* ConsumableData = ConsumableDataTable->FindRow<FConsumableData>(ItemData->ExtraDataTableRow, FString()))
			{
				OutExtraData.Add(ConsumableData->MaxCharges);
			}
			else
			{
				UE_LOG(LogServer, Error, TEXT("GetExtraDataForItem() ConsumableData is nullptr!"));
			}
			break;
		}
		case EItemType::Placeable:
		{
			const UDataTable* PlaceableDataTable = IDGameState->GetClassData().PlaceableDataTable;
			check(PlaceableDataTable);

			if (const FPlaceableData* PlaceableData = PlaceableDataTable->FindRow<FPlaceableData>(ItemData->ExtraDataTableRow, FString()))
			{
				OutExtraData.Add(PlaceableData->PlaceMaxCharges);
			}
			else
			{
				UE_LOG(LogServer, Error, TEXT("GetExtraDataForItem() PlaceableData is nullptr!"));
			}
			break;
		}
		case EItemType::Custom:
		{
			// TODO: overridable implementation somewhere for custom type
			break;
		}
		default:
		{
			checkNoEntry();
			break;
		}
	}
	return OutExtraData;
}

int32 UGameplayFunctionLibrary::GetCharacterItemCount(const FName& InItemName, TArray<AIDCharacter_Base*> InCharacterArray)
{
	int32 OutItemCount = 0;
	for (AIDCharacter_Base* SampleCharacter : InCharacterArray)
	{
		UIDASC_Character* CharacterASC = SampleCharacter->GetCharacterASC();
		OutItemCount += CharacterASC->GetItemCount(InItemName);
	}
	return OutItemCount;
}

void UGameplayFunctionLibrary::GetCharactersWithItem(const UObject* InWCO, const FName& InItemName, TSubclassOf<AIDCharacter_Base> InFilterCharacterClass, TArray<AIDCharacter_Base*>& OutCharacterArray)
{
	OutCharacterArray.Empty();
	for (TActorIterator<AIDCharacter_Base> SampleCharacter(InWCO->GetWorld(), InFilterCharacterClass ? *InFilterCharacterClass : AIDCharacter_Base::StaticClass()); SampleCharacter; ++SampleCharacter)
	{
		UIDASC_Character* CharacterASC = SampleCharacter->GetCharacterASC();
		if (CharacterASC->HasItem(InItemName))
		{
			OutCharacterArray.Add(*SampleCharacter);
			continue;
		}
	}
}

void UGameplayFunctionLibrary::GetItemActorArray(const UObject* InWCO, const FName& InItemName, TSubclassOf<AIDItem> InFilterItemClass, TArray<AIDItem*>& OutItemArray, const bool bSkipItemsInAcceptors, const bool bOnlyItemsInAcceptors)
{
	for (TActorIterator<AIDItem> SampleItem(InWCO->GetWorld(), InFilterItemClass ? *InFilterItemClass : AIDItem::StaticClass()); SampleItem; ++SampleItem)
	{
		if (!InItemName.IsNone() && SampleItem->GetItem().ItemName != InItemName)
		{
			continue;
		}
		if (bSkipItemsInAcceptors && SampleItem->GetHoldingAcceptor())
		{
			continue;
		}
		if (bOnlyItemsInAcceptors && !SampleItem->GetHoldingAcceptor())
		{
			continue;
		}
		OutItemArray.Add(*SampleItem);
	}
}

int32 UGameplayFunctionLibrary::RemoveItemsFromCharacters(const UObject* InWCO, const FName& InItemName, int32 InCount, const bool bDrop, TSubclassOf<AIDCharacter_Base> InFilterChClass, const FName& InFilterTeam)
{
	int32 OutRemovedCount = 0;
	for (TActorIterator<AIDCharacter_Base> SampleCh(InWCO->GetWorld(), InFilterChClass ? *InFilterChClass : AIDCharacter_Base::StaticClass()); SampleCh; ++SampleCh)
	{
		if (InCount == 0)
		{
			break; // We removed enough items
		}
		UIDASC_Character* CharacterASC = SampleCh->GetCharacterASC();
		int32 SampleRemovedCount = CharacterASC->RemoveItems(InItemName, InCount, bDrop); // Remove not more than InCount items

		if (InCount > 0) // If we counting items to remove
		{
			InCount -= SampleRemovedCount; // Now we need to remove SampleRemovedCount less
		}
		OutRemovedCount += SampleRemovedCount; // Total removed counter
	}
	return OutRemovedCount;
}

int32 UGameplayFunctionLibrary::RemoveItemsInWorld(const UObject* InWCO, const FName& InItemName, int32 InCount, TSubclassOf<class AIDItem> InFilterItemClass, const bool bSkipItemsInAcceptors, const bool bOnlyItemsInAcceptors)
{
	int32 OutRemovedCount = 0;
	for (TActorIterator<AIDItem> SampleItem(InWCO->GetWorld(), InFilterItemClass ? *InFilterItemClass : AIDItem::StaticClass()); SampleItem; ++SampleItem)
	{
		if (!InItemName.IsNone() && SampleItem->GetItem().ItemName != InItemName)
		{
			continue;
		}
		if (bSkipItemsInAcceptors && SampleItem->GetHoldingAcceptor())
		{
			continue;
		}
		if (bOnlyItemsInAcceptors && !SampleItem->GetHoldingAcceptor())
		{
			continue;
		}
		SampleItem->Destroy();
		++OutRemovedCount;
	}
	return OutRemovedCount;
}
//~ End Items

//~ Begin Effects
FGameplayEffectSpecHandle& UGameplayFunctionLibrary::SetGameplayEffectPeriod(FGameplayEffectSpecHandle& InEffectHandle, float InNewPeriod)
{
	InEffectHandle.Data->Period = InNewPeriod;
	return InEffectHandle;
}
//~ End Effects

//~ Begin FX
void UGameplayFunctionLibrary::CreateWorldFX_Replicated(const UObject* InWCO, const FVector& InLocation, UNiagaraSystem* InNiagaraFX)
{
	check(InWCO);

	if (!InNiagaraFX)
	{
		return;
	}
	if (AIDGameState* IDGameState = InWCO->GetWorld()->GetGameState<AIDGameState>())
	{
		IDGameState->NetMulticast_CreateWorldFX(InLocation, InNiagaraFX);
	}
}
//~ End FX

//~ Begin Explosion
void UGameplayFunctionLibrary::CreateExplosion_Replicated(const UObject* InWCO, float InBaseDamage, float InMinDamage, const FVector& InOrigin, float InInnerRadius, float InOuterRadius, float InDamageFalloff, TSubclassOf<class UIDDamageType_Explosion> InDamageTypeClass, const TArray<AActor*>& InActorsToIgnoreArray, AActor* InDamageCauser, AController* InInstigator, ECollisionChannel InDamagePreventionChannel, UNiagaraSystem* InExplosionFX)
{
	check(InWCO);

	CreateWorldFX_Replicated(InWCO, InOrigin, InExplosionFX);
	UGameplayStatics::ApplyRadialDamageWithFalloff(InWCO, InBaseDamage, InMinDamage, InOrigin, InInnerRadius, InOuterRadius, InDamageFalloff, InDamageTypeClass, InActorsToIgnoreArray, InDamageCauser, InInstigator, InDamagePreventionChannel);
}
//~ End Explosion

//~ Begin Flash
void UGameplayFunctionLibrary::CreateFlash_Replicated(const UObject* InWCO, const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration, UNiagaraSystem* InExplosionFX)
{
	check(InWCO);

	CreateWorldFX_Replicated(InWCO, InLocation, InExplosionFX);
	CreateFlashImpactOnly(InWCO, InLocation, InRadius, InEventInstigator, InFlashCauser, InFlashMaxDuration);
}

void UGameplayFunctionLibrary::CreateFlashImpactOnly(const UObject* InWCO, const FVector& InLocation, const float InRadius, AController* InEventInstigator, AActor* InFlashCauser, float InFlashMaxDuration)
{
	check(InWCO);

	if (AIDGameState* IDGameState = InWCO->GetWorld()->GetGameState<AIDGameState>())
	{
		IDGameState->CreateFlashImpactOnly(InLocation, InRadius, InEventInstigator, InFlashCauser, InFlashMaxDuration);
	}
}
//~ End Flash

//~ Begin Sequencer
void UGameplayFunctionLibrary::PlaySequence_Replicated(ULevelSequencePlayer* InSequencePlayer, const TArray<FName>& InTeamFilterArray)
{
	if (InSequencePlayer == nullptr)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::PlaySequence_Replicated() InSequencePlayer is nullptr!"));
		return;
	}
	if (AIDGameState* IDGameState = InSequencePlayer->GetWorld()->GetGameState<AIDGameState>())
	{
		check(IDGameState->HasAuthority());
		IDGameState->SetupAndPlayReplicatedSequence(InSequencePlayer, InTeamFilterArray);
	}
}
//~ End Sequencer

//~ Begin Damage
float UGameplayFunctionLibrary::ApplyPointDamage(AActor* InSourceActor, AActor* InTargetActor, float InDamage, const FVector& InHitFromDirection, const FHitResult& InHitResult, AController* InInstigator, TSubclassOf<UDamageType> InDamageTypeClass)
{
	if (InTargetActor == nullptr)
	{
		return 0.0f;
	}
	if (InDamage <= 0.0f)
	{
		return 0.0f;
	}

	if (InDamage <= 0.0f)
	{
		return 0.0f;
	}
	const TSubclassOf<UDamageType> ValidDamageTypeClass = InDamageTypeClass ? InDamageTypeClass : TSubclassOf<UDamageType>(UDamageType::StaticClass());
	FPointDamageEvent PointDamageEvent = { InDamage, InHitResult, InHitFromDirection, ValidDamageTypeClass };

	return InTargetActor->TakeDamage(InDamage, PointDamageEvent, InInstigator, InSourceActor);
}

void UGameplayFunctionLibrary::HandleFirearmBulletHit(UIDASC_Base* InShootingASC, const FHitResult& InHitResult, const FFirearmData& InFirearmData)
{
	if (InShootingASC == nullptr)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::HandleFirearmBulletHit() InShootingASC is nullptr!"));
		return;
	}
	check(InShootingASC->IsOwnerActorAuthoritative());

	AActor* HitActor = InHitResult.GetActor();
	if (HitActor && HitActor->CanBeDamaged())
	{
		float DamageFalloff = InFirearmData.ShootDamageFalloffCurve->GetFloatValue(InHitResult.Distance / InFirearmData.ShootMaxRange);
		float AdjustedDamage = InFirearmData.ShootImpactDamage * DamageFalloff;

		if (AdjustedDamage <= 0.0f)
		{
			return;
		}
		APawn* ShootingPawn = InShootingASC->GetOwnerPawn();
		AController* ShootingController = InShootingASC->GetOwnerController();

		FVector Direction = ShootingPawn->GetActorLocation() - HitActor->GetActorLocation();
		Direction.Normalize();

		if (UIDASC_Base* TargetASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(HitActor))
		{
			if (TargetASC->ReceiveDamage(AdjustedDamage, { Direction, InHitResult, InFirearmData.ShootImpactDamageType, ShootingController, ShootingPawn }))
			{
				TargetASC->TryApplyGameplayEffectByClass(InFirearmData.ShootTargetEffectClass);
			}
		}
		else
		{
			ApplyPointDamage(ShootingPawn, HitActor, AdjustedDamage, Direction, InHitResult, ShootingController, InFirearmData.ShootImpactDamageType);
		}
		TryApplyHitImpulse(InHitResult, InFirearmData.ShootImpactImpulseScale);
	}
}

void UGameplayFunctionLibrary::HandleMeleeSwingHit(UIDASC_Character* InSwingingASC, const FHitResult& InHitResult, const FMeleeData& InMeleeData)
{
	if (InSwingingASC == nullptr)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::HandleMeleeSwingHit() InSwingingASC is nullptr!"));
		return;
	}
	check(InSwingingASC->IsOwnerActorAuthoritative());

	AActor* HitActor = InHitResult.GetActor();
	if (HitActor && HitActor->CanBeDamaged())
	{
		const UIDAttributeSet_Character* AttributeSet = InSwingingASC->GetAttributeSet<UIDAttributeSet_Character>();
		check(AttributeSet);

		float AdjustedDamage = InMeleeData.SwingDamage * AttributeSet->GetMeleeDamageMul();

		AIDCharacter_Base* SwingingCharacter = InSwingingASC->GetOwnerCharacter();
		AController* SwingingController = InSwingingASC->GetOwnerController();

		FVector Direction = SwingingCharacter->GetActorLocation() - HitActor->GetActorLocation();
		Direction.Normalize();

		if (UIDASC_Base* TargetASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(HitActor))
		{
			if (TargetASC->ReceiveDamage(AdjustedDamage, { Direction, InHitResult, InMeleeData.SwingImpactDamageType, SwingingController, SwingingCharacter }))
			{
				const bool bRiposting = InSwingingASC->HasMatchingGameplayTag(FIDGameplayTags::Get().State_Riposting);
				if (bRiposting && InMeleeData.BlockData.RiposteTargetEffectClass)
				{
					TargetASC->TryApplyGameplayEffectByClass(InMeleeData.BlockData.RiposteTargetEffectClass);
				}
				if (!bRiposting || InMeleeData.bApplySwingTargetEffectOnRiposte)
				{
					TargetASC->TryApplyGameplayEffectByClass(InMeleeData.SwingTargetEffectClass);
				}
			}
		}
		else
		{
			ApplyPointDamage(SwingingCharacter, HitActor, AdjustedDamage, Direction, InHitResult, SwingingController, InMeleeData.SwingImpactDamageType);
		}
		TryApplyHitImpulse(InHitResult, InMeleeData.SwingImpactImpulseScale);
	}
}

void UGameplayFunctionLibrary::HandleShoveHit(UIDASC_Character* InShovingASC, const FHitResult& InHitResult, const FShoveData& InShoveData)
{
	if (InShovingASC == nullptr)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::HandleShoveHit() InShovingASC is nullptr!"));
		return;
	}
	check(InShovingASC->IsOwnerActorAuthoritative());

	AActor* HitActor = InHitResult.GetActor();
	if (UIDASC_Base* TargetASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(HitActor))
	{
		AIDCharacter_Base* ShovingCharacter = InShovingASC->GetOwnerCharacter();
		FVector Direction = ShovingCharacter->GetActorLocation() - HitActor->GetActorLocation();
		Direction.Normalize();

		const bool bBlocked = TargetASC->ReceiveShove(InShoveData.StumbleDuration, { Direction, InHitResult, InShoveData.StumbleEffectClass, InShovingASC });
	}
	TryApplyHitImpulse(InHitResult, InShoveData.ImpactImpulseScale);
}
//~ End Damage

//~ Begin Interact
bool UGameplayFunctionLibrary::TryStartInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, TScriptInterface<IInteractInterface> InTargetInteractInterface, FInteractData& OutInteractData)
{
	OutInteractData = FInteractData();

	if (InSourceInteractInterface == nullptr || InTargetInteractInterface == nullptr)
	{
		return false;
	}
	float InteractDuration = 0.0f;

	if (InTargetInteractInterface->TryReceiveInteractFrom(InSourceInteractInterface, InteractDuration))
	{
		AIDGameState* IDGameState = Cast<AIDGameState>(UGameplayStatics::GetGameState(InWCO));
		check(IDGameState);

		float TimeSeconds = IDGameState->GetServerWorldTimeSeconds();

		OutInteractData = { Cast<AActor>(InSourceInteractInterface.GetObject()), Cast<AActor>(InTargetInteractInterface.GetObject()), TimeSeconds, TimeSeconds + InteractDuration };

		InSourceInteractInterface->SetInteractData(OutInteractData);
		InTargetInteractInterface->SetInteractData(OutInteractData);
		return true;
	}
	return false;
}

bool UGameplayFunctionLibrary::TryFinishInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, const FVector& InTargetInteractLocation, const bool bWasCancelled)
{
	if (InSourceInteractInterface == nullptr)
	{
		return false;
	}
	AIDGameState* IDGameState = Cast<AIDGameState>(UGameplayStatics::GetGameState(InWCO));
	check(IDGameState);

	const float InteractDistance = IDGameState->K2_GetInteractMaxDistance(InSourceInteractInterface);

	const FInteractData& InteractData = InSourceInteractInterface->GetInteractData();
	const bool bForceCancel = bWasCancelled || (InteractData.SourceActor->GetActorLocation() - InTargetInteractLocation).SizeSquared() > FMath::Square(InteractDistance);

	float TimeSeconds = IDGameState->GetServerWorldTimeSeconds();
	if (InteractData.TargetActor && (bForceCancel || TimeSeconds >= InteractData.FinishTime))
	{
		TScriptInterface<IInteractInterface> TargetInteractInterface = InteractData.TargetActor;
		const bool bFinished = TargetInteractInterface->TryFinishReceiveInteract(bForceCancel);

		if (bFinished)
		{
			InSourceInteractInterface->SetInteractData(FInteractData());

			if (TargetInteractInterface)
			{
				TargetInteractInterface->SetInteractData(FInteractData());
			}
		}
		return bFinished;
	}
	return false;
}

TScriptInterface<IInteractInterface> UGameplayFunctionLibrary::TryGetInteractTargetInLocation(const UObject* InWCO, const FVector& InLocation, const float InRadius, const FTraceDebugData& InTraceDebugData, const TArray<AActor*>& InActorFilterArray)
{
	float RadiusSquared = InRadius * InRadius;

	TArray<FHitResult> TraceHitResultArray;

	UKismetSystemLibrary::SphereTraceMulti(InWCO, InLocation, InLocation, InRadius, TraceTypeQuery_Interact, false, InActorFilterArray, InTraceDebugData.DrawDebugType, TraceHitResultArray, false, InTraceDebugData.TraceColor, InTraceDebugData.TraceHitColor, InTraceDebugData.DrawTime);

	TScriptInterface<IInteractInterface> OutInterface = TScriptInterface<IInteractInterface>();

	float NearestDistanceSquared = FLT_MAX;

	for (const FHitResult& SampleHitResult : TraceHitResultArray)
	{
		AActor* SampleActor = SampleHitResult.GetActor();

		if (TScriptInterface<IInteractInterface> TargetInteractInterface = SampleActor)
		{
			FVector SampleLocation = SampleActor->GetActorLocation();

			float SampleDistanceSquared = FVector::DistSquared(InLocation, SampleLocation);

			if (SampleDistanceSquared < NearestDistanceSquared)
			{
				FHitResult CheckHitResult;

				UKismetSystemLibrary::LineTraceSingle(InWCO, InLocation, SampleLocation, TraceTypeQuery_Interact, false, {}, InTraceDebugData.DrawDebugType, CheckHitResult, false, InTraceDebugData.TraceColor, InTraceDebugData.TraceHitColor, InTraceDebugData.DrawTime);

				if (CheckHitResult.GetActor() == nullptr || CheckHitResult.GetActor() == SampleActor)
				{
					OutInterface = TargetInteractInterface;

					NearestDistanceSquared = SampleDistanceSquared;
				}
			}
		}
	}
	return OutInterface;
}
//~ End Interact

//~ Begin Firearm
float UGameplayFunctionLibrary::GetCharacterFirearmSpread(const UIDASC_Character* InCharacterASC, UCharacterMovementComponent* InCharacterMovement, const FFirearmData& InFirearmData, const bool bWithLastTimeShootAdditive)
{
	FVector CharacterVelocity = InCharacterMovement->Velocity;

	if (InCharacterMovement->IsFalling())
	{
		CharacterVelocity *= 2.0f;
	}
	//float MaxWalkSpeedSquared = InCharacterMovement->MaxWalkSpeed * InCharacterMovement->MaxWalkSpeed;
	float MaxWalkSpeedSquared = 600.0f * 600.0f;
	float MoveSpeedValue = FMath::Clamp(CharacterVelocity.SizeSquared() / (MaxWalkSpeedSquared * 2.0f), 0.0f, 1.0f);
	float SpreadMultiplier = FMath::Lerp(InFirearmData.SpreadMultiplierMin, InFirearmData.SpreadMultiplierMax, MoveSpeedValue);
	float OutSpread = (InCharacterMovement->IsCrouching() ? InFirearmData.SpreadBaseCrouched : InFirearmData.SpreadBase) * SpreadMultiplier;

	if (bWithLastTimeShootAdditive)
	{
		OutSpread += GetCharacterFirearmLastTimeShootSpreadAdditive(InCharacterASC, InFirearmData);
	}
	if (InCharacterASC->GetTagCount(FIDGameplayTags::Get().State_Aiming) > 0)
	{
		OutSpread *= 0.4f;
	}
	return OutSpread;
}

float UGameplayFunctionLibrary::GetCharacterFirearmLastTimeShootSpreadAdditive(const UIDASC_Character* InCharacterASC, const FFirearmData& InFirearmData)
{
	if (InCharacterASC == nullptr)
	{
		return 0.0f;
	}
	float LastFirearmShootTime = InCharacterASC->GetLastFirearmShootTime();

	UWorld* World = InCharacterASC->GetWorld();
	check(World);

	float LastFirearmShootTimePassed = World->GetTimeSeconds() - LastFirearmShootTime;

	if (LastFirearmShootTimePassed < 0.2f)
	{
		return (0.2f - LastFirearmShootTimePassed) * InFirearmData.SpreadPostShootAdditive;
	}
	return 0.0f;
}
//~ End Firearm

//~ Begin Animation
void UGameplayFunctionLibrary::AddControllerViewRotation(AController* InController, const FRotator& InDeltaRotation)
{
	const FRotator& OldRotation = InController->GetControlRotation();

	/*FRotator NewRotation = FRotator(FQuat(OldRotation) * FQuat(InDeltaRotation));

	NewRotation.Roll = 0.0f;

	InController->SetControlRotation(NewRotation); */

	//FRotator NewRotation = OldRotation + InDeltaRotation;

	//AIDPlayerCameraManager* PlayerCameraManager = GetLocalPlayerCameraManager(InController);

	//check(PlayerCameraManager);

	//PlayerCameraManager->LimitViewRotation(NewRotation);

	InController->SetControlRotation(OldRotation + InDeltaRotation);
}

void UGameplayFunctionLibrary::TurnControllerViewRotationToLocation(AController* InController, const FVector& InTargetLocation, float InAlpha)
{
	FVector CurrentLocation; FRotator CurrentRotation;

	InController->GetActorEyesViewPoint(CurrentLocation, CurrentRotation);

	FQuat NewQuat = FQuat::Slerp(FQuat(CurrentRotation), (InTargetLocation - CurrentLocation).ToOrientationQuat(), InAlpha);

	InController->SetControlRotation(FRotator(NewQuat));
}
//~ End Animation

//~ Begin DataTable
bool UGameplayFunctionLibrary::TryGetItemDataFromItemName(const UObject* InWCO, const FName& InItemName, FItemData& OutItemData)
{
	AIDGameState* IDGameState = InWCO->GetWorld()->GetGameState<AIDGameState>();

	check(IDGameState);

	const UDataTable* ItemDataTable = IDGameState->GetClassData().ItemDataTable;

	check(ItemDataTable);

	const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(InItemName, FString());

	if (ItemData)
	{
		OutItemData = *ItemData;

		return true;
	}
	else
	{
		return false;
	}
}

bool UGameplayFunctionLibrary::TryGetItemData(const FItemCache& InItemCache, FItemData& OutItemData)
{
	if (InItemCache.ItemData)
	{
		OutItemData = *InItemCache.ItemData;

		return true;
	}
	else
	{
		return false;
	}
}

bool UGameplayFunctionLibrary::TryGetFirearmData(const FItemCache& InItemCache, FFirearmData& OutFirearmData)
{
	if (InItemCache.FirearmData)
	{
		OutFirearmData = *InItemCache.FirearmData;

		return true;
	}
	else
	{
		return false;
	}
}

bool UGameplayFunctionLibrary::TryGetMeleeData(const FItemCache& InItemCache, FMeleeData& OutMeleeData)
{
	if (InItemCache.MeleeData)
	{
		OutMeleeData = *InItemCache.MeleeData;

		return true;
	}
	else
	{
		return false;
	}
}

bool UGameplayFunctionLibrary::TryGetThrowableData(const FItemCache& InItemCache, FThrowableData& OutThrowableData)
{
	if (InItemCache.ThrowableData)
	{
		OutThrowableData = *InItemCache.ThrowableData;

		return true;
	}
	else
	{
		return false;
	}
}

bool UGameplayFunctionLibrary::TryGetConsumableData(const FItemCache& InItemCache, FConsumableData& OutConsumableData)
{
	if (InItemCache.ConsumableData)
	{
		OutConsumableData = *InItemCache.ConsumableData;

		return true;
	}
	else
	{
		return false;
	}
}

bool UGameplayFunctionLibrary::TryGetPlaceableData(const FItemCache& InItemCache, FPlaceableData& OutPlaceableData)
{
	if (InItemCache.PlaceableData)
	{
		OutPlaceableData = *InItemCache.PlaceableData;

		return true;
	}
	else
	{
		return false;
	}
}

const FCharacterClassData& UGameplayFunctionLibrary::GetCharacterClassData(const UObject* InWCO, const FName& InClassName)
{
	if (AIDGameState* IDGameState = InWCO->GetWorld()->GetGameState<AIDGameState>())
	{
		if (const UDataTable* DataTable = IDGameState->GetClassData().CharacterClassDataTable)
		{
			if (const FCharacterClassData* ClassData = DataTable->FindRow<FCharacterClassData>(InClassName, FString()))
			{
				return *ClassData;
			}
		}
	}
	UE_LOG(LogGameplay, Error, TEXT("GetCharacterClassData() invalid or unknown class %s!"), *InClassName.ToString());

	return FDefaultCharacterClassData::Invalid;
}
//~ End DataTable

//~ Begin Physics
void UGameplayFunctionLibrary::TryApplyHitImpulse(const FHitResult& InHitResult, float InImpulseScale)
{
	if (InImpulseScale <= 0.0f)
	{
		return;
	}
	if (UPrimitiveComponent* HitComponent = InHitResult.GetComponent())
	{
		if (HitComponent->IsSimulatingPhysics())
		{
			FVector FinalImpulse = InHitResult.TraceEnd - InHitResult.TraceStart;
			FinalImpulse.Normalize();
			FinalImpulse *= InImpulseScale * 1000.0f;
			HitComponent->AddImpulseAtLocation(FinalImpulse, InHitResult.Location);
		}
	}
}
//~ End Physics

//~ Begin Preview
void UGameplayFunctionLibrary::GetPreviewActorTransform(AIDPreview* InPreviewActor, APawn* InOwnerPawn, float InMaxEmplaceDistance, float InValidFloorZ, ETraceTypeQuery InTraceTypeQuery, FTransform& OutTransform, bool& OutCanBePlaced)
{
	const FRotator& TraceRotation = InOwnerPawn->GetBaseAimRotation();
	const FVector& TraceStart = InOwnerPawn->GetPawnViewLocation();
	const FVector& TraceEnd = TraceStart + (TraceRotation.Vector() * InMaxEmplaceDistance);

	EDrawDebugTrace::Type DrawDebugTraceType = EDrawDebugTrace::None;
	FHitResult TraceHitResult;

	const bool bBlockingHit = UKismetSystemLibrary::SphereTraceSingle(InOwnerPawn, TraceStart, TraceEnd, 32.0f, InTraceTypeQuery, false, { InPreviewActor, InOwnerPawn }, DrawDebugTraceType, TraceHitResult, true, FLinearColor::Yellow, FLinearColor::Green, 1.0f);
	FQuat OutQuat = FQuat(FRotator(0.0f, InPreviewActor->IsUsingControllerYaw() ? TraceRotation.Yaw : 0.0f, 0.0f) + InPreviewActor->GetPreviewRotationOffset());

	FVector OutLocation = TraceEnd;
	bool bPreviewOverlap = false;

	if (bBlockingHit)
	{
		//const bool bNormalX = FVector::DotProduct(TraceHitResult.ImpactNormal, FVector::ForwardVector) > 0.5f;
		//const FVector& RotatedNormal = (bNormalX ? FRotator(-90.0f, 0.0f, 0.0f) : FRotator(0.0f, 0.0f, 90.0f)).RotateVector(TraceHitResult.ImpactNormal);
	
		const FQuat& NormalQuat = TraceHitResult.ImpactNormal.ToOrientationQuat();
		const FQuat& RotatedNormalQuat = NormalQuat * FQuat(FRotator(-90.0f, 0.0f, 0.0f));

		OutQuat = RotatedNormalQuat * OutQuat;
		OutLocation = TraceHitResult.ImpactPoint + TraceHitResult.ImpactNormal;

		//DrawDebugLine(InPreviewActor->GetWorld(), OutLocation, OutLocation + RotatedNormalQuat.Vector() * 50.0f, FColor::Green, false, 15.0f);

		TSet<UPrimitiveComponent*> OverlappingComponentSet;
		InPreviewActor->GetBoundsComponent()->GetOverlappingComponents(OverlappingComponentSet);
		bPreviewOverlap = !OverlappingComponentSet.IsEmpty();
	}
	OutTransform = FTransform(OutQuat, OutLocation);
	OutCanBePlaced = bBlockingHit && !bPreviewOverlap && FVector::DotProduct(TraceHitResult.ImpactNormal, FVector::UpVector) > InValidFloorZ;
}
//~ End Preview

//~ Begin Utility
void UGameplayFunctionLibrary::GetActorArrayLocationArray(const TArray<AActor*>& InActorArray, TArray<FVector>& OutLocationArray)
{
	OutLocationArray.Empty(InActorArray.Num());

	for (AActor* SampleActor : InActorArray)
	{
		if (SampleActor)
		{
			OutLocationArray.Add(SampleActor->GetActorLocation());
		}
	}
}

void UGameplayFunctionLibrary::GetActorAllMaterialsMap(AActor* InActor, TMap<UPrimitiveComponent*, FPrimitiveMaterialData>& OutMaterialMap)
{
	OutMaterialMap.Empty();

	TArray<UPrimitiveComponent*> PrimitiveComponentArray;

	InActor->GetComponents<UPrimitiveComponent>(PrimitiveComponentArray);

	for (UPrimitiveComponent* SamplePrimitiveComponent : PrimitiveComponentArray)
	{
		FPrimitiveMaterialData& SamplePrimitiveMaterialData = OutMaterialMap.FindOrAdd(SamplePrimitiveComponent);

		for (int32 SampleIndex = 0; SampleIndex < SamplePrimitiveComponent->GetNumMaterials(); ++SampleIndex)
		{
			UMaterialInterface* SampleMaterial = SamplePrimitiveComponent->GetMaterial(SampleIndex);

			SamplePrimitiveMaterialData.MaterialArray.Add(SampleMaterial);
		}
	}
}

void UGameplayFunctionLibrary::ApplyPrimitiveMaterialData(UPrimitiveComponent* InPrimitiveComponent, const FPrimitiveMaterialData& InPrimitiveMaterialData)
{
	for (int32 SampleIndex = 0; SampleIndex < InPrimitiveComponent->GetNumMaterials(); ++SampleIndex)
	{
		if (InPrimitiveMaterialData.MaterialArray.IsValidIndex(SampleIndex))
		{
			InPrimitiveComponent->SetMaterial(SampleIndex, InPrimitiveMaterialData.MaterialArray[SampleIndex]);
		}
	}
}

void UGameplayFunctionLibrary::ApplyActorAllMaterialsMap(AActor* InActor, const TMap<UPrimitiveComponent*, FPrimitiveMaterialData>& InMaterialMap)
{
	TArray<UPrimitiveComponent*> PrimitiveComponentArray;

	InActor->GetComponents<UPrimitiveComponent>(PrimitiveComponentArray);

	for (UPrimitiveComponent* SamplePrimitiveComponent : PrimitiveComponentArray)
	{
		if (const FPrimitiveMaterialData* SamplePrimitiveMaterialData = InMaterialMap.Find(SamplePrimitiveComponent))
		{
			ApplyPrimitiveMaterialData(SamplePrimitiveComponent, *SamplePrimitiveMaterialData);
		}
	}
}

void UGameplayFunctionLibrary::SetActorAllMaterials(AActor* InActor, UMaterialInterface* InMaterial)
{
	TArray<UPrimitiveComponent*> PrimitiveComponentArray;

	InActor->GetComponents<UPrimitiveComponent>(PrimitiveComponentArray);

	for (UPrimitiveComponent* SamplePrimitiveComponent : PrimitiveComponentArray)
	{
		for (int32 SampleIndex = 0; SampleIndex < SamplePrimitiveComponent->GetNumMaterials(); ++SampleIndex)
		{
			SamplePrimitiveComponent->SetMaterial(SampleIndex, InMaterial);
		}
	}
}

bool UGameplayFunctionLibrary::CheckActorFacingSameDirection(AActor* InFirstActor, AActor* InSecondActor, const float InMaxAngleCos)
{
	const FVector& FirstDirection = InFirstActor->GetActorForwardVector();

	const FVector& SecondDirection = InSecondActor->GetActorForwardVector();

	return FVector::DotProduct(FirstDirection, SecondDirection) > InMaxAngleCos;
}
//~ End Utility

//~ Begin Path
void UGameplayFunctionLibrary::GetNavMeshPathLengthArray(const UObject* InWCO, const TArray<FVector>& InLocationArray, const FVector& InPathEnd, TArray<float>& OutPathLengthArray)
{
	OutPathLengthArray.Empty(InLocationArray.Num());
	
	for (const FVector& SamplePathStart : InLocationArray)
	{
		FVector ProjectedPathStart, ProjectedPathEnd;

		OutPathLengthArray.Add(GetNavMeshPathLength(InWCO, SamplePathStart, InPathEnd, ProjectedPathStart, ProjectedPathEnd));
	}
}

double UGameplayFunctionLibrary::GetNavMeshPathLength(const UObject* InWCO, const FVector& InPathStart, const FVector& InPathEnd, FVector& OutProjectedPathStart, FVector& OutProjectedPathEnd)
{
	UWorld* World = InWCO->GetWorld();
	check(World);

	UNavigationSystemV1* NavigationSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(World);
	check(NavigationSystem);

	FNavLocation LocationStart, LocationEnd;
	if (!NavigationSystem->ProjectPointToNavigation(InPathStart, LocationStart))
	{
		return -1.0f;
	}
	if (!NavigationSystem->ProjectPointToNavigation(InPathEnd, LocationEnd))
	{
		return -1.0f;
	}
	OutProjectedPathStart = LocationStart.Location;
	OutProjectedPathEnd = LocationEnd.Location;

	FVector::FReal OutPathLength;
	NavigationSystem->GetPathLength(OutProjectedPathStart, OutProjectedPathEnd, OutPathLength);
	return OutPathLength;
}

float UGameplayFunctionLibrary::GetPathNodeWeightedFraction(const UObject* InWCO, const FVector& InCheckLocation, const TArray<APathNode*>& InSortedPathNodeArray)
{
	TArray<float> SortedPathNodeDistanceSquaredArray;

	int32 NearestPathNodeIndex = INDEX_NONE;

	float NearestPathNodeDistanceSquared = FLT_MAX;

	for (int32 SampleIndex = 0; SampleIndex < InSortedPathNodeArray.Num(); ++SampleIndex)
	{
		APathNode* SamplePathNode = InSortedPathNodeArray[SampleIndex];

		float SampleDistanceSquared = (SamplePathNode->GetActorLocation() - InCheckLocation).SizeSquared();

		if (SampleDistanceSquared < NearestPathNodeDistanceSquared)
		{
			NearestPathNodeIndex = SampleIndex;

			NearestPathNodeDistanceSquared = SampleDistanceSquared;
		}
		SortedPathNodeDistanceSquaredArray.Add(SampleDistanceSquared);
	}
	check(InSortedPathNodeArray.IsValidIndex(NearestPathNodeIndex));

	int32 SecondNearestPathNodeIndex = INDEX_NONE;

	float SecondNearestPathNodeDistanceSquared = FLT_MAX;

	int32 PreviousPathNodeIndex = NearestPathNodeIndex - 1;

	if (InSortedPathNodeArray.IsValidIndex(PreviousPathNodeIndex))
	{
		if (SortedPathNodeDistanceSquaredArray[PreviousPathNodeIndex] < SecondNearestPathNodeDistanceSquared)
		{
			SecondNearestPathNodeIndex = PreviousPathNodeIndex;

			SecondNearestPathNodeDistanceSquared = SortedPathNodeDistanceSquaredArray[PreviousPathNodeIndex];
		}
	}
	int32 NextPathNodeIndex = NearestPathNodeIndex + 1;

	if (InSortedPathNodeArray.IsValidIndex(NextPathNodeIndex))
	{
		if (SortedPathNodeDistanceSquaredArray[NextPathNodeIndex] < SecondNearestPathNodeDistanceSquared)
		{
			SecondNearestPathNodeIndex = NextPathNodeIndex;

			SecondNearestPathNodeDistanceSquared = SortedPathNodeDistanceSquaredArray[NextPathNodeIndex];
		}
	}
	if (SecondNearestPathNodeIndex == INDEX_NONE)
	{
		return InSortedPathNodeArray[NearestPathNodeIndex]->GetPathFraction();
	}
	float NearestPathNodeDistanceSquaredSum = NearestPathNodeDistanceSquared + SecondNearestPathNodeDistanceSquared;

	float NearestPathNodeWeight = (1.0f - NearestPathNodeDistanceSquared / NearestPathNodeDistanceSquaredSum);

	float SecondNearestPathNodeWeight = (1.0f - SecondNearestPathNodeDistanceSquared / NearestPathNodeDistanceSquaredSum);

	float OutWeightedFraction = NearestPathNodeWeight * InSortedPathNodeArray[NearestPathNodeIndex]->GetPathFraction() + SecondNearestPathNodeWeight * InSortedPathNodeArray[SecondNearestPathNodeIndex]->GetPathFraction();

	/*float OutWeightedFraction = 0.0f;

	float TotalDistanceSquared = 0.0f;

	int32 RangeStart = FMath::Max(NearestPathNodeIndex - 1, 0);

	int32 RangeEnd = FMath::Min(NearestPathNodeIndex + 1, InSortedPathNodeArray.Num() - 1);

	for (int32 SampleIndex = RangeStart; SampleIndex <= RangeEnd; ++SampleIndex)
	{
		float SampleDistanceSquared = SortedPathNodeDistanceSquaredArray[SampleIndex];

		TotalDistanceSquared += SampleDistanceSquared;
	}
	check(RangeEnd - RangeStart > 0);

	float ExtraScale = 1.0f / (float)(RangeEnd - RangeStart);

	for (int32 SampleIndex = RangeStart; SampleIndex <= RangeEnd; ++SampleIndex)
	{
		APathNode* SamplePathNode = InSortedPathNodeArray[SampleIndex];

		float SampleDistanceSquared = SortedPathNodeDistanceSquaredArray[SampleIndex];

		OutWeightedFraction += (1.0f - SampleDistanceSquared / TotalDistanceSquared) * ExtraScale * SamplePathNode->GetPathFraction();
	}*/
	return OutWeightedFraction;
}
//~ End Path

//~ Begin Audio
/*void UGameplayFunctionLibrary::PlaySoundAtLocation(const UObject* WorldContextObject, class USoundBase* InSound, FVector InLocation, FRotator InRotation, float InVolumeMultiplier, float InPitchMultiplier, float InStartTime, USoundAttenuation* InAttenuationSettings, USoundConcurrency* InConcurrencySettings, const AActor* InOwningActor, TArray<FAudioParameter> InParameterArray)
{
	if (!InSound || !GEngine || !GEngine->UseSound())
	{
		return;
	}
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);

	if (!World || !World->bAllowAudioPlayback || World->IsNetMode(NM_DedicatedServer))
	{
		return;
	}
	if (FAudioDeviceHandle AudioDevice = World->GetAudioDevice())
	{
		TArray<FAudioParameter> Params;

		if (InitialParams)
		{
			Params.Append(InitialParams->AudioParams);
		}
		const AActor* ActiveSoundOwner = InOwningActor ? InOwningActor : GameplayStatics::GetActorOwnerFromWorldContextObject(WorldContextObject);

		UActorSoundParameterInterface::Fill(ActiveSoundOwner, Params);

		AudioDevice->PlaySoundAtLocation(InSound, World, InVolumeMultiplier, InPitchMultiplier, InStartTime, InLocation, InRotation, InAttenuationSettings, InConcurrencySettings, &InParameterArray, InActiveSoundOwner);
	}
}*/
//~ End Audio

//~ Begin Input
void UGameplayFunctionLibrary::AddEnhancedInputMappingContextTo(APlayerController* InPlayerController, const UInputMappingContext* InMappingContext, int32 InPriority, const FModifyContextOptions& InOptions)
{
	if (InPlayerController == nullptr)
	{
		return;
	}
	if (ULocalPlayer* LocalPlayer = InPlayerController->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->AddMappingContext(InMappingContext, InPriority, InOptions);
		}
	}
}

void UGameplayFunctionLibrary::RemoveEnhancedInputMappingContextFrom(APlayerController* InPlayerController, const UInputMappingContext* InMappingContext, const FModifyContextOptions& InOptions)
{
	if (InPlayerController == nullptr)
	{
		return;
	}
	if (ULocalPlayer* LocalPlayer = InPlayerController->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->RemoveMappingContext(InMappingContext, InOptions);
		}
	}
}

/*void UGameplayFunctionLibrary::GetAllPlayerMappableActionKeyMappingsFromConfig(UPlayerMappableInputConfig* InConfig, TArray<FEnhancedActionKeyMapping>& OutMappings)
{
	OutMappings.Empty();

	const TMap<TObjectPtr<UInputMappingContext>, int32>& ContextWithPriorityMap = InConfig->GetMappingContexts();

	for (const TPair<TObjectPtr<UInputMappingContext>, int32>& SampleContextWithPriority : ContextWithPriorityMap)
	{
		const TArray<FEnhancedActionKeyMapping>& SampleMappingArray = SampleContextWithPriority.Key->GetMappings();
		
		for (const FEnhancedActionKeyMapping& SampleMapping : SampleMappingArray)
		{
			OutMappings.Add(SampleMapping);
		}
	}
}*/

void UGameplayFunctionLibrary::GetActionMappedKeyDisplayName(APlayerController* InPlayerController, const UInputAction* InInputAction, const bool bLongDisplayName, FText& OutDisplayName)
{
	if (InPlayerController == nullptr)
	{
		return;
	}
	if (ULocalPlayer* LocalPlayer = InPlayerController->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			TArray<FKey> MappedKeys = Subsystem->QueryKeysMappedToAction(InInputAction);

			if (MappedKeys.Num() > 0)
			{
				OutDisplayName = MappedKeys[0].GetDisplayName(bLongDisplayName);
			}
		}
	}
}
//~ End Input
