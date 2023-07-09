// Scientific Ways

#include "Framework/FrameworkFunctionLibrary.h"

#include "Framework/IDGameMode.h"
#include "Framework/IDGameState.h"
#include "Framework/IDPlayerState.h"
#include "Framework/IDPlayerController.h"

#include "AI/IDAIController.h"
#include "Gameplay/Characters/PlayerCharacter.h"

#include "Mapping/MapSettings.h"
#include "Mapping/MapPointSpawn.h"
#include "Mapping/MappingFunctionLibrary.h"
#include "Mapping/Volumes/SafeAreaVolume.h"

#include "Assets/IDAssetManager.h"

//~ Begin Cached
AMapSettings* UFrameworkFunctionLibrary::MapSettingsActor = nullptr;
TArray<AMapPointSpawn*> UFrameworkFunctionLibrary::SpawnActorArray = TArray<AMapPointSpawn*>();
TArray<ASafeAreaVolume*> UFrameworkFunctionLibrary::SafeAreaActorArray = TArray<ASafeAreaVolume*>();
//~ End Cached

#define LOCTEXT_NAMESPACE "StaticMesh_Custom"

//~ Begin Editor
#if WITH_EDITOR
void UFrameworkFunctionLibrary::CheckStaticMeshFullOverlap(UStaticMeshComponent* InStaticMeshComponent)
{
	check(InStaticMeshComponent);

	if (InStaticMeshComponent->GetStaticMesh() == nullptr)
	{
		return;
	}
	AActor* OwnerActor = InStaticMeshComponent->GetOwner();

	check(OwnerActor);

	FString OwnerActorName = OwnerActor->GetName();

	FCollisionQueryParams SphereParams = FCollisionQueryParams(SCENE_QUERY_STAT(CheckForErrors), false, OwnerActor);

	TArray<FOverlapResult> OverlapResultArray;

	OwnerActor->GetWorld()->OverlapMultiByChannel(OverlapResultArray, InStaticMeshComponent->GetComponentLocation(), FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(1.0f), SphereParams);

	for (const FOverlapResult& OverlapResult : OverlapResultArray)
	{
		AActor* TargetActor = OverlapResult.GetActor();

		if (TargetActor == nullptr)
		{
			continue;
		}
		FString TargetActorName = TargetActor->GetName();

		UStaticMeshComponent* TargetMeshComponent = Cast<UStaticMeshComponent>(OverlapResult.Component);

		if (TargetMeshComponent == nullptr || OverlapResult.Component == InStaticMeshComponent || TargetMeshComponent->GetStaticMesh() != InStaticMeshComponent->GetStaticMesh())
		{
			continue;
		}
		const FTransform& TargetTransform = TargetMeshComponent->GetComponentTransform();

		const FTransform& Transform = InStaticMeshComponent->GetComponentTransform();

		if (FTransform::AreRotationsEqual(TargetTransform, Transform) &&
			FTransform::AreTranslationsEqual(TargetTransform, Transform) &&
			FTransform::AreScale3DsEqual(TargetTransform, Transform))
		{
			FFormatNamedArguments Arguments;

			Arguments.Add(TEXT("OwnerActorName"), FText::FromString(OwnerActorName));

			Arguments.Add(TEXT("FullOverlapActorName"), FText::FromString(TargetActorName));

			FMessageLog("MapCheck").Warning()
				->AddToken(FUObjectToken::Create(InStaticMeshComponent->GetOwner()))
				->AddToken(FTextToken::Create(FText::Format(LOCTEXT("MapCheck_Message_SameLocation", "{OwnerActorName} static mesh component has the same mesh and transform as {FullOverlapActorName} static mesh component"), Arguments)))
				->AddToken(FMapErrorToken::Create(FMapErrors::SameLocation));
		}
	}
}

