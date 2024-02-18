// Scientific Ways

#include "Gameplay/GameplayFunctionLibrary.h"

#include "Animation/Types_Animation.h"
#include "Animation/SkeletalMeshActor.h"

#include "Assets/Addons/GameModeDataAsset.h"
#include "Assets/Inventory/AmmoDataAsset.h"
#include "Assets/Inventory/ItemDataAsset.h"
#include "Assets/Inventory/MeleeDataAsset.h"
#include "Assets/Inventory/WeaponDataAsset.h"
#include "Assets/Inventory/FirearmDataAsset.h"
#include "Assets/Inventory/PlaceableDataAsset.h"
#include "Assets/Inventory/ThrowableDataAsset.h"
#include "Assets/Inventory/ConsumableDataAsset.h"
#include "Assets/Inventory/CollectableDataAsset.h"

#include "Camera/IDPlayerCameraManager.h"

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
#include "Gameplay/Types_Gameplay.h"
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

#include "Interfaces/PercentageInterface.h"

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
	return FTeamIdentity::None;
}

const FTeamIdentity& UGameplayFunctionLibrary::TryGetActorTeamIdentityFromClass(TSubclassOf<AActor> InActorClass)
{
	return TryGetActorTeamIdentity(InActorClass.GetDefaultObject());
}

const FTeamDefinition& UGameplayFunctionLibrary::TryGetTeamDefinitionForTeam(const UObject* InWCO, const FName& InTeamName)
{
	UWorld* World = InWCO->GetWorld();
	check(World);

	if (AIDGameState_Base* IDGameState_Base = World->GetGameState<AIDGameState_Base>())
	{
		return IDGameState_Base->GetTeamDefinition(InTeamName);
	}
	return FTeamDefinition::None;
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
	OutSourceColor = TryGetTeamDefinitionForTeam(InWCO, TryGetActorTeamIdentity(InInstigatorPawn).TeamName).PrimaryColor;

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
	OutTargetColor = TryGetTeamDefinitionForTeam(InWCO, (InDiedPlayerState ? TryGetActorTeamIdentity(InDiedPlayerState) : TryGetActorTeamIdentityFromClass(InDiedPawnClass)).TeamName).PrimaryColor;
	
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
	OutSourceColor = TryGetTeamDefinitionForTeam(InWCO, TryGetActorTeamIdentity(InInstigatorPawn).TeamName).PrimaryColor;

	OutEventText = LOCTEXT("Incapped", "incapped");
	OutEventImage = nullptr;
	OutEventColor = { 1.0f, 0.4f, 0.0f, 0.8f };

	AIDPlayerState* IncappedPlayerState = InPlayerCharacter ? InPlayerCharacter->GetPlayerState<AIDPlayerState>() : nullptr;
	OutTargetText = FText::FromString(IncappedPlayerState ? IncappedPlayerState->GetPlayerName() : InPlayerCharacter->GetPawnBotName());
	OutTargetColor = TryGetTeamDefinitionForTeam(InWCO, TryGetActorTeamIdentity(InPlayerCharacter).TeamName).PrimaryColor;
}

void UGameplayFunctionLibrary::BuildSourceToTargetEvent_Revived(
	const UObject* InWCO,
	APlayerCharacter* InRevivedCharacter,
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
	OutSourceColor = TryGetTeamDefinitionForTeam(InWCO, InInstigatorPlayerCharacter->GetTeamName()).PrimaryColor;

	OutEventText = LOCTEXT("Revived", "revived");
	OutEventImage = nullptr;
	OutEventColor = { 0.75f, 1.0f, 0.25f, 0.8f };

	AIDPlayerState* RevivedPlayerState = InRevivedCharacter ? InRevivedCharacter->GetPlayerState<AIDPlayerState>() : nullptr;
	OutTargetText = FText::FromString(RevivedPlayerState ? RevivedPlayerState->GetPlayerName() : InRevivedCharacter->GetPawnBotName());
	OutTargetColor = TryGetTeamDefinitionForTeam(InWCO, InRevivedCharacter->GetTeamName()).PrimaryColor;
}
#undef LOCTEXT_NAMESPACE
//~ End Info

//~ Begin Teams
bool UGameplayFunctionLibrary::IsEqualTeamIdentity(const FTeamIdentity& InA, const FTeamIdentity& InB)
{
	return InA == InB;
}
//~ End Teams

