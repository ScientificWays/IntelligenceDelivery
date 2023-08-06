// Scientific Ways

#include "Mapping/Construction/GeometryMeshComponent.h"

#include "Framework/FrameworkFunctionLibrary.h"

UGeometryMeshComponent::UGeometryMeshComponent()
{
#if WITH_EDITORONLY_DATA
	LightmapResolution = 16;
	UnscaledBoudingBox = FBox(FVector(-50.0f, -50.0f, -50.0f), FVector(50.0f, 50.0f, 50.0f));
	MaterialData = FDefaultGeometryMaterialData::Initial;
	bFixDynamicMaterialInstanceOnMapCheck = true;
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Iniaitlize
void UGeometryMeshComponent::OnRegister() // UActorComponent
{
	Super::OnRegister();

#if WITH_EDITOR
	UFrameworkFunctionLibrary::GetOriginOffsetFromStaticMesh(OriginOffset, UnscaledBoudingBox, this);
	UFrameworkFunctionLibrary::GetOrInitMaterialDataFromStaticMesh(MaterialData, this);
#endif // WITH_EDITOR
}
//~ End Initialize

#define ROUND_IF_NEARLY_EQUAL(InValue, ToValue) if (FMath::IsNearlyEqual(InValue, ToValue, UE_DOUBLE_KINDA_SMALL_NUMBER)) InValue = ToValue;

//~ Begin Editor
#if WITH_EDITOR
void UGeometryMeshComponent::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	if (InPropertyChangedEvent.Property)
	{
		const FName& MemberPropertyName = InPropertyChangedEvent.MemberProperty->GetFName();

		if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, OriginOffset))
		{
			ROUND_IF_NEARLY_EQUAL(OriginOffset.X, 1.0f);
			ROUND_IF_NEARLY_EQUAL(OriginOffset.X, -1.0f);

			ROUND_IF_NEARLY_EQUAL(OriginOffset.Y, 1.0f);
			ROUND_IF_NEARLY_EQUAL(OriginOffset.Y, -1.0f);

			ROUND_IF_NEARLY_EQUAL(OriginOffset.Z, 1.0f);
			ROUND_IF_NEARLY_EQUAL(OriginOffset.Z, -1.0f);

			UFrameworkFunctionLibrary::ApplyOriginOffsetToStaticMesh(OriginOffset, UnscaledBoudingBox, this);
		}
		else if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, MaterialData))
		{
			UFrameworkFunctionLibrary::ApplyMaterialDataToStaticMesh(MaterialData, this);
		}
		else if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, LightmapResolution))
		{
			LightmapResolution = 1 << (int32)FMath::RoundHalfToEven(FMath::Log2((float)LightmapResolution));

			bOverrideLightMapRes = LightmapResolution != 16;
			OverriddenLightMapRes = LightmapResolution;

			InvalidateLightingCache();
		}
		else if (MemberPropertyName == GET_MEMBER_NAME_CHECKED(ThisClass, OverriddenLightMapRes))
		{
			OverriddenLightMapRes = 1 << (int32)FMath::RoundHalfToEven(FMath::Log2((float)OverriddenLightMapRes));
			LightmapResolution = OverriddenLightMapRes;
		}
	}
	Super::PostEditChangeProperty(InPropertyChangedEvent);
}

void UGeometryMeshComponent::CheckForErrors() // UObject
{
	UFrameworkFunctionLibrary::CheckStaticMeshFullOverlap(this);

	if (bFixDynamicMaterialInstanceOnMapCheck)
	{
		UFrameworkFunctionLibrary::TryFixStaticMeshDynamicMaterial(this);
	}
	Super::CheckForErrors();
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Static Mesh
bool UGeometryMeshComponent::SetStaticMesh(UStaticMesh* InStaticMesh) // UStaticMeshComponent
{
	const bool bSuccess = Super::SetStaticMesh(InStaticMesh);

#if WITH_EDITOR
	if (bSuccess && InStaticMesh && IsRegistered())
	{
		UFrameworkFunctionLibrary::ApplyOriginOffsetToStaticMesh(OriginOffset, UnscaledBoudingBox, this);
		UFrameworkFunctionLibrary::ApplyMaterialDataToStaticMesh(MaterialData, this);
	}
#endif // WITH_EDITOR
	return bSuccess;
}

bool UGeometryMeshComponent::GetLightMapResolution(int32& OutWidth, int32& OutHeight) const
{
	if (GetStaticMesh() == nullptr)
	{
		OutWidth = 0;
		OutHeight = 0;

		return false;
	}
	OutWidth = LightmapResolution;
	OutHeight = LightmapResolution;

	return true;
}

void UGeometryMeshComponent::GetEstimatedLightMapResolution(int32& OutWidth, int32& OutHeight) const
{
	GetLightMapResolution(OutWidth, OutHeight);
}
//~ End Static Mesh