void UFrameworkFunctionLibrary::TryFixStaticMeshDynamicMaterial(UStaticMeshComponent* InStaticMeshComponent)
{
	static FLazyName GeometryDynamicMaterial = TEXT("GeometryDynamicMaterial");

	for (int32 SampleIndex = 0; SampleIndex < InStaticMeshComponent->GetNumMaterials(); ++SampleIndex)
	{
		if (UMaterialInstanceDynamic* SampleMaterial = Cast<UMaterialInstanceDynamic>(InStaticMeshComponent->GetMaterial(SampleIndex)))
		{
			InStaticMeshComponent->SetMaterial(SampleIndex, SampleMaterial->Parent);

			FFormatNamedArguments Arguments;

			Arguments.Add(TEXT("OwnerActorName"), FText::FromString(InStaticMeshComponent->GetOwner()->GetName()));

			FMessageLog("MapCheck").Warning()
				->AddToken(FUObjectToken::Create(InStaticMeshComponent->GetOwner()))
				->AddToken(FTextToken::Create(FText::Format(LOCTEXT("MapCheck_Message_GeometryDynamicMaterial", "{OwnerActorName} dynamic material instance fixed."), Arguments)))
				->AddToken(FMapErrorToken::Create(GeometryDynamicMaterial));
		}
	}
}

void UFrameworkFunctionLibrary::GetOriginOffsetFromStaticMesh(FVector& OutOffset, UStaticMeshComponent* InStaticMeshComponent)
{
	check(InStaticMeshComponent);

	FVector RelativeLocation = InStaticMeshComponent->GetRelativeLocation();

	FBox MeshBoundingBox = InStaticMeshComponent->GetStaticMesh()->GetBoundingBox();

	FVector NormalizedOffset = {
		FMath::GetRangePct(MeshBoundingBox.Min.X, MeshBoundingBox.Max.X, RelativeLocation.X),
		FMath::GetRangePct(MeshBoundingBox.Min.Y, MeshBoundingBox.Max.Y, RelativeLocation.Y),
		FMath::GetRangePct(MeshBoundingBox.Min.Z, MeshBoundingBox.Max.Z, RelativeLocation.Z)
	};

	OutOffset = NormalizedOffset * 2.0f - 1.0f;
}

void UFrameworkFunctionLibrary::ApplyOriginOffsetToStaticMesh(const FVector& InOffset, UStaticMeshComponent* InStaticMeshComponent)
{
	check(InStaticMeshComponent);

	if (UStaticMesh* StaticMesh = InStaticMeshComponent->GetStaticMesh())
	{
		FBox MeshBoundingBox = StaticMesh->GetBoundingBox();

		FVector NormalizedOffset = (InOffset + FVector::OneVector) * 0.5f;

		InStaticMeshComponent->SetRelativeLocation(FMath::Lerp(MeshBoundingBox.Min, MeshBoundingBox.Max, NormalizedOffset));
	}
	else
	{
		InStaticMeshComponent->SetRelativeLocation(FVector::ZeroVector);
	}
}

void UFrameworkFunctionLibrary::GetOrInitMaterialDataFromStaticMesh(FGeometryMaterialData& OutData, UStaticMeshComponent* InStaticMeshComponent)
{
	check(InStaticMeshComponent);

	const TArray<float>& DefaultDataArray = InStaticMeshComponent->GetDefaultCustomPrimitiveData().Data;

	bool bInitalized = DefaultDataArray.Num() == 9;
	if (bInitalized)
	{
		OutData = {
			{ DefaultDataArray[0], DefaultDataArray[1], DefaultDataArray[2] },
			{ DefaultDataArray[3], DefaultDataArray[4], DefaultDataArray[5] },
			{ DefaultDataArray[6] * 360.0f, DefaultDataArray[7] * 360.0f, DefaultDataArray[8] * 360.0f}
		};
	}
	else
	{
		OutData = FDefaultGeometryMaterialData::Initial;
		ApplyMaterialDataToStaticMesh(OutData, InStaticMeshComponent);
	}
}