//~ Begin Trace
bool UGameplayFunctionLibrary::SphereTraceAdvanced(const UObject* InWCO, bool bInMulti, bool bInHitActorOnce, FVector InStart, FRotator InBaseDirection, ETraceTypeQuery InTraceTypeQuery, const FTraceDebugData& InTraceDebugData, int32 InTraceNum, float InRadius, float InMaxSpread, float InMaxRange, const TArray<AActor*>& InActorFilterArray, TArray<FVector>& OutTraceEndLocationArray, TArray<FHitResult>& OutHitResultArray)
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
		
		if (bInMulti) // BUG: InActorFilterArray does not work?
		{
			TArray<FHitResult> TraceHitResultArray;
			UKismetSystemLibrary::SphereTraceMulti(InWCO, InStart, TraceEnd, InRadius, InTraceTypeQuery, false, InActorFilterArray, InTraceDebugData.DrawDebugType, TraceHitResultArray, false, InTraceDebugData.TraceColor, InTraceDebugData.TraceHitColor, InTraceDebugData.DrawTime);
			if (TraceHitResultArray.Num() > 0)
			{
				FVector& LastBlockingHitLocation = TraceHitResultArray[0].Location;

				TSet<AActor*> HitActorSet;
				for (const FHitResult& SampleHitResult : TraceHitResultArray)
				{
					if (bInHitActorOnce)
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
				OutTraceEndLocationArray.Add(TraceHitResult.Location);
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
bool UGameplayFunctionLibrary::CheckPawnHasLineOfSightTo(const APawn* InPawn, const AActor* ToActor)
{
	if (InPawn == nullptr || ToActor == nullptr)
	{
		return false;
	}
	if (const AController* PawnController = InPawn->GetController())
	{
		return PawnController->LineOfSightTo(ToActor);
	}
	else
	{
		const FVector& PawnViewLocation = InPawn->GetPawnViewLocation();
		FVector TargetLocation = ToActor->GetTargetLocation(const_cast<APawn*>(InPawn));

		FCollisionQueryParams CollisionParms(SCENE_QUERY_STAT(LineOfSight), true, ToActor);
		CollisionParms.AddIgnoredActor(InPawn);

		return !InPawn->GetWorld()->LineTraceTestByChannel(PawnViewLocation, TargetLocation, ECC_Visibility, CollisionParms);
	}
}

bool UGameplayFunctionLibrary::CheckPawnArrayHasLineOfSightTo(const TArray<APawn*> InPawnArray, const AActor* ToActor, const bool bCheckAllPawnsHasLOS)
{
	for (const APawn* SamplePawn : InPawnArray)
	{
		if (CheckPawnHasLineOfSightTo(SamplePawn, ToActor))
		{
			if (!bCheckAllPawnsHasLOS)
			{
				return true;
			}
		}
		else
		{
			if (bCheckAllPawnsHasLOS)
			{
				return false;
			}
		}
	}
	return bCheckAllPawnsHasLOS;
}
//~ End Visibility

//~ Begin Characters
bool UGameplayFunctionLibrary::IsCharacterInsideWall(AIDCharacter_Base* InCharacter)
{
	const FVector& CharacterLocation = InCharacter->GetActorLocation();
	const UCapsuleComponent* CapsuleComponent = InCharacter->GetCapsuleComponent();

	EDrawDebugTrace::Type DrawDebugTraceType = /*EDrawDebugTrace::ForDuration*/EDrawDebugTrace::None;
	FHitResult TraceHitResult;
	const bool bBlockingHit = UKismetSystemLibrary::CapsuleTraceSingleForObjects(InCharacter, CharacterLocation, CharacterLocation, CapsuleComponent->GetScaledCapsuleRadius(), CapsuleComponent->GetScaledCapsuleHalfHeight(), { EObjectTypeQuery::ObjectTypeQuery1, EObjectTypeQuery::ObjectTypeQuery2 }, false, { InCharacter }, DrawDebugTraceType, TraceHitResult, true);

	return bBlockingHit;
}

TArray<AIDCharacter_Base*> UGameplayFunctionLibrary::FilterCharactersByVisibility(const UObject* InWCO, const TArray<AIDCharacter_Base*>& InCharacterArray, const FVector& InCheckLocation, const bool bInExcludeVisible)
{
	UWorld* World = InWCO->GetWorld();
	check(World);

	TArray<AIDCharacter_Base*> OutCharacterArray;

	for (AIDCharacter_Base* SampleCharacter : InCharacterArray)
	{
		const bool bHasLOS = !World->LineTraceTestByChannel(SampleCharacter->GetPawnViewLocation(), InCheckLocation, ECollisionChannel::ECC_Visibility);
		if (bInExcludeVisible == bHasLOS)
		{
			continue;
		}
		OutCharacterArray.Add(SampleCharacter);
	}
	return OutCharacterArray;
}

TArray<AIDCharacter_Base*> UGameplayFunctionLibrary::FilterCharactersByTeam(const TArray<AIDCharacter_Base*>& InCharacterArray, const FName& InTeamName, const bool bInExcludeTeam)
{
	TArray<AIDCharacter_Base*> OutCharacterArray;

	for (AIDCharacter_Base* SampleCharacter : InCharacterArray)
	{
		const FName& SampleTeam = SampleCharacter->GetTeamName();

		if (bInExcludeTeam == (SampleTeam == InTeamName))
		{
			continue;
		}
		OutCharacterArray.Add(SampleCharacter);
	}
	return OutCharacterArray;
}

TArray<AIDCharacter_Base*> UGameplayFunctionLibrary::FilterCharactersByHumanity(const TArray<AIDCharacter_Base*>& InCharacterArray, const bool bInExcludeHumans)
{
	TArray<AIDCharacter_Base*> OutCharacterArray;

	for (AIDCharacter_Base* SampleCharacter : InCharacterArray)
	{
		if (bInExcludeHumans == SampleCharacter->IsPlayerControlled())
		{
			continue;
		}
		OutCharacterArray.Add(SampleCharacter);
	}
	return OutCharacterArray;
}

void UGameplayFunctionLibrary::GetCharacterSaveData(AIDCharacter_Base* InCharacter, FCharacterSaveData& OutData)
{
	OutData = FCharacterSaveData();

	if (InCharacter == nullptr || !InCharacter->IsAlive())
	{
		return;
	}
	if (UIDASC_Character* CharacterASC = InCharacter->GetCharacterASC())
	{
		OutData.bValidTransform = true;
		OutData.Transform = InCharacter->GetActorTransform();
		OutData.Health = CharacterASC->GetHealth();
		OutData.RestorableHealth = CharacterASC->GetRestorableHealth();
		OutData.MaxHealth_ReadOnly = CharacterASC->GetMaxHealth();
		OutData.InventoryData = CharacterASC->GetInventoryData();
	}
}

void UGameplayFunctionLibrary::ApplyCharacterSaveData(AIDCharacter_Base* InCharacter, const FCharacterSaveData& InData)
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
		//CharacterASC->SetMaxHealth(InData.MaxHealth_ReadOnly);
		CharacterASC->ApplyInventoryData(InData.InventoryData);
	}
}
//~ End Characters

//~ Begin Items
const UItemDataAsset* UGameplayFunctionLibrary::GetItemAssetFromName(const UObject* InWCO, const FName& InName)
{
	if (AIDGameState* IDGameState = InWCO->GetWorld()->GetGameState<AIDGameState>())
	{
		if (const UDataTable* DataTable = IDGameState->GetClassData().ItemAssetDataTable)
		{
			if (const FItemAssetData* AssetData = DataTable->FindRow<FItemAssetData>(InName, FString()))
			{
				return AssetData->Asset.LoadSynchronous();
			}
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("IDGameState has invalid ItemAssetDataTable!"));
		}
	}
	UE_LOG(LogGameplay, Error, TEXT("UGameplayFunctionLibrary::GetItemAssetFromName() invalid or unknown item %s!"), *InName.ToString());
	return nullptr;
}

const UAmmoDataAsset* UGameplayFunctionLibrary::GetAmmoAssetByWeaponAsset(const UWeaponDataAsset* InWeaponAsset)
{
	if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(InWeaponAsset))
	{
		return FirearmAsset->BulletData.AmmoAsset;
	}
	return nullptr;
}

AIDItem* UGameplayFunctionLibrary::SpawnItem(const UObject* InWCO, const FItemPickupData& InPickupData, const FTransform& InTransform, ESpawnActorCollisionHandlingMethod InCollisionHandlingMethod, const bool bSimulatePhysics, const bool bUnlimitedPickup, const bool bLockPickUp, AIDCharacter_Base* InInstigator, float InDropImpulseMul)
{
	UWorld* World = InWCO->GetWorld();
	check(World);
	check(!World->IsNetMode(ENetMode::NM_Client));

	AIDGameState* IDGameState = World->GetGameState<AIDGameState>();
	if (IDGameState == nullptr)
	{
		return nullptr;
	}
	if (InPickupData.Asset == nullptr)
	{
		UE_LOG(LogGameplay, Error, TEXT("UGameplayFunctionLibrary::SpawnItem() Trying to spawn invalid item!"));
		return nullptr;
	}
	AIDItem* SpawnedItem = World->SpawnActorDeferred<AIDItem>(IDGameState->GetClassData().ItemClass, InTransform, nullptr, InInstigator, InCollisionHandlingMethod);
	SpawnedItem->GetItemMeshComponent()->BodyInstance.bSimulatePhysics = bSimulatePhysics;
	SpawnedItem->SetUnlimitedPickup(bUnlimitedPickup);
	SpawnedItem->SetLockPickUp(bLockPickUp);
	SpawnedItem->SetInstigatorDropImpulseMul(InDropImpulseMul);
	SpawnedItem->SetPickupData(InPickupData);
	SpawnedItem->FinishSpawning(FTransform(), true);
	return SpawnedItem;
}