void UFrameworkFunctionLibrary::ApplyMaterialDataToStaticMesh(const FGeometryMaterialData& InData, UStaticMeshComponent* InStaticMeshComponent)
{
	check(InStaticMeshComponent);

	InStaticMeshComponent->SetDefaultCustomPrimitiveDataVector3(0, InData.TileSize);
	InStaticMeshComponent->SetDefaultCustomPrimitiveDataVector3(3, InData.TileOffset);

	FVector FractionRotation = InData.TileRotation / 360.0f;

	if (InData.TileRotation.X < 0.0f)
	{
		FractionRotation.X += 1.0;
	}
	if (InData.TileRotation.Y < 0.0f)
	{
		FractionRotation.Y += 1.0;
	}
	if (InData.TileRotation.Z < 0.0f)
	{
		FractionRotation.Z += 1.0;
	}
	InStaticMeshComponent->SetDefaultCustomPrimitiveDataVector3(6, FractionRotation);
}
#endif // WITH_EDITOR
//~ End Editor

#undef LOCTEXT_NAMESPACE

//~ Begin Initialize
void UFrameworkFunctionLibrary::Reset()
{
	MapSettingsActor = nullptr;

	SpawnActorArray.Empty();

	SafeAreaActorArray.Empty();
}
//~ End Initialize

//~ Begin Visibility
bool UFrameworkFunctionLibrary::IsComponentVisibleFor(UPrimitiveComponent* InComponent, AActor* ForActor)
{
	if (!InComponent->IsVisible())
	{
		return false;
	}
	else
	{
		if (APawn* OwnerPawn = Cast<APawn>(ForActor))
		{
			if (InComponent->bOwnerNoSee && OwnerPawn->IsLocallyViewed())
			{
				return false;
			}
			else if (InComponent->bOnlyOwnerSee && !OwnerPawn->IsLocallyViewed())
			{
				return false;
			}
		}
	}
	return true;
}
//~ End Visibility

//~ Begin Random
int32 UFrameworkFunctionLibrary::GetRandomIntegerFromObject(UObject* InObject)
{
	return FRandomStream(InObject ? InObject->GetFName() : NAME_None).RandRange(INT_MIN, INT_MAX);
}

int32 UFrameworkFunctionLibrary::GetRandomIntegerFromSeed(int32 InSeed)
{
	return FRandomStream(InSeed).RandRange(INT_MIN, INT_MAX);
}
//~ End Random

//~ Begin Arrays
int32 UFrameworkFunctionLibrary::GetRandomIndexFromWeightArray(const TArray<float>& InArray)
{
	return GetRandomIndexFromWeightArray_Internal(InArray, FMath::FRand());
}

int32 UFrameworkFunctionLibrary::GetRandomIndexFromWeightArrayFromStream(const TArray<float>& InArray, const FRandomStream& InRandomStream)
{
	return GetRandomIndexFromWeightArray_Internal(InArray, InRandomStream.GetFraction());
}

int32 UFrameworkFunctionLibrary::GetRandomIndexFromWeightArray_Internal(const TArray<float>& InArray, float InRandomFraction)
{
	float TotalWeights = 0.0f;

	for (float SampleWeight : InArray)
	{
		TotalWeights += SampleWeight;
	}
	float RandomValue = InRandomFraction * TotalWeights;

	for (int32 SampleIndex = 0; SampleIndex < InArray.Num(); ++SampleIndex)
	{
		RandomValue -= InArray[SampleIndex];

		if (RandomValue <= 0.0f)
		{
			return SampleIndex;
		}
	}
	return INDEX_NONE;
}

void UFrameworkFunctionLibrary::GetUniqueRandomElementsFromArray(const TArray<FName>& InArray, int32 InNum, TArray<FName>& OutArray)
{
	TArray<FName> UnusedArray = InArray;

	for (int32 LoopIndex = 0; LoopIndex < InNum; ++LoopIndex)
	{
		int32 AddIndex = TArray_RandomIndex(UnusedArray);

		OutArray.Add(UnusedArray[AddIndex]);

		UnusedArray.RemoveAtSwap(AddIndex);

		if (UnusedArray.Num() <= 0)
		{
			break;
		}
	}
}