void UGameplayFunctionLibrary::GetAllItemsInRadius(const UObject* InWCO, const FVector& InLocation, float InRadius, TSubclassOf<AIDItem> InFilterItemClass, const FName& InFilterItemName, TArray<AIDItem*>& OutItemArray)
{
	OutItemArray.Empty();

	const UItemDataAsset* SampleAsset = InFilterItemName.IsNone() ? nullptr : GetItemAssetFromName(InWCO, InFilterItemName);
	
	TArray<AActor*> NearbyItemArray;
	UKismetSystemLibrary::SphereOverlapActors(InWCO, InLocation, InRadius, {}, InFilterItemClass, {}, NearbyItemArray);

	for (AActor* SampleItemActor : NearbyItemArray)
	{
		AIDItem* SampleItem = Cast<AIDItem>(SampleItemActor);
		check(SampleItem);

		if (SampleAsset && SampleItem->GetPickupData().Asset != SampleAsset)
		{
			continue;
		}
		OutItemArray.Add(SampleItem);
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

TArray<int32> UGameplayFunctionLibrary::InitializeAmmoDataForItem(const UObject* InWCO, const UItemDataAsset* InItemAsset, const bool bInFullAmmo)
{
	TArray<int32> OutAmmoData;

	if (InItemAsset == nullptr)
	{
		return OutAmmoData;
	}
	if (const UFirearmDataAsset* FirearmAsset = Cast<UFirearmDataAsset>(InItemAsset))
	{
		OutAmmoData.Add(bInFullAmmo ? FirearmAsset->MagazineCapacity : 0);
	}
	else if (const UMeleeDataAsset* MeleeAsset = Cast<UMeleeDataAsset>(InItemAsset))
	{

	}
	else if (const UThrowableDataAsset* ThrowableAsset = Cast<UThrowableDataAsset>(InItemAsset))
	{
		OutAmmoData.Add(bInFullAmmo ? ThrowableAsset->ThrowMaxCharges : 1);
	}
	else if (const UConsumableDataAsset* ConsumableAsset = Cast<UConsumableDataAsset>(InItemAsset))
	{
		OutAmmoData.Add(bInFullAmmo ? ConsumableAsset->ConsumeMaxCharges : 1);
	}
	else if (const UPlaceableDataAsset* PlaceableAsset = Cast<UPlaceableDataAsset>(InItemAsset))
	{
		OutAmmoData.Add(bInFullAmmo ? PlaceableAsset->PlaceMaxCharges : 1);
	}
	else if (const UAmmoDataAsset* AmmoAsset = Cast<UAmmoDataAsset>(InItemAsset))
	{
		OutAmmoData.Add(bInFullAmmo ? AmmoAsset->PickupAmmoFull : AmmoAsset->PickupAmmoMinimal);
	}
	else if (const UCollectableDataAsset* CollectableAsset = Cast<UCollectableDataAsset>(InItemAsset))
	{
		checkNoEntry();
	}
	else
	{
		// TODO: overridable implementation for custom types
		checkNoEntry();
	}
	return OutAmmoData;
}

int32 UGameplayFunctionLibrary::GetCharactersWeaponNum(const UObject* InWCO, const FName& InWeaponName, const TArray<AIDCharacter_Base*>& InCharacterArray)
{
	int32 OutWeaponNum = 0;

	if (const UWeaponDataAsset* WeaponAsset = Cast<UWeaponDataAsset>(GetItemAssetFromName(InWCO, InWeaponName)))
	{
		for (const AIDCharacter_Base* SampleCharacter : InCharacterArray)
		{
			const UIDASC_Character* CharacterASC = SampleCharacter->GetCharacterASC();
			OutWeaponNum += CharacterASC->GetWeaponNum(WeaponAsset);
		}
	}
	return OutWeaponNum;
}

void UGameplayFunctionLibrary::GetCharactersWithWeapon(const UObject* InWCO, const FName& InWeaponName, TSubclassOf<AIDCharacter_Base> InFilterCharacterClass, TArray<AIDCharacter_Base*>& OutCharacterArray)
{
	OutCharacterArray.Empty();

	if (const UWeaponDataAsset* WeaponAsset = Cast<UWeaponDataAsset>(GetItemAssetFromName(InWCO, InWeaponName)))
	{
		for (TActorIterator<AIDCharacter_Base> SampleCharacter(InWCO->GetWorld(), InFilterCharacterClass ? *InFilterCharacterClass : AIDCharacter_Base::StaticClass()); SampleCharacter; ++SampleCharacter)
		{
			UIDASC_Character* CharacterASC = SampleCharacter->GetCharacterASC();
			if (CharacterASC->HasWeapon(WeaponAsset))
			{
				OutCharacterArray.Add(*SampleCharacter);
				continue;
			}
		}
	}
}

void UGameplayFunctionLibrary::GetItemActorArray(const UObject* InWCO, const FName& InItemName, TSubclassOf<AIDItem> InFilterItemClass, TArray<AIDItem*>& OutItemArray, const bool bSkipItemsInAcceptors, const bool bOnlyItemsInAcceptors)
{
	if (const UItemDataAsset* ItemAsset = GetItemAssetFromName(InWCO, InItemName))
	{
		for (TActorIterator<AIDItem> SampleItem(InWCO->GetWorld(), InFilterItemClass ? *InFilterItemClass : AIDItem::StaticClass()); SampleItem; ++SampleItem)
		{
			if (ItemAsset && SampleItem->GetPickupData().Asset != ItemAsset)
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
}

int32 UGameplayFunctionLibrary::RemoveWeaponsFromCharacters(const UObject* InWCO, const FName& InFilterWeaponName, int32 InMaxNum, const bool bInDrop, TSubclassOf<AIDCharacter_Base> InFilterChClass, const FName& InFilterTeam)
{
	int32 OutRemovedNum = 0;
	
	const UWeaponDataAsset* SampleAsset = InFilterWeaponName.IsNone() ? nullptr : Cast<UWeaponDataAsset>(GetItemAssetFromName(InWCO, InFilterWeaponName));
	
	for (TActorIterator<AIDCharacter_Base> SampleCh(InWCO->GetWorld(), InFilterChClass ? *InFilterChClass : AIDCharacter_Base::StaticClass()); SampleCh; ++SampleCh)
	{
		UIDASC_Character* CharacterASC = SampleCh->GetCharacterASC();
		int32 SampleRemovedNum = CharacterASC->RemoveWeapons(SampleAsset, InMaxNum, bInDrop); // Remove up to InMaxNum weapons

		if (InMaxNum > 0) // If we count weapons to remove
		{
			InMaxNum -= SampleRemovedNum; // Now we need to remove SampleRemovedNum less

			if (InMaxNum == 0)
			{
				break; // We removed enough weapons
			}
		}
		OutRemovedNum += SampleRemovedNum; // Total removed number
	}
	return OutRemovedNum;
}

int32 UGameplayFunctionLibrary::RemoveItemsInWorld(const UObject* InWCO, const FName& InItemName, int32 InMaxNum, TSubclassOf<class AIDItem> InFilterItemClass, const bool bSkipItemsInAcceptors, const bool bOnlyItemsInAcceptors)
{
	int32 OutRemovedNum = 0;

	if (const UItemDataAsset* ItemAsset = GetItemAssetFromName(InWCO, InItemName))
	{
		for (TActorIterator<AIDItem> SampleItem(InWCO->GetWorld(), InFilterItemClass ? *InFilterItemClass : AIDItem::StaticClass()); SampleItem; ++SampleItem)
		{
			if (ItemAsset && SampleItem->GetPickupData().Asset != ItemAsset)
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
			++OutRemovedNum;

			if (OutRemovedNum >= InMaxNum)
			{
				break;
			}
		}
	}
	return OutRemovedNum;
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
	UGameplayStatics::ApplyRadialDamageWithFalloff(
		InWCO,
		InBaseDamage,
		InMinDamage,
		InOrigin,
		InInnerRadius,
		InOuterRadius,
		InDamageFalloff,
		InDamageTypeClass ? *InDamageTypeClass : UIDDamageType_Explosion::StaticClass(),
		InActorsToIgnoreArray,
		InDamageCauser,
		InInstigator,
		InDamagePreventionChannel
	);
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
		IDGameState->SetupAndPlayReplicatedSequence(InSequencePlayer, InTeamFilterArray);
	}
}

void UGameplayFunctionLibrary::StopCurrentSequence_Replicated(const UObject* InWCO)
{
	if (AIDGameState* IDGameState = InWCO->GetWorld()->GetGameState<AIDGameState>())
	{
		IDGameState->ClearReplicatedSequenceData();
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

void UGameplayFunctionLibrary::HandleFirearmBulletHit(UIDASC_Base* InShootingASC, const FHitResult& InHitResult, const UFirearmDataAsset* InFirearmAsset)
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
		float DamageFalloff = InFirearmAsset->ShootDamageFalloffCurve->GetFloatValue(InHitResult.Distance / InFirearmAsset->ShootMaxRange);
		float AdjustedDamage = InFirearmAsset->ShootImpactDamage * DamageFalloff;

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
			if (TargetASC->ReceiveDamage(AdjustedDamage, { Direction, InHitResult, InFirearmAsset->ShootImpactDamageType.Get(), ShootingController, ShootingPawn })
				&& InFirearmAsset->ShootTargetEffectClass.Get())
			{
				TargetASC->TryApplyGameplayEffectByClass(InFirearmAsset->ShootTargetEffectClass.Get());
			}
			else
			{
				return;
			}
		}
		else
		{
			ApplyPointDamage(ShootingPawn, HitActor, AdjustedDamage, Direction, InHitResult, ShootingController, InFirearmAsset->ShootImpactDamageType.Get());
		}
		TryApplyHitImpulse(InHitResult, InFirearmAsset->ShootImpactImpulseScale);
	}
	//UAISense_Hearing::ReportNoiseEvent(InShootingASC, InHitResult.ImpactPoint, 1.0f, InShootingASC->GetOwnerPawn(), InFirearmAsset->BulletData.HitMaxHearingRange);
}

void UGameplayFunctionLibrary::HandleMeleeSwingHit(UIDASC_Character* InSwingingASC, const FHitResult& InHitResult, const UMeleeDataAsset* InMeleeAsset)
{
	if (InSwingingASC == nullptr)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::HandleMeleeSwingHit() InSwingingASC is nullptr!"));
		return;
	}
	if (InMeleeAsset == nullptr)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::HandleMeleeSwingHit() InMeleeAsset is nullptr!"));
		return;
	}
	check(InSwingingASC->IsOwnerActorAuthoritative());

	AActor* HitActor = InHitResult.GetActor();
	if (HitActor && HitActor->CanBeDamaged())
	{
		const UIDAttributeSet_Character* AttributeSet = InSwingingASC->GetAttributeSet<UIDAttributeSet_Character>();
		check(AttributeSet);

		float AdjustedDamage = InSwingingASC->GetMeleeSwingDamage(InMeleeAsset, InHitResult);

		AIDCharacter_Base* SwingingCharacter = InSwingingASC->GetOwnerCharacter();
		AController* SwingingController = InSwingingASC->GetOwnerController();

		FVector Direction = SwingingCharacter->GetActorLocation() - HitActor->GetActorLocation();
		Direction.Normalize();

		if (UIDASC_Base* TargetASC = UIDAbilitySystemGlobals::GetBaseASCFromActor(HitActor))
		{
			if (TargetASC->ReceiveDamage(AdjustedDamage, { Direction, InHitResult, InMeleeAsset->SwingImpactDamageType.Get(), SwingingController, SwingingCharacter }))
			{
				const bool bRiposting = InSwingingASC->HasMatchingGameplayTag(FIDGameplayTags::State_Riposting);
				if (bRiposting && InMeleeAsset->BlockData.RiposteTargetEffectClass.Get())
				{
					TargetASC->TryApplyGameplayEffectByClass(InMeleeAsset->BlockData.RiposteTargetEffectClass.Get());
				}
				if (!bRiposting || InMeleeAsset->bApplySwingTargetEffectOnRiposte)
				{
					TargetASC->TryApplyGameplayEffectByClass(InMeleeAsset->SwingTargetEffectClass.Get());
				}
			}
			else
			{
				return;
			}
		}
		else
		{
			ApplyPointDamage(SwingingCharacter, HitActor, AdjustedDamage, Direction, InHitResult, SwingingController, InMeleeAsset->SwingImpactDamageType.Get());
		}
		TryApplyHitImpulse(InHitResult, InMeleeAsset->SwingImpactImpulseScale);
	}
	//UAISense_Hearing::ReportNoiseEvent(InSwingingASC, InHitResult.ImpactPoint, 1.0f, InSwingingASC->GetOwnerPawn(), InMeleeAsset->SwingHitMaxHearingRange);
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

		if (TargetASC->ReceiveShove(InShoveData.StumbleDuration, { Direction, InHitResult, InShoveData.StumbleEffectClass.Get(), InShovingASC }))
		{

		}
		else
		{
			return;
		}
	}
	TryApplyHitImpulse(InHitResult, InShoveData.ImpactImpulseScale);
	//UAISense_Hearing::ReportNoiseEvent(InShovingASC, InHitResult.ImpactPoint, 1.0f, InShovingASC->GetOwnerPawn(), InShoveData.ShoveHitMaxHearingRange);
}
//~ End Damage

//~ Begin Interact
TArray<AActor*> UGameplayFunctionLibrary::FilterActorsByCanInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, const TArray<AActor*>& InActorArray, const bool bReverseCondition, const bool bInReturnAllInsteadOfNothing, const bool bInReturnFirstValidActor)
{
	if (!InWCO || !InSourceInteractInterface)
	{
		return TArray<AActor*>();
	}
	AActor* SourceActor = Cast<AActor>(InSourceInteractInterface.GetObject());
	TArray<AActor*> OutActorArray;

	for (AActor* SampleActor : InActorArray)
	{
		if (SampleActor == SourceActor)
		{
			continue;
		}
		if (TScriptInterface<IInteractInterface> SampleInteractInterface = SampleActor)
		{
			float InteractDuration = 0.0f;
			if (bReverseCondition != SampleInteractInterface->CanReceiveInteractFrom(InSourceInteractInterface, InteractDuration))
			{
				OutActorArray.Add(SampleActor);

				if (bInReturnFirstValidActor)
				{
					return OutActorArray;
				}
			}
		}
	}
	if (bInReturnAllInsteadOfNothing && OutActorArray.Num() <= 0)
	{
		return InActorArray;
	}
	return OutActorArray;
}

bool UGameplayFunctionLibrary::TryStartInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, TScriptInterface<IInteractInterface> InTargetInteractInterface, FInteractData& OutInteractData)
{
	OutInteractData = FInteractData();

	if (!InWCO || !InWCO->GetWorld() || !InSourceInteractInterface || !InTargetInteractInterface || InSourceInteractInterface == InTargetInteractInterface)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::TryStartInteract() invalid inputs!"));
		return false;
	}
	float InteractDuration = 0.0f;
	if (InTargetInteractInterface->CanReceiveInteractFrom(InSourceInteractInterface, InteractDuration))
	{
		AIDGameState* IDGameState = Cast<AIDGameState>(InWCO->GetWorld()->GetGameState());
		check(IDGameState);

		float TimeSeconds = IDGameState->GetServerWorldTimeSeconds();
		InteractDuration = IDGameState->BP_AdjustInteractDuration(InSourceInteractInterface, InTargetInteractInterface, InteractDuration);

		OutInteractData = { Cast<AActor>(InSourceInteractInterface.GetObject()), Cast<AActor>(InTargetInteractInterface.GetObject()), TimeSeconds, TimeSeconds + InteractDuration };

		InSourceInteractInterface->SetInteractData(OutInteractData);
		InTargetInteractInterface->SetInteractData(OutInteractData);

		InTargetInteractInterface->OnReceiveInteractStart(InSourceInteractInterface);

		if (const FDefaultEventSignature* SourceInteractDelegatePtr = InSourceInteractInterface->GetOnInteractStartDelegatePtr())
		{
			SourceInteractDelegatePtr->Broadcast();
		}
		if (const FDefaultEventSignature* TargetInteractDelegatePtr = InTargetInteractInterface->GetOnInteractStartDelegatePtr())
		{
			TargetInteractDelegatePtr->Broadcast();
		}
		return true;
	}
	else
	{
		InTargetInteractInterface->OnReceiveInteractFailed(InSourceInteractInterface);
	}
	return false;
}