float UFrameworkFunctionLibrary::RoundFloatBySortedFloatArray(const TArray<float>& InArray, float InValue, const bool bRoundUp)
{
	if (bRoundUp)
	{
		for (int32 SampleIndex = 0; SampleIndex < InArray.Num(); ++SampleIndex)
		{
			const float& SampleFloat = InArray[SampleIndex];

			if (SampleFloat > InValue)
			{
				return SampleFloat;
			}
		}
	}
	else
	{
		for (int32 SampleIndex = InArray.Num() - 1; SampleIndex >= 0; --SampleIndex)
		{
			const float& SampleFloat = InArray[SampleIndex];

			if (SampleFloat < InValue)
			{
				return SampleFloat;
			}
		}
	}
	return -1.0f;
}
//~ End Arrays

//~ Begin Mapping
void UFrameworkFunctionLibrary::InitMappingActors(const UObject* InWorldContextObject)
{
	AIDGameMode* IDGameMode = InWorldContextObject->GetWorld()->GetAuthGameMode<AIDGameMode>();
	check(IDGameMode);
	
	if (MapSettingsActor)
	{
		for (const TPair<FName, FString>& SampleSetting : MapSettingsActor->GetSettings())
		{
			IDGameMode->K2_ApplyMapSetting(SampleSetting.Key, SampleSetting.Value);
		}
	}
	for (AMapPointSpawn* SampleSpawnActor : SpawnActorArray)
	{
		IDGameMode->K2_RegisterSpawnActor(SampleSpawnActor);
	}
	for (ASafeAreaVolume* SampleSafeArea : SafeAreaActorArray)
	{
		IDGameMode->K2_RegisterSafeArea(SampleSafeArea);
	}
}
//~ End Mapping

//~ Begin Input
void UFrameworkFunctionLibrary::ReloadInputConfig()
{
	UInputSettings* InputSettings = UInputSettings::GetInputSettings();

	check(InputSettings);

	InputSettings->ReloadConfig();
}

FInputActionKeyMapping UFrameworkFunctionLibrary::InputChordToInputAction(const FName& InActionName, const FInputChord& InInputChord)
{
	return FInputActionKeyMapping(InActionName, InInputChord.Key, InInputChord.bShift, InInputChord.bCtrl, InInputChord.bAlt, InInputChord.bCmd);
}

FInputChord UFrameworkFunctionLibrary::InputActionToInputChord(const FInputActionKeyMapping& InInputAction)
{
	return FInputChord(InInputAction.Key, InInputAction.bShift, InInputAction.bCtrl, InInputAction.bAlt, InInputAction.bCmd);
}

void UFrameworkFunctionLibrary::SetActionInputChord(const FName& InActionName, const FInputChord& InInputChord)
{
	UInputSettings* InputSettings = UInputSettings::GetInputSettings();

	check(InputSettings);

	TArray<FInputActionKeyMapping> ActionMappings;

	InputSettings->GetActionMappingByName(InActionName, ActionMappings);

	for (FInputActionKeyMapping& SampleMapping : ActionMappings)
	{
		InputSettings->RemoveActionMapping(SampleMapping);
	}
	InputSettings->AddActionMapping(InputChordToInputAction(InActionName, InInputChord));
}

void UFrameworkFunctionLibrary::SetAxisInputKey(const FName& InAxisName, FKey InKey, float InScale)
{
	UInputSettings* InputSettings = UInputSettings::GetInputSettings();

	check(InputSettings);

	TArray<FInputAxisKeyMapping> AxisMappings;

	InputSettings->GetAxisMappingByName(InAxisName, AxisMappings);

	for (FInputAxisKeyMapping& SampleMapping : AxisMappings)
	{
		InputSettings->RemoveAxisMapping(SampleMapping);
	}
	InputSettings->AddAxisMapping({ InAxisName, InKey, InScale });
}
//~ End Input

//~ Begin Materials
float UFrameworkFunctionLibrary::GetMaterialScalarParameterValue(UMaterialInterface* InMaterialInterface, FName InParameterName, EMaterialParameterAssociation InParameterAssociation)
{
	float OutResult = 0.0f;

	if (InMaterialInterface)
	{
		InMaterialInterface->GetScalarParameterValue(FHashedMaterialParameterInfo(InParameterName, InParameterAssociation, InParameterAssociation == EMaterialParameterAssociation::LayerParameter ? 0 : INDEX_NONE), OutResult);
	}
	return OutResult;
}
//~ End Materials