bool UGameplayFunctionLibrary::TryFinishInteract(const UObject* InWCO, TScriptInterface<IInteractInterface> InSourceInteractInterface, const FVector& InTargetInteractLocation, const bool bInWasCancelled)
{
	if (!InWCO || !InWCO->GetWorld() || !InSourceInteractInterface)
	{
		UE_LOG(LogServer, Error, TEXT("UGameplayFunctionLibrary::TryFinishInteract() invalid inputs!"));
		return true;
	}
	AIDGameState* IDGameState = Cast<AIDGameState>(InWCO->GetWorld()->GetGameState());
	check(IDGameState);

	const float InteractDistance = IDGameState->BP_GetInteractMaxDistance(InSourceInteractInterface);
	const FInteractData& InteractData = InSourceInteractInterface->GetInteractData();

	if (!IsValid(InteractData.SourceActor) || !IsValid(InteractData.TargetActor))
	{
		return true;
	}
	const bool bForceCancel = bInWasCancelled || (InteractData.SourceActor->GetActorLocation() - InTargetInteractLocation).SizeSquared() > FMath::Square(InteractDistance);

	float TimeSeconds = IDGameState->GetServerWorldTimeSeconds();
	if (bForceCancel || TimeSeconds >= InteractData.FinishTime)
	{
		TScriptInterface<IInteractInterface> TargetInteractInterface = InteractData.TargetActor;
		TargetInteractInterface->OnReceiveInteractFinish(bForceCancel);

		InSourceInteractInterface->SetInteractData(FInteractData());

		if (const FDefaultEventSignature* SourceInteractDelegatePtr = InSourceInteractInterface->GetOnInteractFinishDelegatePtr())
		{
			SourceInteractDelegatePtr->Broadcast();
		}
		if (TargetInteractInterface)
		{
			TargetInteractInterface->SetInteractData(FInteractData());

			if (const FDefaultEventSignature* TargetInteractDelegatePtr = TargetInteractInterface->GetOnInteractFinishDelegatePtr())
			{
				TargetInteractDelegatePtr->Broadcast();
			}
		}
		return true;
	}
	return false;
}

//UE_DISABLE_OPTIMIZATION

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

//UE_ENABLE_OPTIMIZATION

//~ Begin Firearm
float UGameplayFunctionLibrary::GetCharacterFirearmSpread(const UIDASC_Character* InCharacterASC, UCharacterMovementComponent* InCharacterMovement, const UFirearmDataAsset* InFirearmAsset, const bool bInWithLastTimeShootAdditive)
{
	FVector CharacterVelocity = InCharacterMovement->Velocity;

	if (InCharacterMovement->IsFalling())
	{
		CharacterVelocity *= 2.0f;
	}
	//float MaxWalkSpeedSquared = InCharacterMovement->MaxWalkSpeed * InCharacterMovement->MaxWalkSpeed;
	float MaxWalkSpeedSquared = 600.0f * 600.0f;
	float VelocityValue = FMath::Clamp(CharacterVelocity.SizeSquared() / (MaxWalkSpeedSquared * 2.0f), 0.0f, 1.0f);
	float SpreadMultiplier = FMath::Lerp(InFirearmAsset->SpreadVelocityMultiplierMin, InFirearmAsset->SpreadVelocityMultiplierMax, VelocityValue);
	float OutSpread = (InCharacterMovement->IsCrouching() ? InFirearmAsset->SpreadBaseCrouched : InFirearmAsset->SpreadBase) * SpreadMultiplier;

	if (bInWithLastTimeShootAdditive)
	{
		OutSpread += GetCharacterFirearmLastTimeShootSpreadAdditive(InCharacterASC, InFirearmAsset);
	}
	if (InCharacterASC->GetTagCount(FIDGameplayTags::State_Aiming) > 0)
	{
		OutSpread *= 0.4f;
	}
	return OutSpread;
}

float UGameplayFunctionLibrary::GetCharacterFirearmLastTimeShootSpreadAdditive(const UIDASC_Character* InCharacterASC, const UFirearmDataAsset* InFirearmAsset)
{
	if (InCharacterASC == nullptr)
	{
		return 0.0f;
	}
	float LastShootTime = InCharacterASC->GetLastShootTime();

	UWorld* World = InCharacterASC->GetWorld();
	check(World);

	float LastShootTimePassed = World->GetTimeSeconds() - LastShootTime;

	if (LastShootTimePassed < 0.2f)
	{
		return (0.2f - LastShootTimePassed) * InFirearmAsset->SpreadPostShootAdditive;
	}
	return 0.0f;
}
//~ End Firearm

//~ Begin Animation
float UGameplayFunctionLibrary::GetMontagePlayLength(const UAnimMontage* InMontage, float InTimeMul, float InOptionalFallbackValue)
{
	if (InMontage)
	{
		return FMath::Max(InMontage->GetPlayLength() * InTimeMul, InOptionalFallbackValue);
	}
	else
	{
		return FMath::Max(0.0f, InOptionalFallbackValue);
	}
}

float UGameplayFunctionLibrary::GetMontageSectionLength(const UAnimMontage* InMontage, int32 InIndex, float InTimeMul, float InOptionalFallbackValue)
{
	if (InMontage)
	{
		return (!InMontage->IsValidSectionIndex(InIndex) && InOptionalFallbackValue >= 0.0f)
			? (InOptionalFallbackValue)
			: (InMontage->GetSectionLength(InIndex) * InTimeMul);
	}
	else
	{
		return FMath::Max(0.0f, InOptionalFallbackValue);
	}
}

UAnimMontage* UGameplayFunctionLibrary::GetCharacterRelevantTimingMontage(const FCharacterMontageData& InData)
{
	return InData.GetRelevantTimingMontage();
}

float UGameplayFunctionLibrary::GetCharacterMontagePlayLength(const FCharacterMontageData& InData, float InOptionalFallbackValue)
{
	return GetMontagePlayLength(InData.GetRelevantTimingMontage(), InData.TimeMul, InOptionalFallbackValue);
}

float UGameplayFunctionLibrary::GetCharacterMontageSectionLength(const FCharacterMontageData& InData, int32 InIndex, float InOptionalFallbackValue)
{
	return GetMontageSectionLength(InData.GetRelevantTimingMontage(), InIndex, InData.TimeMul, InOptionalFallbackValue);
}

UAnimMontage* UGameplayFunctionLibrary::GetBuildingRelevantTimingMontage(const FBuildingMontageData& InData)
{
	return InData.GetRelevantTimingMontage();
}

float UGameplayFunctionLibrary::GetBuildingMontagePlayLength(const FBuildingMontageData& InData, float InOptionalFallbackValue)
{
	return GetMontagePlayLength(InData.GetRelevantTimingMontage(), InData.TimeMul, InOptionalFallbackValue);
}

float UGameplayFunctionLibrary::GetBuildingMontageSectionLength(const FBuildingMontageData& InData, int32 InIndex, float InOptionalFallbackValue)
{
	return GetMontageSectionLength(InData.GetRelevantTimingMontage(), InIndex, InData.TimeMul, InOptionalFallbackValue);
}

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
	UE_LOG(LogGameplay, Error, TEXT("UGameplayFunctionLibrary::GetCharacterClassData() invalid or unknown class %s!"), *InClassName.ToString());
	return FCharacterClassData::None;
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
		FVector Impulse = InHitResult.TraceEnd - InHitResult.TraceStart;
		Impulse.Normalize();
		Impulse *= InImpulseScale;

		if (HitComponent->IsSimulatingPhysics())
		{
			Impulse *= 1000.0f;
			HitComponent->AddImpulseAtLocation(Impulse, InHitResult.Location);
		}
		else if (ACharacter* HitCharacter = Cast<ACharacter>(InHitResult.GetActor()))
		{
			Impulse *= 100.0f;
			HitCharacter->LaunchCharacter(Impulse, /*bXYOverride = */false, /*bZOverride = */false);
		}
	}
}
//~ End Physics

//~ Begin Utility
void UGameplayFunctionLibrary::GetLocationsFromActors(const TArray<AActor*>& InActorArray, TArray<FVector>& OutLocationArray)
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
	if (InPlayerController == nullptr || InMappingContext == nullptr)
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

void UGameplayFunctionLibrary::GetActionMappedKeyDisplayName(APlayerController* InPlayerController, const UInputAction* InInputAction, const bool bLongDisplayName, FText& OutDisplayName)
{
	OutDisplayName = FText::GetEmpty();

	if (InPlayerController == nullptr || InInputAction == nullptr)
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
